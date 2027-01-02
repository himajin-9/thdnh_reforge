#include "Script.hpp"
#include "ScriptOperations.hpp"
#include "IntegerConversion.hpp"
#include "ScriptApiTiming.hpp"
#include "StartupLog.hpp"
#include <cstring>
#include <functional>
#include <cassert>
#include <windows.h>

using namespace gstd;

namespace {
	thread_local ScriptApiTiming* currentApi = nullptr;
}

thread_local ScriptApiTiming::Table* ScriptApiTiming::active = nullptr;

thread_local ScriptApiTiming::Frame* ScriptApiTiming::detail = nullptr;

ScriptApiTiming::Entry& ScriptApiTiming::Frame::Find(const std::string& name)
{
	// Names are native registrations only. Never persist a VM pointer or script text.
	if(name.empty() || name.size() >= sizeof(slots[0].name))return overflow;
	unsigned index = unsigned(std::hash<std::string>{}(name) % capacity);
	for(unsigned i = 0; i < capacity; ++i, index = (index+1) % capacity){
		auto& slot = slots[index];
		if(!slot.name[0]){
			if(name.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos)
				return overflow;
			memcpy(slot.name, name.c_str(), name.size()+1);
			used[size++] = index;
		}
		if(name == slot.name)return slot.data;
	}
	return overflow;
}

void ScriptApiTiming::Begin(Entry& entry, int line)
{
	entry_ = &entry;
	line_ = line;
	parent_ = currentApi;
	currentApi = this;
	children_ = 0;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	start_ = now.QuadPart;
}

void ScriptApiTiming::End()
{
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	const auto elapsed = now.QuadPart - start_;
	currentApi = parent_;
	if(parent_)parent_->children_ += elapsed;
	const auto own = elapsed - children_;
	++entry_->calls;
	entry_->total += own;
	entry_->inclusive += elapsed;
	if(entry_->calls == 1 || own > entry_->longest){
		entry_->longest = own;
		entry_->peakLine = line_;
	}
}

// Describe only VM types. Do not stringify script values or walk array contents.
static std::string diagnostic_type(type_data* type)
{
	std::string suffix;
	while(type && type->get_kind() == type_data::tk_array)
	{
		if(suffix.size() >= 24)return "deep_array";
		type = type->get_element();
		if(type && type->get_kind() == type_data::tk_char)return "string" + suffix;
		suffix += "[]";
	}
	if(!type)return "unknown" + suffix;
	switch(type->get_kind()){
	case type_data::tk_real: return "real" + suffix;
	case type_data::tk_boolean: return "boolean" + suffix;
	case type_data::tk_char: return "char" + suffix;
	default: return "unknown" + suffix;
	}
}

// The native callback has failed but its operands are still live. Require
// the actual registered operation and a numeric index. In particular, never
// stringify an array or expose a coerced string as an integer.
static void describe_index(ScriptFailure& f, callback func, const std::string& name, const value* args)
{
	if(name != "index_" && name != "index!") return;
	for(size_t i = 0; i < script_detail::operationCount; ++i) {
		const auto& op = script_detail::operations[i];
		if(func != op.func || name != op.name) continue;
		if(!args[0].has_data() || args[0].get_type()->get_kind() != type_data::tk_array ||
			!args[1].has_data() || args[1].get_type()->get_kind() != type_data::tk_real) return;
		const auto n = args[1].as_real();
		const auto length = args[0].length_as_array();
		int index;
		if(!TryInt32(n, index) || n != index) f.code = "array.index";
		else if(length <= INT_MAX && (index < 0 || unsigned(index) >= length)) {
			f.code = "array.bounds";
			f.index = index;
			f.length = static_cast<int>(length);
		}
		return;
	}
}

// Capture before a native call can unwind or restore a different VM thread.
// The engine owns each block. Do not save environment pointers, names of user
// functions, arguments or values. Ordinary instructions do no stack accounting.
const ScriptFailure* script_machine::capture_failure()
{
	if(!engine->diagnostics_ || bTerminate || failure_) return failure_.get();
	failure_.reset(new ScriptFailure());
	auto& f = *failure_;
	if(current_thread_index >= threads.length) return &f;

	const auto& sites = engine->diagnostics_->sites;
	auto location = [&](const environment* e) {
		const auto group = sites.find(e->sub);
		if(group != sites.end()) {
			const auto pos = group->second.find(e->ip - 1);
			if(pos != group->second.end()) return pos->second;
		}
		return ScriptSite{e->sub->codes.at[e->ip - 1].line};
	};
	auto active = [](const environment* e) {
		return e && e->ip && e->ip <= e->sub->codes.length;
	};
	auto* current = threads.at[current_thread_index];
	if(!active(current)) return &f;
	f.hasStack = true;
	f.site = location(current);
	const auto& cmd = current->sub->codes.at[current->ip - 1];
	if((cmd.command == script_engine::pc_call || cmd.command == script_engine::pc_call_and_push_result)
		&& cmd.sub && cmd.sub->func) {
		if(f.site.native) f.api = cmd.sub->name;
		if(cmd.arguments == 2 && current->stack.length >= 2)
			describe_index(f, cmd.sub->func, cmd.sub->name, current->stack.at + current->stack.length - 2);
	}

	// A lexical parent need not be the caller (tasks and nested events).
	// Bound traversal of internal scope/loop blocks as well as output frames.
	for(unsigned hops = 0; current->parent; ++hops) {
		auto* parent = current->parent;
		if(hops == 32 || current->sub->kind == script_engine::bk_microthread) {
			f.truncated = true;
			break;
		}
		if(!active(parent)) {
			f.truncated = parent->sub != engine->main_block;
			break;
		}
		const auto& call = parent->sub->codes.at[parent->ip - 1];
		if((call.command != script_engine::pc_call && call.command != script_engine::pc_call_and_push_result)
			|| call.sub != current->sub) {
			f.truncated = parent->sub != engine->main_block;
			break;
		}
		if(current->sub->kind == script_engine::bk_function || current->sub->kind == script_engine::bk_sub) {
			if(f.callers.size() == ScriptFailure::maxCallers) {
				f.truncated = true;
				break;
			}
			f.callers.push_back(location(parent).line);
		}
		current = parent;
	}
	return &f;
}

void script_machine::describe_types(type_data* expected, type_data* actual)
{
	if(capture_failure()) {
		failure_->code = "type.mismatch";
		if(failure_->api == "append") failure_->argument = 2;
		failure_->expectedType = diagnostic_type(expected);
		failure_->actualType = diagnostic_type(actual);
	}
}

void script_machine::type_mismatch(type_data* expected, type_data* actual, unsigned element)
{
	describe_types(expected, actual);
	error_types = " reason=type_mismatch";
	if(element)error_types += " element=" + std::to_string(element);
	error_types += " expected=" + diagnostic_type(expected) + " actual=" + diagnostic_type(actual);
	raise_error(L"variable type mismatch\r\n(型が一致しません)");
}

/* script_machine */

// Only VMs which resolve a Task:: name have this side table. One slot per
// runnable thread (including the ungrouped root), not per lexical frame.
struct script_machine::task_groups
{
	struct task
	{
		std::wstring member, spawn;
		bool starting = true;
		bool stopping = false;
		bool effect = false;
		bool pinned = false; // A native callback on this thread re-entered the VM.
	};
	std::vector<task> slots;
	std::map<std::wstring, std::weak_ptr<const bool>> closed;
	bool pending = false;
	unsigned eventDepth = 0;

	task_groups() : slots(1) {}

	bool start(unsigned caller)
	{
		const auto& parent = slots[caller];
		const auto& name = parent.spawn.empty() ? parent.member : parent.spawn;
		if(closed.count(name))return false;
		task child;
		child.member = name;
		// A later independent start, even under the same name, is not
		// part of the wait. Only a tracked parent can extend its lifetime.
		child.effect = parent.effect && name == parent.member;
		slots.insert(slots.begin() + caller + 1, std::move(child));
		return true;
	}

	// Every handler has its own root spawn setting. The task calling
	// NotifyEvent may move in either direction as other tasks start or stop.
	struct event_scope
	{
		script_machine& vm;
		environment* caller;
		std::wstring spawn;
		explicit event_scope(script_machine& m) : vm(m), caller(nullptr)
		{
			++vm.groups_->eventDepth;
			auto& slots = vm.groups_->slots;
			spawn.swap(slots[0].spawn);
			if(vm.current_thread_index)
			{
				caller = vm.threads[vm.current_thread_index];
				slots[vm.current_thread_index].pinned = true;
			}
		}
		~event_scope()
		{
			--vm.groups_->eventDepth;
			auto& slots = vm.groups_->slots;
			spawn.swap(slots[0].spawn);
			vm.current_thread_index = 0;
			if(!caller)return;
			for(unsigned i = 1; i < vm.threads.size(); ++i)
			{
				if(vm.threads[i] != caller)continue;
				slots[i].pinned = false;
				// An inner handler can request a stop but must not
				// retire this task until its native call has returned.
				if(slots[i].stopping)vm.groups_->pending = true;
				vm.current_thread_index = i;
				return;
			}
			assert(false); // A pinned caller must not run or be released.
		}
	};
};

bool script_machine::set_spawn_group(const std::wstring& name)
{
	groups_->slots[current_thread_index].spawn = name;
	return true;
}

bool script_machine::stop_group(const std::wstring& name)
{
	if(name.empty())return false;
	auto& hold = groups_->closed[name];
	if(syncEvent_)hold = syncEvent_->active;
	for(auto& task : groups_->slots)
		if(task.member == name)task.stopping = groups_->pending = true;
	return true;
}

int script_machine::group_count(const std::wstring& name) const
{
	if(name.empty())return -1;
	int count = 0;
	for(const auto& task : groups_->slots)
		if(task.member == name)++count;
	return count;
}

bool script_machine::enable_group(const std::wstring& name)
{
	if(group_count(name) != 0)return false;
	auto it = groups_->closed.find(name);
	if(it != groups_->closed.end())
	{
		auto hold = it->second.lock();
		if(hold && (*hold || (syncEvent_ && hold == syncEvent_->active)))return false;
		groups_->closed.erase(it);
	}
	return true;
}

bool script_machine::request_effect(const bool* launch, const std::wstring& name, int frames)
{
	if(!syncEvent_ || syncEvent_->active.get() != launch || current_thread_index != 0 ||
		syncEvent_->effectFrames || name.empty() || (groups_ && groups_->closed.count(name)))return false;
	syncEvent_->effectGroup = name;
	syncEvent_->effectFrames = frames;
	return true;
}

bool script_machine::capture_effect(const std::wstring& name)
{
	// A script using only Attack:: names has no grouped tasks.
	if(!groups_)return false;
	bool any = false;
	for(auto& task : groups_->slots)
		if(task.member == name)task.effect = any = true;
	return any;
}

bool script_machine::has_effect() const
{
	if(groups_)
		for(const auto& task : groups_->slots)
			if(task.effect)return true;
	return false;
}

void script_machine::stop_effect()
{
	if(!groups_)return;
	for(auto& task : groups_->slots)
	{
		if(!task.effect)continue;
		task.effect = false;
		task.stopping = groups_->pending = true;
	}
	// Frame end is already a safe point. A close or deletion from a
	// script, including a nested notification, needs the native return.
	if(groups_->pending && !groups_->eventDepth)finish_stops();
}

script_machine::script_machine(script_engine * the_engine)
{
	assert(!the_engine->get_error());
	engine = the_engine;
	if(engine->usesTaskGroups_)groups_.reset(new task_groups);
	literals_.reserve(engine->literals_.size());
	for (const auto& literal : engine->literals_)
		literals_.push_back(literal.copy_literal());
	// Compilation is complete. Blocks live in the engine's stable list.
	eventBlock_ = lookup("Event");
	mainLoopBlock_ = lookup("MainLoop");
	data = NULL;
	error_line = -1;
	current_thread_index = 0;
	finished = stopped = resuming = false;

	first_using_environment = NULL;
	last_using_environment = NULL;
	first_garbage_environment = NULL;
	last_garbage_environment = NULL;

	error = false;
	bTerminate = false;
}

script_machine::~script_machine()
{
	while(first_using_environment != NULL)
	{
		environment * object = first_using_environment;
		first_using_environment = first_using_environment->succ;
		delete object;
	}

	while(first_garbage_environment != NULL)
	{
		environment * object = first_garbage_environment;
		first_garbage_environment = first_garbage_environment->succ;
		delete object;
	}
}

script_machine::environment * script_machine::new_environment(environment * parent, script_engine::block * b)
{
	environment * result = NULL;

	if(first_garbage_environment != NULL)
	{
		//ごみ回収
		result = first_garbage_environment;
		first_garbage_environment = result->succ;
		* ((result->succ != NULL) ? & result->succ->pred : & last_garbage_environment) = result->pred;
	}

	if(result == NULL)
	{
		result = new environment;
	}

	result->parent = parent;
	result->ref_count = 1;
	result->sub = b;
	result->ip = 0;
	result->has_result = false;

	//使用中リストへの追加
	result->pred = last_using_environment;
	result->succ = NULL;
	* ((result->pred != NULL) ? & result->pred->succ : & first_using_environment) = result;
	last_using_environment = result;

	return result;
}

void script_machine::dispose_environment(environment * object)
{
	assert(object->ref_count == 0);

	// The return value has already been retained by the caller. Idle
	// environments keep small buffers, never the previous call's values.
	if(object->variables.capacity > 16)
		object->variables.release();
	else
		object->variables.clear();
	object->stack.clear();
	if(object->bindingVersions.capacity() > 16)
		std::vector<unsigned long long>().swap(object->bindingVersions);
	else
		object->bindingVersions.clear();

	//使用中リストからの削除
	* ((object->pred != NULL) ? & object->pred->succ : & first_using_environment) = object->succ;
	* ((object->succ != NULL) ? & object->succ->pred : & last_using_environment) = object->pred;

	//ごみリストへの追加
	object->pred = last_garbage_environment;
	object->succ = NULL;
	* ((object->pred != NULL) ? & object->pred->succ : & first_garbage_environment) = object;
	last_garbage_environment = object;
}

// Drop one activation. A surviving child can still hold the lexical parent,
// even when that parent has returned or belongs to a stopped task.
void script_machine::release_frame(environment* frame)
{
	while(--frame->ref_count == 0)
	{
		auto* parent = frame->parent;
		dispose_environment(frame);
		frame = parent;
	}
}

void script_machine::yield_grouped(environment* frame)
{
	// Until the first yield (or immediate return/stop), resume the actual
	// caller. A nested event can have inserted a sleeping sibling before us.
	auto& self = groups_->slots[current_thread_index];
	const bool starting = current_thread_index && self.starting;
	self.starting = false;
	unsigned i = current_thread_index ? current_thread_index : threads.size();
	unsigned previous = threads.size();
	while(i > 0)
	{
		const auto& candidate = groups_->slots[--i];
		if(candidate.pinned || candidate.stopping)continue;
		if(previous == threads.size())previous = i;
		if(syncEvent_ || starting)
		{
			auto* parent = frame->parent;
			while(parent && parent != threads[i])parent = parent->parent;
			if(!parent)continue;
		}
		current_thread_index = i;
		return;
	}
	// Outside a synchronous notification a fresh task may have stopped
	// its own caller. Continue in the usual order among surviving threads.
	if(!syncEvent_ && previous < threads.size())
	{
		current_thread_index = previous;
		return;
	}
	raise_error(L"Missing task caller.");
}

// This is a native-return boundary. No bytecode runs during the sweep.
// A suspended native call still owns its arguments and instruction pointer;
// keep its request pending until its own return.
void script_machine::finish_stops()
{
	auto& slots = groups_->slots;
	if(slots[current_thread_index].stopping)yield_grouped(threads[current_thread_index]);
	groups_->pending = false;
	unsigned next = 1;
	for(unsigned i = 1; i < threads.size(); ++i)
	{
		if(slots[i].stopping && !slots[i].pinned)
		{
			auto* frame = threads[i];
			for(;;)
			{
				auto* parent = frame->parent;
				const bool last = frame->sub->kind == script_engine::bk_microthread;
				// Discard incomplete expressions, including pending results.
				// Variables remain available to surviving lexical children.
				frame->stack.clear();
				release_frame(frame);
				if(last)break;
				frame = parent;
			}
			continue;
		}
		if(i == current_thread_index)current_thread_index = next;
		if(next != i)
		{
			threads[next] = threads[i];
			slots[next] = std::move(slots[i]);
		}
		++next;
	}
	while(threads.size() > next)threads.pop_back();
	slots.resize(next);
}

void script_machine::run()
{
	ScriptApiTiming vmTiming;
	if(bTerminate)return;

	assert(!error);
	if(first_using_environment == NULL)
	{
		error_line = -1;
		threads.clear();
		threads.push_back(new_environment(NULL, engine->main_block));
		current_thread_index = 0;
		finished = false;
		stopped = false;
		resuming = false;

		while(!finished && !bTerminate)
		{
			advance();
		}
	}
}

void script_machine::resume()
{
	ScriptApiTiming vmTiming;
	if(bTerminate)return;

	assert(!error);
	assert(stopped);
	stopped = false;
	finished = false;
	resuming = true;
	while(!finished && !bTerminate)
	{
		advance();
	}
}

script_engine::block* script_machine::lookup(const std::string& name) const
{
	auto it = engine->events.find(name);
	return it == engine->events.end() ? nullptr : it->second;
}

script_engine::block* script_machine::findEvent(const std::string& name) const
{
	if(name == "Event")return eventBlock_;
	if(name == "MainLoop")return mainLoopBlock_;
	return lookup(name);
}

bool script_machine::in_initialize() const
{
	// Neither a task nor a nested @Event inherits the caller's authority.
	if(current_thread_index != 0 || threads.size() == 0)return false;
	auto* init = lookup("Initialize");
	for(auto* frame = threads[0]; frame; frame = frame->parent)
	{
		if(frame->sub == eventBlock_)return false;
		if(frame->sub == init)return true;
	}
	return false;
}

void script_machine::call(const std::string& event_name)
{
	ScriptApiTiming vmTiming;
	if(bTerminate)return;

	assert(!error);
	assert(!stopped);
	if(auto* event = findEvent(event_name))
	{
		run();	//念のため

		if(groups_)
		{
			task_groups::event_scope scope(*this);
			run_event(event);
			return;
		}
		const unsigned threadIndex = current_thread_index;
		const unsigned threadCount = threads.size();
		run_event(event);
		current_thread_index = threadIndex;
		// The synchronous root cannot yield into suspended tasks. Any tasks
		// left by this nested event were inserted before its task caller.
		if(syncEvent_ && threadIndex != 0)
		{
			assert(threads.size() >= threadCount);
			current_thread_index += threads.size() - threadCount;
		}
	}
}

void script_machine::run_event(script_engine::block* event)
{
	current_thread_index = 0;

	++(threads[0]->ref_count);
	threads[0] = new_environment(threads[0], event);

	finished = false;
	// A native callback may re-enter this VM. Stop after popping this
	// handler, before consuming the suspended caller's next instruction.
	environment* eventRoot = threads[0];
	while(!finished && !bTerminate)
	{
		advance(eventRoot);
	}
	// A reentrant handler's failure must also stop its suspended caller.
	// Otherwise the failed RHS can still reach a pending assignment.
	finished = error;
}

bool script_machine::has_event(const std::string& event_name)
{
	assert(!error);
	return findEvent(event_name) != nullptr;
}

int script_machine::get_current_line()
{
	environment * current = threads.at[current_thread_index];
	script_engine::code * c = & (current->sub->codes.at[current->ip]);
	return c->line;
}

// Plain assignment permits switching array types when at least one
// array is nonempty. A compound result must also match the saved element.
static bool assignment_compatible(const value& dest, const value& src)
{
	return !dest.has_data() || dest.get_type() == src.get_type()
		|| (dest.get_type()->get_kind() == type_data::tk_array && src.get_type()->get_kind() == type_data::tk_array
			&& (dest.length_as_array() > 0 || src.length_as_array() > 0));
}

// The lexical owner stays alive through the frame's parent chain. Resolve
// the slot afresh because evaluating script code can grow either buffer.
void script_machine::indexed_assignment(environment* frame, const script_engine::code& op)
{
	auto* owner = frame;
	while(owner && owner->sub->level != op.level) owner = owner->parent;
	if(!owner || op.variable >= owner->variables.length || !owner->variables[op.variable].has_data())
	{
		raise_error(L"you are using a variable that has not been set yet.\r\n"
			L"(一回も代入していない変数を使おうとしました)");
		return;
	}
	auto& target = owner->variables[op.variable];
	auto& pending = frame->indexed;
	auto& versions = owner->bindingVersions;
	const bool array = target.get_type()->get_kind() == type_data::tk_array;
	const unsigned length = array ? target.length_as_array() : 0;
	if(op.command == script_engine::pc_begin_index)
	{
		if(versions.size() <= op.variable) versions.resize(op.variable + 1);
		pending.binding = versions[op.variable];
		pending.length = length;
		pending.element = nullptr;
		return;
	}
	if(op.variable >= versions.size() || pending.binding != versions[op.variable] || pending.length != length)
	{
		raise_error(L"Indexed assignment target was rebound or resized.\r\n"
			L"(添字代入の途中で対象の変数または配列の長さが変更されました)");
		return;
	}

	auto& stack = frame->stack;
	assert(stack.length);
	if(op.command == script_engine::pc_plain_index || op.command == script_engine::pc_compound_index)
	{
		value key = stack.back();
		if(op.command == script_engine::pc_compound_index &&
			(!key.has_data() || key.get_type()->get_kind() != type_data::tk_real))
		{
			if(capture_failure()) failure_->code = "array.index";
			raise_error(L"An integer array index is required.\r\n(配列の添字には整数が必要です)");
			return;
		}
		// index! still validates the original key (including fractions and
		// bounds) and returns the retained old element before the RHS runs.
		pending.position = ScriptIndex(key.as_real());
		target.unique(); // index! may detach the old element.
		stack.back() = target;
		stack.push_back(key);
		return;
	}
	if(!stack.back().has_data())
	{
		raise_error(L"Indexed assignment requires a value.\r\n(添字代入に値がありません)");
		return;
	}
	if(op.command == script_engine::pc_check_operand)
	{
		assert(stack.length >= 2);
		const auto& old = stack[stack.length - 2];
		if(!old.has_data() || !old.get_type())
		{
			raise_error(L"Missing array element.\r\n(配列要素に値がありません)");
			return;
		}
		pending.element = old.get_type();
		return;
	}

	assert(op.command == script_engine::pc_store_index);
	if(!array || pending.position < 0 || unsigned(pending.position) >= length)
	{
		raise_error(L"Array index out of bounds.\r\n(配列のサイズを超えています)");
		return;
	}
	const auto& dest = target.index_as_array(pending.position);
	const auto& src = stack.back();
	if(pending.element && src.get_type() != pending.element)
	{
		type_mismatch(pending.element, src.get_type());
		return;
	}
	if(!assignment_compatible(dest, src))
	{
		describe_types(dest.get_type(), src.get_type());
		raise_error(L"A variable was changing it's value type.\r\n(代入によって型が変えられようとしました)");
		return;
	}
	// Detach at commit, including aliases acquired by the RHS. A plain
	// indexed store may itself surround a compound store to the same slot.
	target.unique();
	target.index_as_array(pending.position) = src;
	stack.pop_back();
}

void script_machine::advance(environment* eventRoot)
{
	assert(current_thread_index < threads.length);
	environment * current = threads.at[current_thread_index];

	if(current->ip >= current->sub->codes.length)
	{
		environment * removing = current;
		current = current->parent;

		if(current == NULL)
		{
			finished = true;
		}
		else
		{
			if(removing == eventRoot)finished = true;
			threads[current_thread_index] = current;

			if(removing->has_result)
			{
				// A function with no parameters, locals or return expression may
				// never have allocated its result slot. Do not read slot zero.
				if(!removing->variables.length)
				{
					error_line = current->sub->codes[current->ip - 1].line;
					raise_error(L"Function did not return a value.\r\n(関数から値が返されませんでした)");
				}
				else current->stack.push_back(removing->variables.at[0]);
			}
			else if(removing->sub->kind == script_engine::bk_microthread)
			{
				const unsigned index = current_thread_index;
				yield(removing);
				threads.erase(threads.begin() + index);
				if(groups_)groups_->slots.erase(groups_->slots.begin() + index);
			}

			assert(removing->stack.length == 0);

			release_frame(removing);
		}
	}
	else
	{
		script_engine::code * c = & (current->sub->codes.at[current->ip]);
		error_line = c->line;	//ぉ
		++(current->ip);

		switch(c->command)
		{
			case script_engine::pc_assign:
				{
					stack_t * stack = & current->stack;
					assert(stack->length > 0);
					for(environment * i = current; i != NULL; i = i->parent)
					{
						if(i->sub->level == c->level)
						{
							variables_t * vars = & i->variables;
							if(vars->length <= c->variable)
							{
								while(vars->capacity <= c->variable) vars->expand();
								vars->length = c->variable + 1;
							}
							value * dest = & (vars->at[c->variable]);
							value * src = & stack->at[stack->length - 1];
							if(!assignment_compatible(*dest, *src))
							{
								std::wstring error;
								error += L"A variable was changing it's value type.\r\n";
								error += L"(代入によって型が変えられようとしました)";
								describe_types(dest->get_type(), src->get_type());
								raise_error(error);
							}
							// Even a = a or rebinding back to the original value invalidates a pending store.
							if(c->variable < i->bindingVersions.size()) ++i->bindingVersions[c->variable];
							* dest = * src;
							stack->pop_back();
							break;
						}
					}
				}
				break;

			case script_engine::pc_begin_index:
			case script_engine::pc_plain_index:
			case script_engine::pc_compound_index:
			case script_engine::pc_check_operand:
			case script_engine::pc_store_index:
				indexed_assignment(current, *c);
				break;

			case script_engine::pc_assign_writable:
				{
					stack_t * stack = & current->stack;
					assert(stack->length >= 2);
					value * dest = & stack->at[stack->length - 2];
					value * src = & stack->at[stack->length - 1];
					if(!assignment_compatible(*dest, *src))
					{
						std::wstring error;
						error += L"A variable was changing it's value type.\r\n";
						error += L"(代入によって型が変えられようとしました)";
						describe_types(dest->get_type(), src->get_type());
						raise_error(error);
					}
					else
					{
						dest->overwrite(* src);
						stack->pop_back();
						stack->pop_back();
						//stack->length -= 2;
					}
				}
				break;

			case script_engine::pc_continue_loop:
				// Finish the inline blocks and the loop body normally. The caller's
				// next instruction already handles the condition, step or back edge.
				for(environment * i = current; i != NULL; i = i->parent)
				{
					const auto kind = i->sub->kind;
					if(kind != script_engine::bk_normal && kind != script_engine::bk_loop)
						break;
					i->ip = i->sub->codes.length;
					if(kind == script_engine::bk_loop)
						break;
				}
				break;

			case script_engine::pc_break_loop:
			case script_engine::pc_break_routine:
				for(environment * i = current; i != NULL; i = i->parent)
				{
					i->ip = i->sub->codes.length;

					if(c->command == script_engine::pc_break_loop)
					{
						if(i->sub->kind == script_engine::bk_loop)
						{
							environment * e = i->parent;
							assert(e != NULL);
							do
								++(e->ip);
							while(e->sub->codes.at[e->ip - 1].command != script_engine::pc_loop_back);
							break;
						}
					}
					else
					{
						if(i->sub->kind == script_engine::bk_sub || i->sub->kind == script_engine::bk_function
						   || i->sub->kind == script_engine::bk_microthread)
							   break;
						else if (i->sub->kind == script_engine::bk_loop)
							i->parent->stack.clear(); /*小細工もいいところ*/
					}
				}
				break;

			case script_engine::pc_call:
			case script_engine::pc_call_and_push_result:
				{
					stack_t * current_stack = & current->stack;
					assert(current_stack->length >= c->arguments);
					if(c->sub->func != NULL)
					{
						//ネイティブ呼び出し
						value * argv = & ((* current_stack).at[current_stack->length - c->arguments]);
						value ret;
						StartupLog::NativeCall call(c->sub->name.c_str(), c->line);
						{
							ScriptApiTiming timing(c->sub->name, c->line);
							ret = c->sub->func(this, c->arguments, argv);
						}
						// The caller reports VM errors after the NativeCall scope has ended.
						if(error)error_api = c->sub->name;
						if(stopped)
						{
							--(current->ip);
						}
						else
						{
							resuming = false;
							//詰まれた引数を削除
							for(int i = 0; i < c->arguments; ++i) current_stack->pop_back();
							//current_stack->length -= c->arguments;
							//戻り値
							if(c->command == script_engine::pc_call_and_push_result)
								current_stack->push_back(ret);
						}
						if(groups_ && groups_->pending)finish_stops();
					}
					else if(c->sub->kind == script_engine::bk_microthread)
					{
						// Arguments have already been evaluated. A rejected start
						// consumes them without creating a frame or running a child.
						if(groups_ && !groups_->start(current_thread_index))
						{
							for(int i = 0; i < c->arguments; ++i)current_stack->pop_back();
							break;
						}
						//マイクロスレッド起動
						++(current->ref_count);
						environment * e = new_environment(current, c->sub);
						++current_thread_index;
						threads.insert(threads.begin() + current_thread_index, e);
						//引数の積み替え
						for(unsigned i = 0; i < c->arguments; ++i)
						{
							e->stack.push_back(current_stack->at[current_stack->length - 1]);
							current_stack->pop_back();
						}
					}
					else
					{
						//スクリプト間の呼び出し
						++(current->ref_count);
						environment * e = new_environment(current, c->sub);
						e->has_result = c->command == script_engine::pc_call_and_push_result;
						threads[current_thread_index] = e;
						//引数の積み替え
						for(unsigned i = 0; i < c->arguments; ++i)
						{
							e->stack.push_back(current_stack->at[current_stack->length - 1]);
							current_stack->pop_back();
						}
					}
				}
				break;

			case script_engine::pc_case_begin:
			case script_engine::pc_case_end:
				break;

			case script_engine::pc_case_if:
			case script_engine::pc_case_if_not:
			case script_engine::pc_case_next:
				{
					bool exit = true;
					if(c->command != script_engine::pc_case_next)
					{
						stack_t * current_stack = & current->stack;
						exit = current_stack->at[current_stack->length - 1].as_boolean();
						if(c->command == script_engine::pc_case_if_not)
							exit = !exit;
						current_stack->pop_back();
					}
					if(exit)
					{
						int nested = 0;
						for( ; ; )
						{
							switch(current->sub->codes.at[current->ip].command)
							{
								case script_engine::pc_case_begin:
									++nested;
									break;
								case script_engine::pc_case_end:
									--nested;
									if(nested < 0)
										goto next;
									break;
								case script_engine::pc_case_next:
									if(nested == 0 && c->command != script_engine::pc_case_next)
									{
										++(current->ip);
										goto next;
									}
									break;
							}
							++(current->ip);
						}
					next:
#ifdef _MSC_VER
						;
#endif
					}
				}
				break;

			case script_engine::pc_compare_e:
			case script_engine::pc_compare_g:
			case script_engine::pc_compare_ge:
			case script_engine::pc_compare_l:
			case script_engine::pc_compare_le:
			case script_engine::pc_compare_ne:
				{
					stack_t * stack = & current->stack;
					value & t = stack->at[stack->length - 1];
					long double r = t.as_real();
					bool b;
					switch(c->command)
					{
						case script_engine::pc_compare_e:
							b = r == 0;
							break;
						case script_engine::pc_compare_g:
							b = r > 0;
							break;
						case script_engine::pc_compare_ge:
							b = r >= 0;
							break;
						case script_engine::pc_compare_l:
							b = r < 0;
							break;
						case script_engine::pc_compare_le:
							b = r <= 0;
							break;
						case script_engine::pc_compare_ne:
							b = r != 0;
							break;
					}
					t.set(engine->get_boolean_type(), b);
				}
				break;

			case script_engine::pc_dup:
				{
					stack_t * stack = & current->stack;
					assert(stack->length > 0);
					stack->push_back(stack->at[stack->length - 1]);
				}
				break;

			case script_engine::pc_dup2:
				{
					stack_t * stack = & current->stack;
					int len = stack->length;
					assert(len >= 2);
					stack->push_back(stack->at[len - 2]);
					stack->push_back(stack->at[len - 1]);
				}
				break;

			case script_engine::pc_loop_back:
				current->ip = c->ip;
				break;

			case script_engine::pc_loop_ascent:
				{
					stack_t * stack = & current->stack;
					value * i = & stack->at[stack->length - 1];
					if(i->as_real() <= 0)
					{
						do
							++(current->ip);
						while(current->sub->codes.at[current->ip - 1].command != script_engine::pc_loop_back);
					}
					current->stack.pop_back();
				}
				break;

			case script_engine::pc_loop_descent:
				{
					stack_t * stack = & current->stack;
					value * i = & stack->at[stack->length - 1];
					if(i->as_real() >= 0)
					{
						do
							++(current->ip);
						while(current->sub->codes.at[current->ip - 1].command != script_engine::pc_loop_back);
					}
					current->stack.pop_back();
				}
				break;

			case script_engine::pc_loop_count:
				{
					stack_t * stack = & current->stack;
					value * i = & stack->at[stack->length - 1];
					assert(i->get_type()->get_kind() == type_data::tk_real);
					long double r = i->as_real();
					if(r > 0)
						i->set(engine->get_real_type(), r - 1);
					else
					{
						do
							++(current->ip);
						while(current->sub->codes.at[current->ip - 1].command != script_engine::pc_loop_back);
					}
				}
				break;

			case script_engine::pc_loop_if:
				{
					stack_t * stack = & current->stack;
					bool c = stack->at[stack->length - 1].as_boolean();
					current->stack.pop_back();
					if(!c)
					{
						do
							++(current->ip);
						while(current->sub->codes.at[current->ip - 1].command != script_engine::pc_loop_back);
					}
				}
				break;

			case script_engine::pc_pop:
				assert(current->stack.length > 0);
				current->stack.pop_back();
				break;

			case script_engine::pc_push_value:
				current->stack.push_back(literals_[c->literal]);
				break;

			case script_engine::pc_push_variable:
			case script_engine::pc_push_variable_writable:
				for(environment * i = current; i != NULL; i = i->parent)
				{
					if(i->sub->level == c->level)
					{
						variables_t * vars = & i->variables;
						if(vars->length <= c->variable || !((* vars).at[c->variable].has_data()))
						{
							std::wstring error;
							error += L"you are using a variable that has not been set yet.\r\n";
							error += L"(一回も代入していない変数を使おうとしました)";
							raise_error(error);
						}
						else
						{
							value * var = & (* vars).at[c->variable];
							if(c->command == script_engine::pc_push_variable_writable)
								var->unique();
							current->stack.push_back(* var);
						}
						break;
					}
				}
				break;

			case script_engine::pc_swap:
				{
					int len = current->stack.length;
					assert(len >= 2);
					value t = current->stack[len - 1];
					current->stack[len - 1] = current->stack[len - 2];
					current->stack[len - 2] = t;
				}
				break;

			case script_engine::pc_yield:
				if(syncEvent_ && current_thread_index == 0)
					raise_error(L"Attack::End is synchronous. Use a task to yield.");
				else yield(current);
				break;

			default:
				assert(false);
		}
	}
}

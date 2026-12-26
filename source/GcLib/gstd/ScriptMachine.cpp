#include "Script.hpp"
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

void script_machine::type_mismatch(type_data* expected, type_data* actual, unsigned element)
{
	error_types = " reason=type_mismatch";
	if(element)error_types += " element=" + std::to_string(element);
	error_types += " expected=" + diagnostic_type(expected) + " actual=" + diagnostic_type(actual);
	raise_error(L"variable type mismatch\r\n(型が一致しません)");
}

/* script_machine */

script_machine::script_machine(script_engine * the_engine)
{
	assert(!the_engine->get_error());
	engine = the_engine;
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

	//使用中リストからの削除
	* ((object->pred != NULL) ? & object->pred->succ : & first_using_environment) = object->succ;
	* ((object->succ != NULL) ? & object->succ->pred : & last_using_environment) = object->pred;

	//ごみリストへの追加
	object->pred = last_garbage_environment;
	object->succ = NULL;
	* ((object->pred != NULL) ? & object->pred->succ : & first_garbage_environment) = object;
	last_garbage_environment = object;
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

void script_machine::call(const std::string& event_name)
{
	ScriptApiTiming vmTiming;
	if(bTerminate)return;

	assert(!error);
	assert(!stopped);
	if(auto* event = findEvent(event_name))
	{
		run();	//念のため

		int threadIndex = current_thread_index;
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
		finished = false;
		current_thread_index = threadIndex;
	}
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
				assert(current != NULL && removing->variables.length > 0);
				current->stack.push_back(removing->variables.at[0]);
			}
			else if(removing->sub->kind == script_engine::bk_microthread)
			{
				threads.erase(threads.begin() + current_thread_index);
				yield();
			}

			assert(removing->stack.length == 0);

			for( ; ; )
			{
				--(removing->ref_count);
				if(removing->ref_count > 0)
					break;
				environment * next = removing->parent;
				dispose_environment(removing);
				removing = next;
			}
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
							if(dest->has_data() && dest->get_type() != src->get_type()
							   && !(dest->get_type()->get_kind() == type_data::tk_array
							   && src->get_type()->get_kind() == type_data::tk_array
							   && (dest->length_as_array() > 0 || src->length_as_array() > 0)))
							{
								std::wstring error;
								error += L"A variable was changing it's value type.\r\n";
								error += L"(代入によって型が変えられようとしました)";
								raise_error(error);
							}
							* dest = * src;
							stack->pop_back();
							break;
						}
					}
				}
				break;

			case script_engine::pc_assign_writable:
				{
					stack_t * stack = & current->stack;
					assert(stack->length >= 2);
					value * dest = & stack->at[stack->length - 2];
					value * src = & stack->at[stack->length - 1];
					if(dest->has_data() && dest->get_type() != src->get_type()
					   && !(dest->get_type()->get_kind() == type_data::tk_array && src->get_type()->get_kind() == type_data::tk_array
					   && (dest->length_as_array() > 0 || src->length_as_array() > 0)))
					{
						std::wstring error;
						error += L"A variable was changing it's value type.\r\n";
						error += L"(代入によって型が変えられようとしました)";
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
					}
					else if(c->sub->kind == script_engine::bk_microthread)
					{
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
				current->stack.push_back(c->data);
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
				yield();
				break;

			default:
				assert(false);
		}
	}
}

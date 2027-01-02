/* ---------------------------------- */
/* 2004..2005 YT、mkm(本体担当ですよ)*/
/* このソースコードは煮るなり焼くなり好きにしろライセンスの元で配布します。*/
/* A-3、A-4に従い、このソースを組み込んだ.exeにはライセンスは適用されません。*/
/* ---------------------------------- */
/* NYSL Version 0.9982 */
/* A. 本ソフトウェアは Everyone'sWare です。このソフトを手にした一人一人が、*/
/*    ご自分の作ったものを扱うのと同じように、自由に利用することが出来ます。*/
/* A-1. フリーウェアです。作者からは使用料等を要求しません。*/
/* A-2. 有料無料や媒体の如何を問わず、自由に転載・再配布できます。*/
/* A-3. いかなる種類の 改変・他プログラムでの利用 を行っても構いません。*/
/* A-4. 変更したものや部分的に使用したものは、あなたのものになります。*/
/*      公開する場合は、あなたの名前の下で行って下さい。*/
/* B. このソフトを利用することによって生じた損害等について、作者は */
/*    責任を負わないものとします。各自の責任においてご利用下さい。*/
/* C. 著作者人格権は ○○○○ に帰属します。著作権は放棄します。*/
/* D. 以上の３項は、ソース・実行バイナリの双方に適用されます。 */
/* ---------------------------------- */

#if !defined(__SCRIPT_H__)
#define __SCRIPT_H__

#pragma warning (disable:4786)	//STL Warning抑止
#pragma warning (disable:4018)	//signed と unsigned の数値を比較
#pragma warning (disable:4244)	//double' から 'float' に変換
#include<memory>
#include "ScriptFailure.hpp"
#include<list>
#include<mutex>
#include<vector>
#include<string>
#include<map>
#include<climits>
#include<stdexcept>


//重複宣言チェックをしない
//#define __SCRIPT_H__NO_CHECK_DUPLICATED

//-------- 汎用
namespace gstd
{
	std::string to_mbcs(std::wstring const & s);
	std::wstring to_wide(std::string const & s);

	template < typename T >
	class lightweight_vector
	{
	public:
		unsigned length;
		unsigned capacity;
		T * at;

		lightweight_vector() : length(0), capacity(0), at(NULL)
		{
		}

		lightweight_vector(lightweight_vector const & source);

		~lightweight_vector()
		{
			if(at != NULL)
			{
				delete[] at;
			}
		}

		lightweight_vector & operator = (lightweight_vector const & source);

		void expand();

		void push_back(T const & value)
		{
			if(length == capacity) expand();
			at[length] = value;
			++length;
		}

		void pop_back()
		{
			--length;

			at[length] = T();
		}

		void clear()
		{
			while(length)pop_back();
		}

		void release()
		{
			length = 0;
			if(at != NULL)
			{
				delete[] at;
				at = NULL;
				capacity = 0;
			}
		}

		unsigned size() const
		{
			return length;
		}

		T & operator[] (unsigned i)
		{
			return at[i];
		}

		T const & operator[] (unsigned i) const
		{
			return at[i];
		}

		T & back()
		{
			return at[length - 1];
		}

		T * begin()
		{
			return at;
		}

		void erase(T * pos);
		void insert(T * pos, T const & value);

	private:
		// Keep the original storage until every live element has been copied.
		std::unique_ptr<T[]> copy_storage(unsigned count) const
		{
			std::unique_ptr<T[]> copy(count ? new T[count] : nullptr);
			for(unsigned i = 0; i < length; ++i)copy[i] = at[i];
			return copy;
		}
	};

	template < typename T >
	lightweight_vector < T >::lightweight_vector(lightweight_vector const & source)
	{
		length = source.length;
		capacity = source.capacity;
		at = source.copy_storage(capacity).release();
	}

	template < typename T >
	lightweight_vector < T > & lightweight_vector < T >::operator = (lightweight_vector const & source)
	{
		if(this == &source)return *this;
		auto copy = source.copy_storage(source.capacity);
		length = source.length;
		capacity = source.capacity;
		delete[] at;
		at = copy.release();
		return * this;
	}

	template < typename T >
	void lightweight_vector < T >::expand()
	{
		if(capacity > UINT_MAX / 2)throw std::length_error("VM vector capacity exceeded");
		const unsigned next = capacity == 0 ? 4 : capacity * 2;
		auto copy = copy_storage(next);
		delete[] at;
		at = copy.release();
		capacity = next;
	}

	template < typename T >
	void lightweight_vector < T >::erase(T * pos)
	{
		for(T * i = pos; i + 1 < at + length; ++i)
			* i = * (i + 1);
		pop_back();
	}

	template < typename T >
	void lightweight_vector < T >::insert(T * pos, T const & value)
	{
		if(length == capacity)
		{
			const auto pos_index = at ? pos - at : 0;
			expand();
			pos = at + pos_index;
		}
		for(T * i = at + length; i > pos; --i)
		{
			* i = * (i - 1);
		}
		* pos = value;
		++length;
	}

	//-------- ここから

	class type_data
	{
	public:
		enum type_kind
		{
			tk_real, tk_char, tk_boolean, tk_array
		};

		type_data(type_kind k, type_data * t = NULL) : kind(k), element(t)
		{
		}

		type_data(type_data const & source) : kind(source.kind), element(source.element)
		{
		}

		//デストラクタはデフォルトに任せる

		type_kind get_kind()
		{
			return kind;
		}

		type_data * get_element()
		{
			return element;
		}

	private:
		type_kind kind;
		type_data * element;

		type_data & operator = (type_data const & source);
	};

	class value
	{
	public:
		value() : data(NULL)
		{
		}

		value(type_data * t, long double v)
		{
			data = new body();
			data->ref_count = 1;
			data->type = t;
			data->real_value = v;
		}

		value(type_data * t, wchar_t v)
		{
			data = new body();
			data->ref_count = 1;
			data->type = t;
			data->char_value = v;
		}

		value(type_data * t, bool v)
		{
			data = new body();
			data->ref_count = 1;
			data->type = t;
			data->boolean_value = v;
		}

		value(type_data * t, std::wstring v);

		value(value const & source)
		{
			data = source.data;
			if(data != NULL)
				++(data->ref_count);
		}

		~value()
		{
			release();
		}

		value & operator = (value const & source)
		{
			if(source.data != NULL)
			{
				++(source.data->ref_count);
			}
			release();
			data = source.data;
			return * this;
		}

		bool has_data() const
		{
			return data != NULL;
		}

		void set(type_data * t, long double v)
		{
			unique();
			data->type = t;
			data->real_value = v;
		}

		void set(type_data * t, bool v)
		{
			unique();
			data->type = t;
			data->boolean_value = v;
		}

		void append(type_data * t, value const & x);
		void concatenate(value const & x);

		long double as_real() const;
		wchar_t as_char() const;
		bool as_boolean() const;
		std::wstring as_string() const;
		unsigned length_as_array() const;
		value const & index_as_array(unsigned i) const;
		value & index_as_array(unsigned i);
		type_data * get_type() const;

		void unique() const
		{
			if(data == NULL)
			{
				data = new body();
				data->ref_count = 1;
				data->type = NULL;
			}
			else if(data->ref_count > 1)
			{
				--(data->ref_count);
				data = new body(* data);
				data->ref_count = 1;
			}
		}

		void overwrite(value const & source);	//危険！外から呼ぶな

	private:
		friend class script_machine;
		// Literal bodies in shared bytecode are read-only. Even copying a value
		// normally would modify its non-atomic reference count.
		value copy_literal() const
		{
			type_data* type = data->type;
			switch (type->get_kind()) {
			case type_data::tk_real: return value(type, data->real_value);
			case type_data::tk_char: return value(type, data->char_value);
			case type_data::tk_boolean: return value(type, data->boolean_value);
			case type_data::tk_array: {
				value copy;
				copy.unique();
				copy.data->type = type;
				for (unsigned i = 0; i < data->array_value.length; ++i)
					copy.data->array_value.push_back(data->array_value.at[i].copy_literal());
				return copy;
			}
			}
			throw std::logic_error("Invalid script literal type");
		}

		inline void release() 
		{
			if(data != NULL)
			{
				--(data->ref_count);
				if(data->ref_count == 0)
				{
					delete data;
				}
			}
		}
		struct body
		{
			int ref_count;
			type_data * type;
			lightweight_vector < value > array_value;

			union
			{
				long double real_value;
				wchar_t char_value;
				bool boolean_value;
			};
		};

		mutable body * data;
	};

	class script_engine;
	class script_machine;

	typedef value(* callback) (script_machine * machine, int argc, value const * argv);

	struct function
	{
		char const * name;
		callback func;
		unsigned arguments;
	};

	// Only the named production tables opt in to qualified lookup. A same-name
	// callback added by a host must not acquire a built-in alias.
	enum class BuiltinTable { Other, Operations, Client, Stage, Player, QualifiedClient, QualifiedStage, QualifiedDx,
		QualifiedControl, QualifiedAttack, QualifiedAttackConstant, QualifiedTask };
	using BindingRange = std::pair<size_t, BuiltinTable>; // exclusive end, origin
	class CompileProfile
	{
		std::vector<std::string> names_;
		std::vector<function> bindings_;
		std::vector<BindingRange> tableEnds_;
	public:
		enum class Lookup { Legacy, BuiltinNamespaces };
		static constexpr unsigned DoWhile = 1u << 0;
		static constexpr unsigned Continue = 1u << 1;
		static constexpr unsigned IndexedCompound = 1u << 2;
		static constexpr unsigned Constants = 1u << 3;
		const int version;
		const unsigned syntaxFeatures;
		const Lookup lookup;
		const unsigned abi = 1;
		const int encoding;
		const bool editorIncludes;

		CompileProfile(int generation, int encoding, bool editor, int count,
			const function* bindings, const std::vector<BindingRange>& ends = {});
		CompileProfile(const CompileProfile&) = delete;
		CompileProfile& operator=(const CompileProfile&) = delete;
		const function* Bindings() const { return bindings_.data(); }
		int Count() const { return static_cast<int>(bindings_.size()); }
		BuiltinTable TableAt(size_t index) const {
			for (const auto& range : tableEnds_)
				if (index < range.first) return range.second;
			return BuiltinTable::Other;
		}
		bool SameContext(const CompileProfile& other) const;
		bool operator==(const CompileProfile& other) const {
			return encoding == other.encoding && SameContext(other);
		}
	};
	using CompileProfilePtr = std::shared_ptr<const CompileProfile>;

	class script_type_manager
	{
	public:
		script_type_manager();

		type_data * get_real_type()
		{
			return real_type;
		}

		type_data * get_char_type()
		{
			return char_type;
		}

		type_data * get_boolean_type()
		{
			return boolean_type;
		}

		type_data * get_string_type()
		{
			return string_type;
		}

		type_data * get_array_type(type_data * element);
	private:
		script_type_manager(script_type_manager const &);
		script_type_manager & operator = (script_type_manager const & source);

		std::mutex arrayTypesLock_;
		std::list < type_data > types;	//中身のポインタを使うのでアドレスが変わらないようにlist
		type_data * real_type;
		type_data * char_type;
		type_data * boolean_type;
		type_data * string_type;
	};

	class script_engine
	{
	public:
		script_engine(script_type_manager * a_type_manager, std::string const & source, int funcc, function const * funcv);
		script_engine(script_type_manager * a_type_manager, std::vector<char> const & source, int funcc, function const * funcv);
		script_engine(script_type_manager* types, const std::vector<char>& source, CompileProfilePtr profile, bool detailed = false);
		virtual ~script_engine();
		const ScriptFailure* get_failure() const { return diagnostics_ ? &diagnostics_->compile : nullptr; }
		const CompileProfile& GetCompileProfile() const { return *profile_; }
		bool uses_attack() const { return usesAttack_; }

		void * data;	//クライアント用空間

		bool get_error()
		{
			return error;
		}

		std::wstring & get_error_message()
		{
			return error_message;
		}

		int get_error_line()
		{
			return error_line;
		}

		script_type_manager * get_type_manager()
		{
			return type_manager;
		}

		//compatibility
		type_data * get_real_type()
		{
			return type_manager->get_real_type();
		}

		type_data * get_char_type()
		{
			return type_manager->get_char_type();
		}

		type_data * get_boolean_type()
		{
			return type_manager->get_boolean_type();
		}

		type_data * get_array_type(type_data * element)
		{
			return type_manager->get_array_type(element);
		}

		type_data * get_string_type()
		{
			return type_manager->get_string_type();
		}

	#ifndef _MSC_VER
	private:
	#endif

		//コピー、代入演算子の自動生成を無効に
		bool usesAttack_ = false;
		bool usesTaskGroups_ = false;
		script_engine(script_engine const & source);
		script_engine & operator = (script_engine const & source);

		//エラー
		bool error;
		std::wstring error_message;
		int error_line;

		//型
		script_type_manager * type_manager;
		const CompileProfilePtr profile_;

		//中間コード
		enum command_kind
		{
			pc_assign, pc_assign_writable, pc_break_loop, pc_break_routine, pc_call, pc_call_and_push_result, pc_case_begin,
			   pc_case_end, pc_case_if, pc_case_if_not, pc_case_next, pc_compare_e, pc_compare_g, pc_compare_ge, pc_compare_l,
			   pc_compare_le, pc_compare_ne, pc_dup, pc_dup2, pc_loop_ascent, pc_loop_back, pc_loop_count, pc_loop_descent, pc_loop_if,
			   pc_pop, pc_push_value, pc_push_variable, pc_push_variable_writable, pc_swap, pc_yield, pc_continue_loop,
			   pc_begin_index, pc_plain_index, pc_compound_index, pc_check_operand, pc_store_index
		};

		struct block;

		struct code
		{
			command_kind command;
			int line;	//ソースコード上の行

			union
			{
				unsigned literal;
				struct
				{
					int level;	//assign/push_variableの変数の環境位置
					unsigned variable;	//assign/push_variableの変数のインデックス
				};
				struct
				{
					block * sub;	//call/call_and_push_resultの飛び先
					unsigned arguments;	//call/call_and_push_resultの引数の数
				};
				struct
				{
					int ip;	//loop_backの戻り先
				};
			};

			code()
			{
			}

			code(int the_line, command_kind the_command) : line(the_line), command(the_command)
			{
			}

			code(int the_line, command_kind the_command, int the_level, unsigned the_variable) : line(the_line), command(the_command), level(the_level), variable(the_variable)
			{
			}

			code(int the_line, command_kind the_command, block * the_sub, int the_arguments) : line(the_line), command(the_command), sub(the_sub),
			   arguments(the_arguments)
			   {
			}

			code(int the_line, command_kind the_command, int the_ip) : line(the_line), command(the_command), ip(the_ip)
			{
			}

		};

		std::vector<value> literals_;
		code push_literal(int line, const value& literal)
		{
			code instruction(line, pc_push_value);
			instruction.literal = static_cast<unsigned>(literals_.size());
			literals_.push_back(literal);
			return instruction;
		}

		enum block_kind
		{
			bk_normal, bk_loop, bk_sub, bk_function, bk_microthread
		};

		friend struct block;

		typedef lightweight_vector < code > codes_t;

		struct block
		{
			int level;
			int arguments;
			std::string name;
			callback func;
			codes_t codes;
			block_kind kind;

			block(int the_level, block_kind the_kind) : level(the_level), arguments(0), name(), func(NULL), codes(), kind(the_kind)
			{
			}
		};

		// Populated only for an explicitly negotiated process. Key by stable block
		// and instruction index, never by a pointer into a growable code buffer.
		struct Diagnostics {
			ScriptFailure compile;
			std::map<const block*, std::map<unsigned, ScriptSite>> sites;
		};
		std::unique_ptr<Diagnostics> diagnostics_;

		std::list < block > blocks;	//中身のポインタを使うのでアドレスが変わらないようにlist
		block * main_block;
		std::map < std::string, block * > events;

		block * new_block(int level, block_kind kind)
		{
			block x(level, kind);
			return & * blocks.insert(blocks.end(), x);
		}

		friend class parser;
		friend class script_machine;
	};

	class script_machine
	{
	public:
		script_machine(script_engine * the_engine);
		virtual ~script_machine();
		const CompileProfile& GetCompileProfile() const { return engine->GetCompileProfile(); }

		void * data;	//クライアント用空間

		void run();
		void call(const std::string& event_name);
		void resume();

		void stop()
		{
			finished = true;
			stopped = true;
		}

		bool get_stopped()
		{
			return stopped;
		}

		bool get_resuming()
		{
			return resuming;
		}

		bool get_error()
		{
			return error;
		}

		std::wstring & get_error_message()
		{
			return error_message;
		}

		int get_error_line()
		{
			return error_line;
		}

		const std::string& get_error_api() const { return error_api; }
		const std::string& get_error_types() const { return error_types; }
		const ScriptFailure* capture_failure();
		void type_mismatch(type_data* expected, type_data* actual, unsigned element = 0);
		void argument_type_mismatch(unsigned index, type_data* expected, type_data* actual)
		{
			type_mismatch(expected, actual);
			if(failure_) failure_->argument = index;
		}

		void raise_error(std::wstring const & message)
		{
			capture_failure();
			error = true;
			error_message = message;
			finished = true;
		}
		void terminate(std::wstring const & message)
		{
			bTerminate = true;
			error = true;
			error_message = message;
			finished = true;
		}

		script_engine * get_engine()
		{
			return engine;
		}

		bool has_event(const std::string& event_name);
		bool in_initialize() const;

		// Only the synchronous root is restricted. Spawned tasks may suspend.
		class SynchronousEvent
		{
			script_machine& vm_;
			SynchronousEvent* previous_;
		public:
			// The launch owns this flag through the end of the step, beyond
			// the return from @Event. A closed group only borrows it weakly.
			const std::shared_ptr<const bool> active;
			std::wstring effectGroup;
			int effectFrames = 0;
			SynchronousEvent(script_machine& vm, const std::shared_ptr<const bool>& flag)
				: vm_(vm), previous_(vm.syncEvent_), active(flag) { vm.syncEvent_ = this; }
			SynchronousEvent(const SynchronousEvent&) = delete;
			~SynchronousEvent() { vm_.syncEvent_ = previous_; }
		};

		bool set_spawn_group(const std::wstring& name);
		bool stop_group(const std::wstring& name);
		int group_count(const std::wstring& name) const;
		bool enable_group(const std::wstring& name);

		// Register on the synchronous root, then snapshot at handler return.
		bool request_effect(const bool* launch, const std::wstring& name, int frames);
		bool capture_effect(const std::wstring& name);
		bool has_effect() const;
		void stop_effect();

		int get_current_line();

	private:
		script_machine();
		script_machine(script_machine const & source);
		script_machine & operator = (script_machine const & source);

		script_engine * engine;
		std::vector<value> literals_;
		script_engine::block* eventBlock_;
		script_engine::block* mainLoopBlock_;
		SynchronousEvent* syncEvent_ = nullptr;
		struct task_groups;
		std::unique_ptr<task_groups> groups_;
		void run_event(script_engine::block* event);
		script_engine::block* lookup(const std::string& name) const;
		script_engine::block* findEvent(const std::string& name) const;

		bool error;
		std::wstring error_message;
		int error_line;
		std::string error_api;
		std::string error_types;
		std::unique_ptr<ScriptFailure> failure_;
		void describe_types(type_data* expected, type_data* actual);

		bool bTerminate;

		typedef lightweight_vector < value > variables_t;
		typedef lightweight_vector < value > stack_t;

		struct environment
		{
			environment * pred, * succ;	//双方向リンクリスト
			environment * parent;
			int ref_count;
			script_engine::block * sub;
			unsigned ip;
			variables_t variables;
			stack_t stack;
			bool has_result;

			// A statement can suspend in its index, RHS or operator. Each call
			// has its own frame. No address into a value or buffer survives it.
			std::vector<unsigned long long> bindingVersions;
			struct {
				unsigned long long binding;
				unsigned length;
				int position;
				type_data* element; // Stable for the lifetime of the engine.
			} indexed;
		};
		void indexed_assignment(environment* frame, const script_engine::code& op);

		environment * first_using_environment;
		environment * last_using_environment;
		environment * first_garbage_environment;
		environment * last_garbage_environment;
		environment * new_environment(environment * parent, script_engine::block * b);
		void dispose_environment(environment * object);
		void release_frame(environment* frame);
		void finish_stops();
		void yield_grouped(environment* frame);

		typedef lightweight_vector < environment * > threads_t;

		threads_t threads;
		unsigned current_thread_index;
		bool finished;
		bool stopped;
		bool resuming;

		void yield(environment* frame)
		{
			if(groups_)return yield_grouped(frame);
			if(syncEvent_)
			{
				// Only fresh tasks run inside a synchronous event. A nested
				// callback may have inserted a suspended sibling between this
				// task and its caller. Resume the caller, not that sibling.
				while(frame && frame->sub->kind != script_engine::bk_microthread)
					frame = frame->parent;
				while(frame && current_thread_index > 0)
					if(threads[--current_thread_index] == frame->parent)return;
				raise_error(L"Missing synchronous task caller.");
				return;
			}
			if(current_thread_index > 0)
				--current_thread_index;
			else
				current_thread_index = threads.size() - 1;
		}

		void advance(environment* eventRoot = nullptr);

	public:
		int get_thread_count(){return threads.size();}
	};

	template < int num >
	class constant
	{
	public:
		static value func(script_machine * machine, int argc, value const * argv)
		{
			return value(machine->get_engine()->get_real_type(), (long double) num);
		}
	};

}

#endif

#ifndef __GSTD_SCRIPTCLIENT__
#define __GSTD_SCRIPTCLIENT__

#include"GstdConstant.hpp"
#include"GstdUtility.hpp"
#include"Script.hpp"
#include "ScriptEncoding.hpp"
#include"MersenneTwister.hpp"
#include"Thread.hpp"
#include"File.hpp"
#include"Logger.hpp"

namespace gstd
{
	class ScriptFileLineMap;
	class ScriptCommonDataManager;
	/**********************************************************
	//ScriptException
	**********************************************************/
	class ScriptException : public gstd::wexception
	{
		public:
			ScriptException() : gstd::wexception(L""){};
			ScriptException(std::wstring str) : gstd::wexception(str.c_str()){}
	};

	/**********************************************************
	//ScriptEngineData
	**********************************************************/
	class ScriptEngineData
	{
		protected:
			std::wstring path_;
			int encoding_;
			std::vector<char> source_;
			gstd::ref_count_ptr<script_engine> engine_;
			gstd::ref_count_ptr<ScriptFileLineMap> mapLine_;
		public:
			ScriptEngineData();
			virtual ~ScriptEngineData();

			void SetPath(std::wstring path){path_ = path;}
			std::wstring GetPath(){return path_;}
			void SetSource(const std::vector<char>& source);
			std::vector<char>& GetSource(){return source_;}
			int GetEncoding(){return encoding_;}
			void SetEngine(gstd::ref_count_ptr<script_engine> engine){engine_ = engine;}
			gstd::ref_count_ptr<script_engine> GetEngine(){return engine_;}
			gstd::ref_count_ptr<ScriptFileLineMap> GetScriptFileLineMap(){return mapLine_;}
			void SetScriptFileLineMap(gstd::ref_count_ptr<ScriptFileLineMap> mapLine){mapLine_ = mapLine;}
	};

	/**********************************************************
	//ScriptEngineCache
	**********************************************************/
	struct ScriptCompilation;
	struct ScriptDiagnostic {
		std::wstring path;
		ScriptVersion::Diagnostic detail;
	};

	class ScriptEngineCache
	{
		friend class ScriptClientBase;
		using Entry = std::shared_ptr<const ScriptCompilation>;
		std::multimap<std::wstring, Entry> cache_;
		CriticalSection lock_;
		unsigned long long epoch_ = 0;

		Entry Find(const ScriptCompilation& request, unsigned long long& epoch);
		void Publish(Entry result, const Entry& previous, unsigned long long epoch);
	public:
		void Clear();
	};

	/**********************************************************
	//ScriptBase
	**********************************************************/
	class ScriptClientBase
	{
		private:
			static script_type_manager typeManagerDefault_;
			std::vector<BindingRange> tableEnds_;
			std::unique_ptr<ScriptCompilation> request_;
			std::vector<ScriptDiagnostic> diagnostics_;
			CompileProfilePtr profile_;
			ScriptEncoding::Overrides encodings_;
			void _ReportVersion(const std::wstring& path, const ScriptVersion::Result& version);
			void _Warn(const ScriptDiagnostic& warning);
		public:
			enum
			{
				ID_SCRIPT_FREE = -1,
			};
			static script_type_manager* GetDefaultScriptTypeManager(){return &typeManagerDefault_;}

		protected:
			bool bError_;
			gstd::ref_count_ptr<ScriptEngineCache> cache_;
			gstd::ref_count_ptr<ScriptEngineData> engine_;
			script_machine* machine_;

			std::vector<function> func_;
			ref_count_ptr<MersenneTwister> mt_;
			gstd::ref_count_ptr<ScriptCommonDataManager> commonDataManager_;
			int mainThreadID_;
			_int64 idScript_;

			gstd::CriticalSection criticalSection_;

			std::vector<gstd::value> listValueArg_;
			gstd::value valueRes_;

			static value ReadArgument(const std::vector<value>& args, long double position, const wchar_t* error);
			void _AddFunction(char const * name, callback f, unsigned arguments);
			void _AddFunction(const function* f, int count, BuiltinTable table = BuiltinTable::Other);
			void _RaiseErrorFromEngine();
			void _RaiseErrorFromMachine();
			void _RaiseError(int line, std::wstring message, const char* kind = "script.call", const char* types = "");
			std::wstring _GetErrorLineSource(int line);
			virtual std::vector<char> _Include(std::vector<char>& source);
			virtual bool _CreateEngine();
			void _BeginSource(const std::wstring& path);
			void _SetSource(const ScriptEncoding::Source& source, CompileProfilePtr issuer = nullptr);
			void _CompileEngine();
			std::wstring _ExtendPath(std::wstring path);

		public:
			// Select once at process startup, before creating script workers or caches.
			static void EnableEditorIncludes();
			ScriptClientBase();
			virtual ~ScriptClientBase();
			void SetScriptEngineCache(gstd::ref_count_ptr<ScriptEngineCache> cache){cache_ = cache;}
			gstd::ref_count_ptr<ScriptEngineData> GetEngine(){return engine_;}
			// Keys are resolved physical script paths, including individual includes.
			// The next SetSource snapshots these choices before any worker can compile.
			void SetSourceEncodings(const ScriptEncoding::Overrides& choices) { encodings_ = choices; }
			virtual bool SetSourceFromFile(std::wstring path);
			virtual void SetSource(std::vector<char>& source);
			virtual void SetSource(std::string source);
			void SetGeneratedSource(const std::string& source, CompileProfilePtr issuer);
			CompileProfilePtr GetCompileProfile() const {return profile_;}
			const std::vector<ScriptDiagnostic>& GetVersionDiagnostics() const {return diagnostics_;}

			std::wstring GetPath(){return engine_->GetPath();}
			void SetPath(std::wstring path){engine_->SetPath(path);}

			virtual void Compile();
			virtual bool Run();
			virtual bool Run(std::string target);
			bool IsEventExists(std::string name);
			void RaiseError(std::wstring error){_RaiseError(machine_->get_error_line(), error);}
			void Terminate(std::wstring error){machine_->terminate(error);}
			_int64 GetScriptID(){return idScript_;}
			int GetThreadCount();

			void AddArgumentValue(value v){listValueArg_.push_back(v);}
			void SetArgumentValue(value v, int index = 0);
			value GetResultValue(){return valueRes_;}

			value CreateRealValue(long double r);
			value CreateBooleanValue(bool b);
			value CreateStringValue(std::string s);
			value CreateStringValue(std::wstring s);
			value CreateRealArrayValue(const std::vector<long double>& list);
			value CreateStringArrayValue(std::vector<std::string>& list);
			value CreateStringArrayValue(std::vector<std::wstring>& list);
			value CreateValueArrayValue(std::vector<value>& list);
			bool IsRealValue(value& v);
			bool IsBooleanValue(value& v);
			bool IsStringValue(value& v);
			bool IsRealArrayValue(value& v);

			void CheckRunInMainThread();
			ScriptCommonDataManager* GetCommonDataManager(){return commonDataManager_.GetPointer();}

			//共通関数：スクリプト引数結果
			static value Func_GetScriptArgument(script_machine* machine, int argc, value const * argv);
			static value Func_GetScriptArgumentCount(script_machine* machine, int argc, value const * argv);
			static value Func_SetSpawnGroup(script_machine*, int, value const*);
			static value Func_StopGroup(script_machine*, int, value const*);
			static value Func_GetGroupCount(script_machine*, int, value const*);
			static value Func_EnableGroup(script_machine*, int, value const*);
			static value Func_SetScriptResult(script_machine* machine, int argc, value const * argv);

			//共通関数：数学系
			static value Func_Min(script_machine* machine, int argc, value const * argv);
			static value Func_Max(script_machine* machine, int argc, value const * argv);
			static value Func_Log(script_machine* machine, int argc, value const * argv);
			static value Func_Log10(script_machine* machine, int argc, value const * argv);
			static value Func_Cos(script_machine* machine, int argc, value const * argv);
			static value Func_Sin(script_machine* machine, int argc, value const * argv);
			static value Func_Tan(script_machine* machine, int argc, value const * argv);
			static value Func_Acos(script_machine* machine, int argc, value const * argv);
			static value Func_Asin(script_machine* machine, int argc, value const * argv);
			static value Func_Atan(script_machine* machine, int argc, value const * argv);
			static value Func_Atan2(script_machine* machine, int argc, value const * argv);
			static value Func_Rand(script_machine* machine, int argc, value const * argv);
			template<bool Integer>
			static value Func_Random(script_machine* machine, int argc, value const* argv);

			//共通関数：文字列操作
			static value Func_ToString(script_machine* machine, int argc, value const * argv);
			static value Func_IntToString(script_machine* machine, int argc, value const * argv);
			static value Func_ItoA(script_machine* machine, int argc, value const * argv);
			static value Func_RtoA(script_machine* machine, int argc, value const * argv);
			static value Func_RtoS(script_machine* machine, int argc, value const * argv);
			static value Func_VtoS(script_machine* machine, int argc, value const * argv);
			static value Func_AtoI(script_machine* machine, int argc, value const * argv);
			static value Func_AtoR(script_machine* machine, int argc, value const * argv);
			static value Func_TrimString(script_machine* machine, int argc, value const * argv);
			static value Func_SplitString(script_machine* machine, int argc, value const * argv);

			//共通関数：パス関連
			static value Func_GetModuleDirectory(script_machine* machine, int argc, value const * argv);
			static value Func_GetMainScriptDirectory(script_machine* machine, int argc, value const * argv);
			static value Func_GetCurrentScriptDirectory(script_machine* machine, int argc, value const * argv);
			static value Func_GetFileDirectory(script_machine* machine, int argc, value const * argv);
			static value Func_GetFilePathList(script_machine* machine, int argc, value const * argv);
			static value Func_GetDirectoryList(script_machine* machine, int argc, value const * argv);

			//共通関数：時刻関連
			static value Func_GetCurrentDateTimeS(script_machine* machine, int argc, value const * argv);

			//共通関数：デバッグ関連
			static value Func_WriteLog(script_machine* machine, int argc, value const * argv);
			static value Func_RaiseError(script_machine* machine, int argc, value const * argv);

			//共通関数：共通データ
			static value Func_SetDefaultCommonDataArea(script_machine* machine, int argc, value const * argv);
			static value Func_SetCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_GetCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_ClearCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_DeleteCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_SetAreaCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_GetAreaCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_ClearAreaCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_DeleteAreaCommonData(script_machine* machine, int argc, value const * argv);
			static value Func_CreateCommonDataArea(script_machine* machine, int argc, value const * argv);
			static value Func_CopyCommonDataArea(script_machine* machine, int argc, value const * argv);
			static value Func_IsCommonDataAreaExists(script_machine* machine, int argc, value const * argv);
			static value Func_GetCommonDataAreaKeyList(script_machine* machine, int argc, value const * argv);
			static value Func_GetCommonDataValueKeyList(script_machine* machine, int argc, value const * argv);

	};

	/**********************************************************
	//ScriptFileLineMap
	**********************************************************/
	class ScriptFileLineMap
	{
		public:
			struct Entry
			{
				int lineStart_;
				int lineEnd_;
				int lineStartOriginal_;
				int lineEndOriginal_;
				std::wstring path_;
				std::shared_ptr<const ScriptEncoding::Positions> positions_;
				int prefix_ = 0;
				ScriptEncoding::Position OriginalPosition(int line, int scalar) const;
			};
		protected:
			std::list<Entry> listEntry_;
		public:
			ScriptFileLineMap();
			virtual ~ScriptFileLineMap();
			void AddEntry(std::wstring path, int lineAdd, int lineCount,
				std::shared_ptr<const ScriptEncoding::Positions> positions = nullptr, int prefix = 0);
			Entry GetEntry(int line);
			std::wstring GetPath(int line);
			std::list<Entry> GetEntryList(){return listEntry_;}
	};

	/**********************************************************
	//ScriptCommonDataManager
	**********************************************************/
	class ScriptCommonData;
	class ScriptCommonDataManager
	{
		protected:
			gstd::CriticalSection lock_;
			std::string nameAreaDefailt_;
			std::map<std::string, gstd::ref_count_ptr<ScriptCommonData> > mapData_;
		public:
			ScriptCommonDataManager();
			virtual ~ScriptCommonDataManager();
			void Clear();

			std::string GetDefaultAreaName(){return nameAreaDefailt_;}
			void SetDefaultAreaName(std::string name){nameAreaDefailt_ = name;}
			bool IsExists(std::string name);
			void CreateArea(std::string name);
			void CopyArea(std::string nameDest, std::string nameSrc);
			gstd::ref_count_ptr<ScriptCommonData> GetData(const std::string& name);
			void SetData(std::string name, gstd::ref_count_ptr<ScriptCommonData> commonData);
			std::vector<std::string> GetKeyList();

			gstd::CriticalSection& GetLock(){return lock_;}
	};

	/**********************************************************
	//ScriptCommonData
	**********************************************************/
	class ScriptCommonData
	{
		protected:
			std::map<std::string, gstd::value> mapValue_;

			gstd::value _ReadRecord(gstd::ByteBuffer &buffer, int depth, int& budget);
			void _WriteRecord(gstd::ByteBuffer &buffer, gstd::value& comValue);
		public:
			ScriptCommonData();
			virtual ~ScriptCommonData();
			void Clear();
			bool IsExists(std::string name);
			gstd::value GetValue(const std::string& name, const gstd::value& fallback = gstd::value());
			void SetValue(std::string name, gstd::value v);
			void DeleteValue(std::string name);
			void Copy(gstd::ref_count_ptr<ScriptCommonData> dataSrc);
			std::vector<std::string> GetKeyList();

			void ReadRecord(gstd::RecordBuffer& record);
			void WriteRecord(gstd::RecordBuffer& record);
	};
	
	/**********************************************************
	//ScriptCommonDataInfoPanel
	**********************************************************/
	class ScriptCommonDataInfoPanel : public WindowLogger::Panel
	{
		protected:
			enum
			{
				COL_AREA = 0,
				COL_KEY = 0,
				COL_VALUE,
			};

			gstd::ref_count_ptr<ScriptCommonDataManager> commonDataManager_;
			gstd::CriticalSection lock_;

			WSplitter wndSplitter_;
			WListView wndListViewArea_;
			WListView wndListViewValue_;
			int timeLastUpdate_;
			int timeUpdateInterval_;

			virtual bool _AddedLogger(HWND hTab);
			void _UpdateListViewKey(WListView* listView, std::vector<std::string> listKey);
			void _UpdateAreaView();
			void _UpdateValueView();
		public:
			ScriptCommonDataInfoPanel();
			void SetUpdateInterval(int time){timeUpdateInterval_=time;}
			virtual void LocateParts();
			virtual void Update(gstd::ref_count_ptr<ScriptCommonDataManager> commonDataManager);
	};

}


#endif

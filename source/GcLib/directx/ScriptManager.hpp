#ifndef __DIRECTX_SCRIPTMANAGER__
#define __DIRECTX_SCRIPTMANAGER__

#include"DxScript.hpp"
#include <atomic>
#include <memory>

namespace directx
{
	class ManagedScript;
	/**********************************************************
	//ScriptManager
	**********************************************************/
	class ScriptManager : public gstd::FileManager::LoadThreadListener
	{
		public:
			enum
			{
				MAX_CLOSED_SCRIPT_RESULT = 100,
				ID_INVALID = -1,
			};

		protected:
			gstd::CriticalSection lock_;
			// IDs are shared across managers, each of which has its own lock.
			static std::atomic<_int64> idScript_;
			bool bHasCloseScriptWork_;

			std::wstring error_;
			std::map<_int64, gstd::ref_count_ptr<ManagedScript> > mapScriptLoad_;
			std::list<gstd::ref_count_ptr<ManagedScript> > listScriptRun_;
			std::map<_int64, gstd::value> mapClosedScriptResult_;
			std::list<gstd::ref_count_weak_ptr<ScriptManager> > listRelativeManager_;

			int mainThreadID_;

			void _CloseRunningScript(ManagedScript& script);
			_int64 _LoadScript(std::wstring path, gstd::ref_count_ptr<ManagedScript> script);

		public:
			ScriptManager();
			virtual ~ScriptManager();
			virtual void Work();
			virtual void Work(int targetType);
			virtual void Render();

			virtual void SetError(std::wstring error){error_ = error;}
			virtual bool IsError(){return error_ != L"";}

			int GetMainThreadID(){return mainThreadID_;}
			_int64 IssueScriptID(){return ++idScript_;}

			gstd::ref_count_ptr<ManagedScript> GetScript(_int64 id);
			void StartScript(_int64 id);
			void CloseScript(_int64 id);
			void CloseScriptOnType(int type);
			bool IsCloseScript(_int64 id);
			int IsHasCloseScliptWork(){return bHasCloseScriptWork_;}
			int GetAllScriptThreadCount();
			void TerminateScriptAll(std::wstring message);

			_int64 LoadScript(std::wstring path, gstd::ref_count_ptr<ManagedScript> script);
			_int64 LoadScript(std::wstring path, int type);
			_int64 LoadScriptInThread(std::wstring path, gstd::ref_count_ptr<ManagedScript> script);
			_int64 LoadScriptInThread(std::wstring path, int type);
			virtual void CallFromLoadThread(gstd::ref_count_ptr<gstd::FileManager::LoadThreadEvent> event);

			virtual gstd::ref_count_ptr<ManagedScript> Create(int type) = 0;
			virtual void RequestEventAll(int type, const std::vector<gstd::value>& listValue = std::vector<gstd::value>());
			gstd::value GetScriptResult(_int64 idScript);
			void AddRelativeScriptManager(gstd::ref_count_weak_ptr<ScriptManager> manager){listRelativeManager_.push_back(manager);}
			static void AddRelativeScriptManagerMutual(gstd::ref_count_weak_ptr<ScriptManager> manager1, gstd::ref_count_weak_ptr<ScriptManager> manager2); 
	};


	/**********************************************************
	//ManagedScript
	**********************************************************/
	class ManagedScriptParameter
	{
		public:
			ManagedScriptParameter(){}
			virtual ~ManagedScriptParameter(){}
	};
	class ManagedScript : public DxScript , public gstd::FileManager::LoadObject
	{
		friend ScriptManager;
		public:
			enum
			{
				TYPE_ALL = -1,
			};

		protected:
			// After the last executable cleanup or at manager teardown.
			// Idempotent, with no calls back into the script.
			virtual void ReleaseExecutionState() noexcept {}
			static gstd::value _LoadChildScript(gstd::script_machine* machine, const gstd::value& arg, bool threaded);
			ScriptManager* scriptManager_;

			int typeScript_;
			gstd::ref_count_ptr<ManagedScriptParameter> scriptParam_;
			std::atomic<bool> bLoad_;
			// Allocated before publishing a pending script to the loader and StartScript.
			std::unique_ptr<gstd::ThreadSignal> loadReady_;
			void FinishLoad(Result result){
				loadResult_ = result;
				bLoad_ = true;
				if(loadReady_)loadReady_->SetSignal();
			}
			std::atomic<Result> loadResult_{PENDING};
			bool bEndScript_;
			bool bAutoDeleteObject_;

			_int64 typeEvent_;
			std::vector<gstd::value> listValueEvent_;
			const std::vector<gstd::value>* activeEventArgs_ = nullptr;

			explicit ManagedScript(const ObjectManagerRef& manager);

		public:
			ManagedScript();
			virtual void SetScriptManager(ScriptManager* manager);
			virtual void SetScriptParameter(gstd::ref_count_ptr<ManagedScriptParameter> param){scriptParam_ = param;}
			gstd::ref_count_ptr<ManagedScriptParameter> GetScriptParameter(){return scriptParam_;}

			int GetScriptType(){return typeScript_;}
			bool IsLoad(){return bLoad_.load();}
			// Completion includes cancellation and failure. Check LoadAborted separately.
			bool WaitForLoad(int timeoutMs);
			void CancelLoad(Result result) override {FinishLoad(result);}
			bool LoadAborted(){return loadResult_ == CANCELLED || loadResult_ == LOAD_FAILED;}
			bool IsEndScript(){return bEndScript_;}
			virtual void SetEndScript(){bEndScript_ = true;}
			bool IsAutoDeleteObject(){return bAutoDeleteObject_;}
			void SetAutoDeleteObject(bool bEneble){bAutoDeleteObject_ = bEneble;}

			gstd::value RequestEvent(_int64 type, const std::vector<gstd::value>& listValue = std::vector<gstd::value>());


			//制御共通関数：共通データ
			static gstd::value Func_SaveCommonDataAreaA1(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_LoadCommonDataAreaA1(gstd::script_machine* machine, int argc, gstd::value const * argv);

			//制御共通関数：スクリプト操作
			static gstd::value Func_LoadScript(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_LoadScriptInThread(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_StartScript(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_CloseScript(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_IsCloseScript(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_GetOwnScriptID(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_GetEventType(gstd::script_machine* machine, int argc, gstd::value const * argv);	
			static gstd::value Func_GetEventArgument(gstd::script_machine* machine, int argc, gstd::value const * argv);			
			static gstd::value Func_SetScriptArgument(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_GetScriptResult(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_SetAutoDeleteObject(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_NotifyEvent(gstd::script_machine* machine, int argc, gstd::value const * argv);
			static gstd::value Func_NotifyEventAll(gstd::script_machine* machine, int argc, gstd::value const * argv);
	};


}

#endif

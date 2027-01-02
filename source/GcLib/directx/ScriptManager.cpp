#include "../gstd/PlayProfile.hpp"
#include "../gstd/FpsController.hpp"
#include"ScriptManager.hpp"
#include "../gstd/IntegerConversion.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//ScriptManager
**********************************************************/
std::atomic<_int64> ScriptManager::idScript_{0};
ScriptManager::ScriptManager()
{
	bHasCloseScriptWork_ = false;
	mainThreadID_ = GetCurrentThreadId();

	FileManager::GetBase()->AddLoadThreadListener(this);
}
ScriptManager::~ScriptManager()
{
	FileManager::GetBase()->RemoveLoadThreadListener(this);
	// Removal drains this listener without waiting for unrelated scripts.
	// A stage switch can discard the manager without another Work pass.
	for(auto& script : listScriptRun_)
		if(script != NULL)script->ReleaseExecutionState();
}

void ScriptManager::Work()
{
	Work(ManagedScript::TYPE_ALL);
}
void ScriptManager::Work(int targetType)
{
	bHasCloseScriptWork_ = false;
	std::list<ref_count_ptr<ManagedScript> >::iterator itr = listScriptRun_.begin();
	for(; itr != listScriptRun_.end(); )
	{
		ref_count_ptr<ManagedScript> script = (*itr);
		int type = script->GetScriptType();
		if(targetType != ManagedScript::TYPE_ALL && targetType != type)
		{
			itr++;
			continue;
		}

		if(script->IsEndScript())
		{
			// The local reference outlives the guard, even after erase.
			// A failed finalizer must release its state and propagate the error.
			struct EndScope {
				ManagedScript& script;
				~EndScope(){script.ReleaseExecutionState();}
			} end{*script};
			if(script->IsEventExists("Finalize"))
				script->Run("Finalize");
			itr = listScriptRun_.erase(itr);
			bHasCloseScriptWork_ |= true;
		}
		else
		{
			if(script->IsEventExists("MainLoop"))
				script->Run("MainLoop");
			itr++;
			
			bHasCloseScriptWork_ |= script->IsEndScript();
		}

	}

}
void ScriptManager::Render()
{
	//ここではオブジェクトの描画を行わない。
}
ref_count_ptr<ManagedScript> ScriptManager::GetScript(_int64 id)
{
	Lock lock(lock_);
	const auto pending = mapScriptLoad_.find(id);
	if(pending != mapScriptLoad_.end())return pending->second;

	for(auto& script : listScriptRun_)
		if(script->GetScriptID() == id)return script;
	return NULL;
}
void ScriptManager::StartScript(_int64 id)
{
	FpsController::TraceScope timing(FpsController::TraceScope::ScriptStart);
	ref_count_ptr<ManagedScript> script = NULL;
	{
		Lock lock(lock_);
		auto it = mapScriptLoad_.find(id);
		if(it == mapScriptLoad_.end())return;
		script = it->second;
	}

	if(!script->IsLoad())
	{
		FpsController::TraceScope wait(FpsController::TraceScope::ScriptWait);
		while(!script->WaitForLoad(1000))
			Logger::WriteTop(StringUtility::Format(L"読み込み完了待機(ScriptManager)：%s", script->GetPath().c_str()));
	}

	{
		Lock lock(lock_);
		if(!mapScriptLoad_.erase(id) || script->LoadAborted())return;
		listScriptRun_.push_back(script);
	}

	if(script != NULL && !IsError())
	{
		if(script->IsEventExists("Initialize"))
			script->Run("Initialize");
	}
}
void ScriptManager::_CloseRunningScript(ManagedScript& script)
{
	script.SetEndScript();
	const _int64 id = script.GetScriptID();
	// Preserve the result before Work runs Finalize and removes the script.
	mapClosedScriptResult_[id] = script.GetResultValue();
	if(mapClosedScriptResult_.size() > MAX_CLOSED_SCRIPT_RESULT)
		mapClosedScriptResult_.erase(mapClosedScriptResult_.begin());

	if(script.IsAutoDeleteObject())
		script.GetObjectManager()->DeleteObjectByScriptID(id);
}
void ScriptManager::CloseScript(_int64 id)
{
	for(auto script : listScriptRun_)
	{
		if(script->GetScriptID() != id)continue;
		_CloseRunningScript(*script);
		break;
	}
}
void ScriptManager::CloseScriptOnType(int type)
{
	for(auto script : listScriptRun_)
		if(script->GetScriptType() == type)_CloseRunningScript(*script);
}
bool ScriptManager::IsCloseScript(_int64 id)
{
	ref_count_ptr<ManagedScript> script = GetScript(id);
	bool res = script == NULL || script->IsEndScript();
	return res;
}
int ScriptManager::GetAllScriptThreadCount()
{
	int res = 0;
	{
		Lock lock(lock_);
		std::list<ref_count_ptr<ManagedScript> >::iterator itr = listScriptRun_.begin();
		for(; itr != listScriptRun_.end(); itr++)
		{
			res += (*itr)->GetThreadCount();
		}
	}
	return res;
}
void ScriptManager::TerminateScriptAll(std::wstring message)
{
	{
		Lock lock(lock_);
		std::list<ref_count_ptr<ManagedScript> >::iterator itr = listScriptRun_.begin();
		for(; itr != listScriptRun_.end(); itr++)
		{
			(*itr)->Terminate(message);
		}
	}
}
_int64 ScriptManager::_LoadScript(std::wstring path, ref_count_ptr<ManagedScript> script)
{
	_int64 res = 0;

	res = script->GetScriptID();

	script->SetSourceFromFile(path);
	script->Compile();
	if(script->IsEventExists("Loading"))
		script->Run("Loading");
	
	{
		Lock lock(lock_);
		mapScriptLoad_[res] = script;
		script->FinishLoad(ManagedScript::SUCCEEDED);
	}

	return res;
}
_int64 ScriptManager::LoadScript(std::wstring path, ref_count_ptr<ManagedScript> script)
{
	FpsController::TraceScope timing(FpsController::TraceScope::ScriptLoad);
	Lock lock(lock_);
	return _LoadScript(path, script);
}
_int64 ScriptManager::LoadScript(std::wstring path, int type)
{
	FpsController::TraceScope timing(FpsController::TraceScope::ScriptLoad);
	ref_count_ptr<ManagedScript> script = Create(type);
	_int64 res = LoadScript(path, script);
	return res;
}
_int64 ScriptManager::LoadScriptInThread(std::wstring path, ref_count_ptr<ManagedScript> script)
{
	FpsController::TraceScope timing(FpsController::TraceScope::ScriptLoad);
	const _int64 id = script->GetScriptID();
	// Prepare both resources before publishing the ID to StartScript.
	std::unique_ptr<ThreadSignal> ready(new ThreadSignal(true));
	ref_count_ptr<FileManager::LoadThreadEvent> event = new FileManager::LoadThreadEvent(this, path, script);

	Lock lock(lock_);
	auto entry = mapScriptLoad_.emplace(id, script);
	ref_count_ptr<ManagedScript> previous;
	if(!entry.second)
	{
		previous = entry.first->second;
		entry.first->second = script;
	}
	script->loadReady_.swap(ready);
	try
	{
		FileManager::GetBase()->AddLoadThreadEvent(event);
	}
	catch(...)
	{
		// Queue insertion failed. No worker will signal this request.
		script->loadReady_.swap(ready);
		if(entry.second)mapScriptLoad_.erase(entry.first);
		else entry.first->second = previous;
		throw;
	}
	return id;
}
_int64 ScriptManager::LoadScriptInThread(std::wstring path, int type)
{
	FpsController::TraceScope timing(FpsController::TraceScope::ScriptLoad);
	ref_count_ptr<ManagedScript> script = Create(type);
	_int64 res = LoadScriptInThread(path, script);
	return res;
}
void ScriptManager::CallFromLoadThread(gstd::ref_count_ptr<gstd::FileManager::LoadThreadEvent> event)
{
	std::wstring path = event->GetPath();

	ref_count_ptr<ManagedScript> script = ref_count_ptr<ManagedScript>::DownCast(event->GetSource());
	if(script == NULL || script->IsLoad())return;

	try 
	{
		_LoadScript(path, script);
	}
	catch(gstd::wexception& e)
	{
		Logger::WriteTop(e.what());
		SetError(e.what());
		script->CancelLoad(ManagedScript::LOAD_FAILED);
	}
}
void ScriptManager::RequestEventAll(int type, const std::vector<gstd::value>& listValue)
{
	{
		std::list<ref_count_ptr<ManagedScript> >::iterator itrScript = listScriptRun_.begin();
		for(; itrScript != listScriptRun_.end(); itrScript++)
		{
			ref_count_ptr<ManagedScript> script = (*itrScript);
			if(script->IsEndScript())continue;
			
			script->RequestEvent(type, listValue);
		}
	}

	if(listRelativeManager_.size() > 0)
	{
		std::list<gstd::ref_count_weak_ptr<ScriptManager> >::iterator itrManager = listRelativeManager_.begin();
		for(; itrManager != listRelativeManager_.end() ; )
		{
			gstd::ref_count_weak_ptr<ScriptManager> manager = (*itrManager);
			if(manager != NULL)
			{
				std::list<ref_count_ptr<ManagedScript> >::iterator itrScript = manager->listScriptRun_.begin();
				for(; itrScript != manager->listScriptRun_.end(); itrScript++)
				{
					ref_count_ptr<ManagedScript> script = (*itrScript);
					if(script->IsEndScript())continue;
					
					script->RequestEvent(type, listValue);
				}
				itrManager++;
			}
			else
			{
				itrManager = listRelativeManager_.erase(itrManager);
			}
		}
	}
}
gstd::value ScriptManager::GetScriptResult(_int64 idScript)
{
	auto script = GetScript(idScript);
	if(script != NULL)return script->GetResultValue();

	const auto saved = mapClosedScriptResult_.find(idScript);
	if(saved != mapClosedScriptResult_.end())return saved->second;
	return gstd::value();
}
void ScriptManager::AddRelativeScriptManagerMutual(gstd::ref_count_weak_ptr<ScriptManager> manager1, gstd::ref_count_weak_ptr<ScriptManager> manager2)
{
	manager1->AddRelativeScriptManager(manager2);
	manager2->AddRelativeScriptManager(manager1);
}

/**********************************************************
//ManagedScript
**********************************************************/
const function commonFunction[] =  
{
	//関数：

	//制御共通関数：スクリプト操作
	{"LoadScript", ManagedScript::Func_LoadScript, 1},
	{"LoadScriptInThread", ManagedScript::Func_LoadScriptInThread, 1},
	{"StartScript", ManagedScript::Func_StartScript, 1},
	{"CloseScript", ManagedScript::Func_CloseScript, 1},
	{"IsCloseScript", ManagedScript::Func_IsCloseScript, 1},
	{"GetOwnScriptID", ManagedScript::Func_GetOwnScriptID, 0},
	{"GetEventType", ManagedScript::Func_GetEventType, 0},
	{"GetEventArgument", ManagedScript::Func_GetEventArgument, 1},
	{"SetScriptArgument", ManagedScript::Func_SetScriptArgument, 3},
	{"GetScriptResult", ManagedScript::Func_GetScriptResult, 1},
	{"SetAutoDeleteObject", ManagedScript::Func_SetAutoDeleteObject, 1},
	{"NotifyEvent", ManagedScript::Func_NotifyEvent, 3},
	{"NotifyEventAll", ManagedScript::Func_NotifyEventAll, 2},

};
ManagedScript::ManagedScript() : ManagedScript(ObjectManagerRef())
{
}
ManagedScript::ManagedScript(const ObjectManagerRef& manager) : DxScript(manager)
{
	typeEvent_ = -1;
	typeScript_ = TYPE_ALL;
	scriptManager_ = NULL;
	_AddFunction(commonFunction, sizeof(commonFunction) / sizeof(function));

	bLoad_ = false;
	bEndScript_ = false;
	bAutoDeleteObject_ = false;
}
bool ManagedScript::WaitForLoad(int timeoutMs)
{
	if(IsLoad())return true;
	// The manual-reset signal also covers completion between IsLoad and Wait.
	if(!loadReady_ || loadReady_->Wait(timeoutMs) == WAIT_FAILED)
		throw gstd::wexception(L"Script load wait failed");
	return IsLoad();
}
void ManagedScript::SetScriptManager(ScriptManager* manager)
{
	scriptManager_ = manager;
	mainThreadID_ = scriptManager_->GetMainThreadID();
	idScript_ = scriptManager_->IssueScriptID();
}
gstd::value ManagedScript::RequestEvent(_int64 type, const std::vector<gstd::value>& listValue)
{
	PlayProfile::Scope timing(PlayProfile::Notify);
	if(!IsEventExists("Event"))return gstd::value();

	// Keep the last outer arguments available outside @Event as before.
	// Synchronous inner calls borrow their own caller's arguments.
	struct RestoreEvent {
		ManagedScript& script;
		_int64 type;
		const std::vector<gstd::value>* args;
		gstd::value result;
		~RestoreEvent(){
			script.typeEvent_ = type;
			script.activeEventArgs_ = args;
			script.valueRes_ = result;
		}
	} restore{*this, typeEvent_, activeEventArgs_, valueRes_};

	if(!activeEventArgs_)listValueEvent_ = listValue;
	activeEventArgs_ = restore.args ? &listValue : &listValueEvent_;
	typeEvent_ = type;
	valueRes_ = gstd::value();
	Run("Event");
	return GetResultValue();
}



//STG制御共通関数：スクリプト操作
gstd::value ManagedScript::_LoadChildScript(gstd::script_machine* machine,
	const gstd::value& arg, bool threaded)
{
	auto script = static_cast<ManagedScript*>(machine->data);
	auto manager = script->scriptManager_;
	std::wstring path = arg.as_string();
	if(!manager)throw gstd::wexception(L"Missing script manager");
	auto target = manager->Create(script->GetScriptType());
	if(target == NULL)throw gstd::wexception(L"Unsupported child script type");
	target->SetScriptParameter(script->GetScriptParameter());

	const _int64 id = threaded ? manager->LoadScriptInThread(path, target)
	                           : manager->LoadScript(path, target);
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
gstd::value ManagedScript::Func_LoadScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadChildScript(machine, argv[0], false);
}
gstd::value ManagedScript::Func_LoadScriptInThread(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadChildScript(machine, argv[0], true);
}
static _int64 ReadScriptId(const gstd::value& arg)
{
	const long double id = arg.as_real();
	return gstd::FitsInt64(id) ? static_cast<_int64>(id) : ScriptManager::ID_INVALID;
}
gstd::value ManagedScript::Func_StartScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	scriptManager->StartScript(idScript);
	return value();
}
gstd::value ManagedScript::Func_CloseScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	scriptManager->CloseScript(idScript);
	return value();
}
gstd::value ManagedScript::Func_IsCloseScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	bool res = scriptManager->IsCloseScript(idScript);

	return value(machine->get_engine()->get_boolean_type(), res);
}

gstd::value ManagedScript::Func_GetOwnScriptID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	_int64 res = script->GetScriptID();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value ManagedScript::Func_GetEventType(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	const _int64 res = script->typeEvent_;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value ManagedScript::Func_GetEventArgument(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	const auto& args = script->activeEventArgs_ ? *script->activeEventArgs_ : script->listValueEvent_;
	return ReadArgument(args, argv[0].as_real(), L"スクリプト引数のインデックスが不正です");
}
gstd::value ManagedScript::Func_SetScriptArgument(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	ref_count_ptr<ManagedScript> target = scriptManager->GetScript(idScript);
	if(target == NULL)return value();

	int index = gstd::ScriptIndex(argv[1].as_real());
	target->SetArgumentValue(argv[2], index);

	return value();
}
gstd::value ManagedScript::Func_GetScriptResult(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	gstd::value res = scriptManager->GetScriptResult(idScript);
	return res;
}
gstd::value ManagedScript::Func_SetAutoDeleteObject(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;

	bool bAutoDelete = argv[0].as_boolean();
	script->SetAutoDeleteObject(bAutoDelete);
	return value();
}
gstd::value ManagedScript::Func_NotifyEvent(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	script->CheckRunInMainThread();
	ScriptManager* scriptManager = script->scriptManager_;

	const _int64 idScript = ReadScriptId(argv[0]);
	ref_count_ptr<ManagedScript> target = scriptManager->GetScript(idScript);

	if(target == NULL)return value();

	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))return value();
	std::vector<gstd::value> listArg;
	listArg.push_back(argv[2]);
	gstd::value res = target->RequestEvent(type, listArg);
	
	return res;
}
gstd::value ManagedScript::Func_NotifyEventAll(script_machine* machine, int argc, value const * argv)
{
	ManagedScript* script = (ManagedScript*)machine->data;
	script->CheckRunInMainThread();

	ScriptManager* scriptManager = script->scriptManager_;

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return value();
	std::vector<gstd::value> listArg;
	listArg.push_back(argv[1]);
	scriptManager->RequestEventAll(type, listArg);
	
	return value();
}

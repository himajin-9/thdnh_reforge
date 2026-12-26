#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//DxScriptForEvent
**********************************************************/
function const eventFunction[] =  
{
	//関数：スクリプト操作
	{"EndScript", DxScriptForEvent::Func_EndScript, 0},
	{"GetTarget", DxScriptForEvent::Func_GetTarget, 0},
	{"GetEventValue", DxScriptForEvent::Func_GetEventValue, 1},
	{"SetEventValue", DxScriptForEvent::Func_SetEventValue, 2},

	//関数：キー入力
	{"IsSkip", DxScriptForEvent::Func_IsSkip, 0},

	//定数
	{"ID_TRANSITION",constant<EventImage::ID_TRANSITION>::func, 0},
};
DxScriptForEvent::DxScriptForEvent(EventEngine* engine)
{
	_AddFunction(eventFunction, sizeof(eventFunction) / sizeof(function));
	bScriptEnd_ = false;
	targetId_ = ID_INVALID;
	engine_ = engine;

	gstd::ref_count_ptr<EventImage> image = engine->GetEventImage();
	int layer = image->GetForegroundLayerIndex();
	SetObjectManager(image->GetObjectManager(layer));
}
DxScriptForEvent::~DxScriptForEvent()
{
	Clear();
}
std::vector<char> DxScriptForEvent::_Include(std::vector<char>& source)
{
	std::vector<char> res = ScriptClientBase::_Include(source);
	std::string strMain = "@MainLoop{yield;}";

	res.insert(res.end(), strMain.begin(), strMain.end());

	return res;
}
void DxScriptForEvent::Clear()
{
	std::set<int>::iterator itr = listObj_.begin();
	for(; itr != listObj_.end() ; itr++)
	{
		objManager_->DeleteObject(*itr);
	}
}
bool DxScriptForEvent::SetSourceFromFile(std::wstring path)
{
	SetScriptEngineCache(engine_->GetScriptEngineCache());
	return ScriptClientBase::SetSourceFromFile(path);
}
void DxScriptForEvent::SetSource(std::string source)
{
	code_ = source;
	ScriptClientBase::SetSource(source);
}
int DxScriptForEvent::AddObject(gstd::ref_count_ptr<DxScriptObjectBase>::unsync obj)
{
	int res = DxScript::AddObject(obj);
	if(res != ID_INVALID)listObj_.insert(res);
	return res;
}
void DxScriptForEvent::DeleteObject(int id)
{
	if(id == ID_INVALID)return;
	DxScript::DeleteObject(id);
	std::set<int>::iterator itr = listObj_.find(id);
	if(itr == listObj_.end())return;
	listObj_.erase(itr);
}
static value ToScriptValue(script_engine* engine, EventValue& arg)
{
	if(arg.IsReal())return value(engine->get_real_type(), (long double)arg.GetReal());
	if(arg.IsBoolean())return value(engine->get_boolean_type(), arg.GetBoolean());
	if(arg.IsString())return value(engine->get_string_type(), to_wide(arg.GetString()));
	return value();
}
void DxScriptForEvent::AddArgumentValue(gstd::ref_count_ptr<EventValue> arg)
{
	ScriptClientBase::AddArgumentValue(ToScriptValue(machine_->get_engine(), *arg));
}
void DxScriptForEvent::Read(gstd::RecordBuffer& record)
{
	//ファイルパス
	std::wstring path = record.GetRecordAsStringW("path");
	path = PathProperty::GetModuleDirectory() + path;

	//実行メソッド
	method_ = record.GetRecordAsStringA("method");

	//ターゲット
	targetId_ = record.GetRecordAsInteger("target");

	//コード
	code_ = record.GetRecordAsStringA("code");

	if(code_.size() > 0)
	{
		SetSource(code_);
		SetPath(path);
	}
	else
	{
		SetSourceFromFile(path);
	}
}
void DxScriptForEvent::Write(gstd::RecordBuffer& record)
{
	//ファイルパス
	std::wstring path = GetPath();
	path = PathProperty::GetPathWithoutModuleDirectory(path);
	record.SetRecordAsStringW("path", path);

	//実行メソッド
	record.SetRecordAsStringA("method", method_);

	//ターゲット
	record.SetRecordAsInteger("target", targetId_);

	//コード
	record.SetRecordAsStringA("code", code_);
}

//関数：スクリプト操作
gstd::value DxScriptForEvent::Func_EndScript(script_machine* machine, int argc, value const * argv)
{
	DxScriptForEvent* script = (DxScriptForEvent*)machine->data;
	script->bScriptEnd_ = true;
	return gstd::value();
}
gstd::value DxScriptForEvent::Func_GetTarget(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScriptForEvent* script = (DxScriptForEvent*)machine->data;
	return value(machine->get_engine()->get_real_type(),(long double)script->targetId_);
}
static ref_count_ptr<EventValue> RequireEventValue(EventEngine* engine, const std::wstring& name)
{
	auto result = engine->GetEventValue(to_mbcs(name));
	if(result == NULL)throw gstd::wexception(L"存在しない変数:" + name);
	return result;
}
gstd::value DxScriptForEvent::Func_GetEventValue(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto script = static_cast<DxScriptForEvent*>(machine->data);
	auto eValue = RequireEventValue(script->engine_, argv[0].as_string());
	return ToScriptValue(machine->get_engine(), *eValue);
}
gstd::value DxScriptForEvent::Func_SetEventValue(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto script = static_cast<DxScriptForEvent*>(machine->data);
	auto eValue = RequireEventValue(script->engine_, argv[0].as_string());

	if(argv[1].get_type() == machine->get_engine()->get_real_type())
	{
		eValue->SetReal(argv[1].as_real());
	}
	else if(argv[1].get_type() == machine->get_engine()->get_boolean_type())
	{
		eValue->SetBoolean(argv[1].as_boolean());
	}
	else if(argv[1].get_type() == machine->get_engine()->get_string_type())
	{
		eValue->SetString(to_mbcs(argv[1].as_string()));
	}
	return gstd::value();
}

//関数：キー入力
gstd::value DxScriptForEvent::Func_IsSkip(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScriptForEvent* script = (DxScriptForEvent*)machine->data;
	EventEngine* engine = script->engine_;
	gstd::ref_count_ptr<EventKeyState> key = engine->GetEventKeyState();

	return gstd::value(machine->get_engine()->get_boolean_type(), key->IsSkip() || key->IsNext());
}

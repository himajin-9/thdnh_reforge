#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

//EventEngine
EventEngine::EventEngine() : bCriticalFrame_(false)
{
	state_ = STATE_RUN;
}
EventEngine::~EventEngine()
{
	FileManager::GetBase()->WaitForThreadLoadComplete();

	listScript_.clear();
	windowManager_ = NULL;
	textEvent_ = NULL;
	image_ = NULL;
	keyState_ = NULL;
	frameGlobal_ = NULL;
}
bool EventEngine::Initialize()
{
	windowManager_ = new EventWindowManager(this);
	windowManager_->Initialize();
	textEvent_ = new EventText();
	logEvent_ = new EventLogText(this);
	image_ = new EventImage();
	keyState_ = new EventKeyState(this);
	sound_ = new EventSound();
	bCriticalFrame_ = false;
	frameGlobal_ = new EventFrame();
	cacheScriptEngine_ = new ScriptEngineCache();
	return true;
}
void EventEngine::_RaiseError(std::wstring msg)
{
	ref_count_ptr<EventFrame> frame = *frame_.rbegin();
	if(frame != NULL)
	{
		gstd::ref_count_ptr<EventScriptCode> code = frame->GetCurrentCode();
		std::wstring path = GetSourcePath(frame->GetActiveSource());
		if(code != NULL)
		{
			msg += StringUtility::Format(L"line[%d] path[%s]", code->GetLine(), path.c_str());
		}
	}
	throw gstd::wexception(msg.c_str());
}
void EventEngine::_RunCode()
{
	if(frame_.size() == 0)return;

	bCriticalFrame_ = false;
	_WorkWindow();
	keyState_->Work();

	while(true)
	{
		if(activeCodeExecuter_ != NULL)
		{
			activeCodeExecuter_->Execute();
			std::list<gstd::ref_count_ptr<EventScriptCodeExecuter> >::iterator itr;
			for(itr = parallelCodeExecuter_.begin(); itr != parallelCodeExecuter_.end();)
			{
				(*itr)->Execute();
				if((*itr)->IsEnd())
				{
					itr = parallelCodeExecuter_.erase(itr);
				}
				else itr++;
			}

			bool bEndCode = activeCodeExecuter_->IsEnd() && parallelCodeExecuter_.size() == 0;
			if(bEndCode)
			{
				activeCodeExecuter_=NULL;
			}
			else
			{
				break;
			}
		}
		else if(textEvent_->HasNext())
		{
			//表示中テキストが残っている場合
			bool bNext = keyState_->IsNext();
			bool bSkip = keyState_->IsSkip();
			if(!bNext && !bSkip)
			{
				textEvent_->Next();
			}
			else if(bNext || bSkip)
			{
				textEvent_->NextSkip();
			}
			break;
		}
		else
		{
			keyState_->SetNextEnable(false);
			windowManager_->GetMouseCaptureLayer()->ClearEvent();

			//テキストが残っていない場合、次のコードを読み込む
			ref_count_ptr<EventFrame> frameActive = *frame_.rbegin();
			while(frameActive->IsEnd())
			{
				//フレーム終了
				int next = frameActive->GetReturnPosition();
				frame_.pop_back();
				if(frame_.size() == 0)return;
				//if(frameActive->GetBlock()->IsGlobal())return;
				if(frameActive->IsAutoGlobal())return;//自動グローバル処理の場合は抜ける
				frameActive = *frame_.rbegin();
				if(next == EventScriptBlock::POS_NULL)
				{
					//返る位置が指定されて無い場合、
					//その次のコードから継続する
					next = frameActive->GetCurrentPosition() + 1;
				}
				frameActive->SetCurrentPosition(next);
				if(!frameActive->HasNextCode())
					frameActive->SetEnd();
			}

			gstd::ref_count_ptr<EventScriptCode> code = frameActive->GetCurrentCode();
			int typeCode = code->GetType();
			if(typeCode == EventScriptCode::TYPE_TEXT)
			{
				EventScriptCode_Text* codeText = (EventScriptCode_Text*)code.GetPointer();

				std::wstring wText = StringUtility::ConvertMultiToWide(codeText->GetText());
				textEvent_->SetSource(wText);
			}
			else if(typeCode == EventScriptCode::TYPE_WAIT_CLICK)
			{
				activeCodeExecuter_ = new EventScriptCodeExecuter_WaitClick(this);
			}
			else if(typeCode == EventScriptCode::TYPE_WAIT_NEXT_PAGE)
			{
				activeCodeExecuter_ = new EventScriptCodeExecuter_WaitNextPage(this);
			}
			else if(typeCode == EventScriptCode::TYPE_WAIT_TIME)
			{
				EventScriptCode_WaitTime* codeWaitTime = (EventScriptCode_WaitTime*)code.GetPointer();
				activeCodeExecuter_ = new EventScriptCodeExecuter_WaitTime(this, codeWaitTime);
			}
			else if(typeCode == EventScriptCode::TYPE_CLEAR_MESSAGE)
			{
				std::string text = StringUtility::ConvertWideToMulti(textEvent_->GetText());
				logEvent_->Add(text, "");
				textEvent_->Clear();
			}
			else if(typeCode == EventScriptCode::TYPE_NAME)
			{
				EventScriptCode_Name* codeName = (EventScriptCode_Name*)code.GetPointer();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeName->GetName());
				std::string name = val->GetString();
				std::wstring wName = StringUtility::ConvertMultiToWide(name);

				gstd::ref_count_ptr<EventNameWindow> wndName = windowManager_->GetNameWindow();
				if(wndName != NULL)wndName->SetText(wName);
			}
			else if(typeCode == EventScriptCode::TYPE_TRANSITION)
			{
				EventScriptCode_Transition* codeTrans = (EventScriptCode_Transition*)code.GetPointer();
				EventScriptCodeExecuter_Transition* executer = new EventScriptCodeExecuter_Transition(this, codeTrans);
				activeCodeExecuter_ = executer;
			}
			else if(typeCode == EventScriptCode::TYPE_VISIBLE_TEXT)
			{
				EventScriptCode_VisibleText* codeVisibleText = (EventScriptCode_VisibleText*)code.GetPointer();
				bool bVisible = codeVisibleText->IsVisible();
				windowManager_->SetTextVisible(bVisible);
			}
			else if(typeCode == EventScriptCode::TYPE_VAR)
			{
				EventScriptCode_Var* codeVar = (EventScriptCode_Var*)code.GetPointer();
				std::string& name = codeVar->GetName();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeVar->GetValue());
				if(frameActive->GetBlock()->IsGlobal())
				{
					frameGlobal_->AddValue(name, val);
				}
				else
				{
					frameActive->AddValue(name, val);
				}
			}
			else if(typeCode == EventScriptCode::TYPE_EVAL)
			{
				EventScriptCode_Eval* codeEval = (EventScriptCode_Eval*)code.GetPointer();
				std::string& name = codeEval->GetName();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeEval->GetValue());
				ref_count_ptr<EventValue> dest = frameActive->GetValue(name);
				dest->Copy(*val.GetPointer());
				if((*frame_.begin())->GetBlock()->IsGlobal())
				{
					frameGlobal_->SetValue(name, val);
				}
				else
				{
					frameActive->SetValue(name, dest);
				}
			}
			else if(typeCode == EventScriptCode::TYPE_SYSVAL)
			{
				EventScriptCode_SysVal* codeSysVal = (EventScriptCode_SysVal*)code.GetPointer();
				std::string& name = codeSysVal->GetName();
				bool bGlobal = codeSysVal->IsGlobal();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeSysVal->GetValue());

				std::string syskey = bGlobal ?
					SystemValueManager::RECORD_SYSTEM_GLOBAL : SystemValueManager::RECORD_SYSTEM;
				SystemValueManager* svm = SystemValueManager::GetBase();
				ref_count_ptr<RecordBuffer> record = svm->GetRecordBuffer(syskey);

				int typeVal = val->GetType();
				switch(typeVal)
				{
					case EventValue::TYPE_BOOLEAN:
						record->SetRecordAsBoolean(name, val->GetBoolean());
						break;
					case EventValue::TYPE_REAL:
						record->SetRecordAsDouble(name, val->GetReal());
						break;
					case EventValue::TYPE_STRING:
						record->SetRecordAsStringA(name, val->GetString());
						break;
				}

			}
			else if(typeCode == EventScriptCode::TYPE_OUTPUT)
			{
				EventScriptCode_Output* codeOut = (EventScriptCode_Output*)code.GetPointer();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeOut->GetValue());

				std::wstring wText = StringUtility::ConvertMultiToWide(val->GetString());
				textEvent_->SetSource(wText);
			}
			else if(typeCode == EventScriptCode::TYPE_IMAGE)
			{
				EventScriptCode_Image* codeImage = (EventScriptCode_Image*)code.GetPointer();
				EventScriptCodeExecuter_Image* executer = new EventScriptCodeExecuter_Image(this, codeImage);

				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeImage->GetWaitEnd());
				bool bWaitEnd = val->GetBoolean();
				if(bWaitEnd)
					activeCodeExecuter_ = executer;
				else
					parallelCodeExecuter_.push_back(executer);
			}
			else if(typeCode == EventScriptCode::TYPE_SOUND)
			{
				EventScriptCode_Sound* codeSound = (EventScriptCode_Sound*)code.GetPointer();
				EventValueParser parser(this);
				ref_count_ptr<EventValue> val = parser.GetEventValue(codeSound->GetPath());
				std::string path = val->GetString();
				if(path.size() > 0)
				{
					sound_->Play(codeSound->GetSoundType(), path);
				}
				else
				{
					sound_->Delete(codeSound->GetSoundType());
				}
			}
			else if(typeCode == EventScriptCode::TYPE_IF)
			{
				while(true)
				{
					ref_count_ptr<EventScriptCode_If> codeIf = ref_count_ptr<EventScriptCode_If>::DownCast(code);
					std::string param = codeIf->GetParameter();
					EventValueParser parser(this);
					ref_count_ptr<EventValue> val = parser.GetEventValue(param);
					if(val->GetBoolean())
					{
						ref_count_ptr<EventFrame> pFrame = new EventFrame();
						pFrame->SetActiveSource(frameActive->GetActiveSource());

						ref_count_ptr<EventScriptBlock> block = codeIf;
						pFrame->SetBlock(block);

						frame_.push_back(pFrame);
						break;
					}

					int posNext = codeIf->GetNextElsePosition();
					if(posNext > 0)
					{
						frameActive->SetCurrentPosition(posNext);
						code = frameActive->GetCurrentCode();
					}
					else
					{
						//if該当なし
						frameActive->SetCurrentPosition(codeIf->GetEndPosition());
						break;
					}
				}
				continue;
			}
			else if(typeCode == EventScriptCode::TYPE_JUMP)
			{
				ref_count_ptr<EventScriptCode_Jump> codeJump = ref_count_ptr<EventScriptCode_Jump>::DownCast(code);
				EventValueParser parser(this);
				std::string path = parser.GetEventValue(codeJump->GetPath())->GetString();
				std::string name = parser.GetEventValue(codeJump->GetName())->GetString();

				ref_count_ptr<EventScriptBlock> block;
				ref_count_ptr<EventFrame> frameJump = new EventFrame();
				if(path.size() == 0)
				{
					//自スクリプト
					block = frameActive->GetActiveSource()->GetEventBlock(name);
					frameJump->SetActiveSource(frameActive->GetActiveSource());
				}
				else
				{
					//別ファイルスクリプト
					std::wstring wPath = StringUtility::ConvertMultiToWide(path);
					gstd::ref_count_ptr<EventScriptSource> source = _GetSource(wPath);
					frameJump->SetActiveSource(source);
					block = source->GetEventBlock(name);
				}

				if(block != NULL)
				{
					if(codeJump->IsGoSub())
					{
						int current = frameActive->GetCurrentPosition() + 1;
						frameJump->SetBlock(block);
						frame_.push_back(frameJump);
						frameJump->SetReturnPosition(current);
					}
					else
					{
						int current = frameActive->GetCurrentPosition() + 1;
						frameJump->SetBlock(block);
						frame_.clear();
						frame_.push_back(frameJump);
						frameJump->SetReturnPosition(current);
					}
				}
				else
				{
					_RaiseError(L"存在しないブロックが指定されました");
				}

				continue;
			}
			else if(typeCode == EventScriptCode::TYPE_SCRIPT)
			{
				ref_count_ptr<EventScriptCode_Script> codeScript = ref_count_ptr<EventScriptCode_Script>::DownCast(code);
				EventValueParser parser(this);
				std::string path = parser.GetEventValue(codeScript->GetPath())->GetString();
				std::string method = parser.GetEventValue(codeScript->GetMethod())->GetString();
				std::string code = parser.GetEventValue(codeScript->GetCode())->GetString();
				code = StringUtility::ReplaceAll(code, "\\\"", "\"");
				std::string scriptId = parser.GetEventValue(codeScript->GetId())->GetString();
				bool bWait = parser.GetEventValue(codeScript->GetWaitEnd())->GetBoolean();
				int target;
				if(!gstd::TryInt32(parser.GetEventValue(codeScript->GetTargetId())->GetReal(), target))
					throw gstd::wexception(L"Invalid event target ID");
				std::vector<std::string> listArg = codeScript->GetArgumentList();

				if(method.size() == 0)_RaiseError(L"methodのないスクリプトを実行しようとしました");

				std::wstring wPath = StringUtility::ConvertMultiToWide(path);
				DxScriptForEvent* script = new DxScriptForEvent(this);
				script->SetTargetId(target);
				script->SetMethod(method);
				if(path.size() > 0)
					script->SetSourceFromFile(wPath);
				else if(code.size() > 0)
				{
					script->SetSource(code);

					std::wstring path = GetSourcePath(frameActive->GetActiveSource());
					script->SetPath(wPath);
				}

				script->SetScriptId(scriptId);
				script->Compile();
				if(listArg.size() > 0)
				{
					const size_t countArg = listArg.size();
					for(size_t iArg = 0 ; iArg < countArg ; iArg++)
					{
						ref_count_ptr<EventValue> eArg = parser.GetEventValue(listArg[iArg]);
						script->AddArgumentValue(eArg);
					}
				}
				script->Run(method);

				if(codeScript->IsEndScript())
				{
					std::list<gstd::ref_count_ptr<DxScriptForEvent> >::iterator itr;
					for(itr = listScript_.begin() ; itr != listScript_.end() ; itr++)
					{
						gstd::ref_count_ptr<DxScriptForEvent> script = (*itr);
						if(scriptId == script->GetScriptId() ||
							(wPath == script->GetPath() && method == script->GetMethod() )
							)
						{
							script->EndScript();
						}
					}
				}
				else
				{
					if(bWait)
					{
						EventScriptCodeExecuter_Script* executer = new EventScriptCodeExecuter_Script(this, script);
						activeCodeExecuter_ = executer;
					}
					listScript_.push_back(script);
				}
			}
			else
			{
				//不明なタグや、テキストレンダラにそのままわたすタグ
				int res = _RunCode(frameActive, code);
				if(res == RUN_RETURN_NONE)
				{
					std::wstring wText = StringUtility::ConvertMultiToWide(code->GetCodeText());
					textEvent_->SetSource(wText);
				}
			}

			if(frameActive->HasNextCode())
				frameActive->NextCode();
			else
				frameActive->SetEnd();
			bCriticalFrame_ = true;
		}
	}

	//スキップ中の場合は、強制更新不要
	if(keyState_->IsSkip())
		bCriticalFrame_ = false;
}
void EventEngine::_RunScript()
{
	//スクリプト実行
	std::list<gstd::ref_count_ptr<DxScriptForEvent> >::iterator itrScript;
	for(itrScript = listScript_.begin() ; itrScript != listScript_.end() ; )
	{
		gstd::ref_count_ptr<DxScriptForEvent> &script = (*itrScript);
		if(script->IsScriptEnd())
		{
			script->Clear();
			itrScript = listScript_.erase(itrScript);
		}
		else
		{
			script->Run("MainLoop");
			itrScript++;
		}
	}
}
void EventEngine::_WorkWindow()
{
	windowManager_->Work();
}
gstd::ref_count_ptr<EventScriptSource> EventEngine::_GetSource(std::wstring path)
{
	gstd::ref_count_ptr<EventScriptSource> res = NULL;
	if(mapSource_.find(path) != mapSource_.end())
	{
		res = mapSource_[path];
	}
	else
	{
		EventScriptCompiler compiler;
		compiler.SetPath(path);
		res = compiler.Compile();

		if(res == NULL) {
			throw gstd::wexception(L"コンパイル失敗");
		}

		ref_count_ptr<EventScriptBlock> block = res->GetEventBlock(EventScriptBlock::BLOCK_GLOBAL);
		if(block != NULL)
		{
			frameGlobal_->SetActiveSource(res);
			frameGlobal_->SetBlock(block);

			ref_count_ptr<EventFrame> frame = new EventFrame();
			frame->SetAutoGlobal(true);
			frame->SetActiveSource(res);
			frame->SetBlock(block);
			frame_.push_back(frame);
			_RunCode();
		}

		mapSource_[path] = res;
	}
	return res;
}

void EventEngine::Work()
{
	try
	{
		//状態変更
		CheckStateChenge();

		//実行
		if(state_ == STATE_RUN)
		{
			_RunCode();
			_RunScript();
		}
		else if(state_ == STATE_LOG)
		{
			_WorkWindow();
		}
		else if(state_ == STATE_HIDE_TEXT)
		{
			_WorkWindow();
			_RunScript();
		}
	}
	catch(gstd::wexception& e)
	{
		_RaiseError(e.what());
	}
}
void EventEngine::Render()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	ref_count_ptr<DxCamera2D> camera = graphics->GetCamera2D();

	camera->SetEnable(true);
	image_->Render(image_->GetForegroundLayerIndex());
	camera->SetEnable(false);

	windowManager_->Render();
}

void EventEngine::SetSource(std::wstring path)
{
	ref_count_ptr<EventScriptSource> source = _GetSource(path);
	ref_count_ptr<EventFrame> frame = new EventFrame();
	frame->SetActiveSource(source);

	ref_count_ptr<EventScriptBlock> block = source->GetEventBlock("main");
	frame->SetBlock(block);

	frame_.push_back(frame);
}
gstd::ref_count_ptr<EventScriptSource> EventEngine::GetSource(std::wstring path)
{
	if(mapSource_.find(path) == mapSource_.end())return NULL;
	return mapSource_[path];
}
std::wstring EventEngine::GetSourcePath(gstd::ref_count_ptr<EventScriptSource> source)
{
	std::wstring res = L"";
	std::map<std::wstring, gstd::ref_count_ptr<EventScriptSource> >::iterator itrSource;
	for(itrSource = mapSource_.begin() ; itrSource != mapSource_.end() ; itrSource++)
	{
		gstd::ref_count_ptr<EventScriptSource> tSource = (*itrSource).second;
		if(source == tSource)
		{
			res = (*itrSource).first;
			break;
		}
	}
	return res;
}
bool EventEngine::IsEnd()
{
	return frame_.size() == 0;
}
gstd::ref_count_ptr<EventValue> EventEngine::GetEventValue(std::string key)
{
	gstd::ref_count_ptr<EventValue> res = NULL;
	bool bInner = true;
	int count = CheckedCount(frame_.size());
	for(int iFrame = count - 1 ; iFrame >= 0 && res == NULL && bInner; iFrame--)
	{
		ref_count_ptr<EventFrame> frame = frame_[iFrame];
		res = frame->GetValue(key);
		bInner = frame->IsInnerBlock();
	}

	if(res == NULL)
	{
		res = frameGlobal_->GetValue(key);
	}

	if(res == NULL)
	{
		SystemValueManager* svm = SystemValueManager::GetBase();
		if(!svm)return NULL;
		ref_count_ptr<RecordBuffer> record = svm->GetRecordBuffer(SystemValueManager::RECORD_SYSTEM);
		if(record == NULL)record = svm->GetRecordBuffer(SystemValueManager::RECORD_SYSTEM_GLOBAL);
		if(record != NULL)
		{
			if(record->IsExists(key))
			{
				res = new EventValue();
				int type = record->GetEntryType(key);
				switch(type)
				{
					case RecordEntry::TYPE_BOOLEAN:
						res->SetBoolean(record->GetRecordAsBoolean(key));
						break;
					case RecordEntry::TYPE_DOUBLE:
						res->SetReal(record->GetRecordAsDouble(key));
						break;
					case RecordEntry::TYPE_STRING_A:
						res->SetString(record->GetRecordAsStringA(key));
						break;
				}
			}
		}
	}

	return res;
}
void EventEngine::SetState(int state)
{
	if(state_ == state)return;

	EventWindowManager* windowManager = GetWindowManager().GetPointer();
	EventTextWindow* wndText = windowManager->GetTextWindow().GetPointer();
	EventNameWindow * wndName = windowManager->GetNameWindow().GetPointer();
	EventLogWindow* wndLog = windowManager->GetLogWindow().GetPointer();
	bool bTextVisible = windowManager->IsTextVisible();
	if(!bTextVisible)state = STATE_RUN;

	state_ = state;
	if(state == STATE_LOG)
	{
		wndText->SetWindowVisible(false);
		wndName->SetWindowVisible(false);
		wndLog->ResetPosition();
		wndLog->SetWindowEnable(true);
		wndLog->SetWindowVisible(true);
	}
	else if(state == STATE_RUN)
	{
		wndText->SetWindowVisible(true);
		wndName->SetWindowVisible(true);
		wndLog->SetWindowEnable(false);
		wndLog->SetWindowVisible(false);
	}
	else if(state == STATE_HIDE_TEXT)
	{
		wndText->SetWindowVisible(false);
		wndName->SetWindowVisible(false);
		wndLog->SetWindowEnable(false);
		wndLog->SetWindowVisible(false);
	}

	DxButton* btnSave = windowManager->GetSaveButton().GetPointer();
	DxButton* btnLoad = windowManager->GetLoadButton().GetPointer();
	if(btnSave != NULL)
	{
		btnSave->SetWindowVisible(state == STATE_RUN);
		btnSave->SetWindowEnable(state == STATE_RUN);
	}
	if(btnLoad != NULL)
	{
		btnLoad->SetWindowVisible(state == STATE_RUN);
		btnLoad->SetWindowEnable(state == STATE_RUN);
	}

	DirectInput* input = DirectInput::GetBase();
	input->ResetMouseState();
}
void EventEngine::CheckStateChenge()
{
	DirectInput* input = DirectInput::GetBase();
	if(state_ == STATE_RUN)
	{
		bool bChangeLOG = input->GetMouseMoveZ() > 0;
		bool bChangeHideText = input->GetMouseState(DI_MOUSE_RIGHT) == KEY_PULL;

		if(bChangeLOG)SetState(STATE_LOG);
		else if(bChangeHideText)SetState(STATE_HIDE_TEXT);
	}
	else if(state_ == STATE_HIDE_TEXT)
	{
		bool bChangeRun = false;
		bChangeRun |= keyState_->IsSkip();
		bChangeRun |= (input->GetMouseState(DI_MOUSE_LEFT) == KEY_PULL);
		bChangeRun |= (input->GetMouseState(DI_MOUSE_RIGHT) == KEY_PULL);
		if(bChangeRun)SetState(STATE_RUN);
	}
}

bool EventEngine::IsSaveEnable()
{
	if(activeCodeExecuter_ == NULL)return false;
	bool bEnable = ref_count_ptr<EventScriptCodeExecuter_WaitClick>::DownCast(activeCodeExecuter_) != NULL;
	return bEnable;
}
bool EventEngine::Load(std::wstring path)
{
	RecordBuffer record;
	record.ReadFromFile(path);

	return Load(record);
}
bool EventEngine::Load(gstd::RecordBuffer& record)
{
	Read(record);

	//とりあえずクリック待ち
	textEvent_->NextSkip();
	activeCodeExecuter_ = new EventScriptCodeExecuter_WaitClick(this);

	SetState(STATE_RUN);

	return true;
}
bool EventEngine::Save(std::wstring path)
{
	RecordBuffer record;
	Write(record);
	record.WriteToFile(path);
	return true;
}
void EventEngine::Read(gstd::RecordBuffer& record)
{
	//テキストウィンドウ
	std::wstring textDisp = record.GetRecordAsStringW("DispText");
	textEvent_->SetSource(textDisp);

	//スクリプトパス
	int countSource = record.GetRecordAsInteger("SourceCount");
	if(countSource < 0 || countSource > record.GetEntryCount())throw gstd::wexception(L"Invalid event record count");
	for(int iSource = 0 ; iSource < countSource ; iSource++)
	{
		std::wstring path = record.GetRecordAsStringW(StringUtility::Format("SourcePath%d", iSource));
		path = PathProperty::GetModuleDirectory() + path;

		EventScriptCompiler compiler;
		compiler.SetPath(path);
		gstd::ref_count_ptr<EventScriptSource> source = compiler.Compile();

		mapSource_[path] = source;
	}

	//グローバル変数フレーム
	gstd::RecordBuffer recGlobalFrame;
	record.GetRecordAsRecordBuffer("GlobalFrame", recGlobalFrame);
	frameGlobal_->ReadRecord(recGlobalFrame, this);

	//フレーム
	int countFrame = record.GetRecordAsInteger("FrameCount");
	if(countFrame < 0 || countFrame > record.GetEntryCount())throw gstd::wexception(L"Invalid event record count");
	frame_.resize(countFrame);
	for(int iFrame = 0 ; iFrame < countFrame ; iFrame++)
	{
		gstd::RecordBuffer recFrame;
		if(!record.GetRecordAsRecordBuffer(StringUtility::Format("Frame%d", iFrame), recFrame))
			throw gstd::wexception(L"Missing event frame");
		EventFrame* frame = new EventFrame();
		frame->ReadRecord(recFrame, this);

		frame_[iFrame] = frame;
	}

	//表示中画像
	RecordBuffer recImage;
	record.GetRecordAsRecordBuffer("image", recImage);
	image_->Read(recImage);

	//ウィンドウ
	RecordBuffer recWindow;
	record.GetRecordAsRecordBuffer("window", recWindow);
	windowManager_->Read(recWindow);

	//音声
	RecordBuffer recSound;
	record.GetRecordAsRecordBuffer("sound", recSound);
	sound_->Read(recSound);

	//実行中スクリプト
	int countScript = record.GetRecordAsInteger("ScriptCount");
	if(countScript < 0 || countScript > record.GetEntryCount())throw gstd::wexception(L"Invalid event record count");
	for(int iScript = 0 ; iScript < countScript ; iScript++)
	{
		RecordBuffer recScript;
		record.GetRecordAsRecordBuffer(StringUtility::Format("Script%d", iScript), recScript);

		DxScriptForEvent* script = new DxScriptForEvent(this);
		script->Read(recScript);
		script->Compile();
		script->Run(script->GetMethod());

		listScript_.push_back(script);
	}
}
void EventEngine::Write(gstd::RecordBuffer& record)
{
	//テキストウィンドウ
	std::wstring wTextDisp = textEvent_->GetText();
	record.SetRecordAsStringW("DispText", wTextDisp);

	//スクリプトパス
	int iSource = 0;
	record.SetRecordAsInteger("SourceCount", CheckedCount(mapSource_.size()));
	std::map<std::wstring, gstd::ref_count_ptr<EventScriptSource> >::iterator itrSource;
	for(itrSource = mapSource_.begin() ; itrSource != mapSource_.end() ; itrSource++)
	{
		std::wstring path = (*itrSource).first;
		path = PathProperty::GetPathWithoutModuleDirectory(path);

		record.SetRecordAsStringW(StringUtility::Format("SourcePath%d", iSource), path);
		iSource++;
	}

	//グローバル変数フレーム
	gstd::RecordBuffer recGlobalFrame;
	frameGlobal_->WriteRecord(recGlobalFrame, this);
	record.SetRecordAsRecordBuffer("GlobalFrame", recGlobalFrame);

	//フレーム
	int countFrame = CheckedCount(frame_.size());
	record.SetRecordAsInteger("FrameCount", countFrame);
	for(int iFrame = 0 ; iFrame < countFrame ; iFrame++)
	{
		gstd::RecordBuffer recFrame;
		frame_[iFrame]->WriteRecord(recFrame, this);
		record.SetRecordAsRecordBuffer(StringUtility::Format("Frame%d", iFrame), recFrame);
	}

	//表示中画像
	RecordBuffer recImage;
	image_->Write(recImage);
	record.SetRecordAsRecordBuffer("image", recImage);

	//ウィンドウ
	RecordBuffer recWindow;
	windowManager_->Write(recWindow);
	record.SetRecordAsRecordBuffer("window", recWindow);

	//音声
	RecordBuffer recSound;
	sound_->Write(recSound);
	record.SetRecordAsRecordBuffer("sound", recSound);

	//実行中スクリプト
	int countScript = 0;
	std::list<gstd::ref_count_ptr<DxScriptForEvent> >::iterator itrScript;
	for(itrScript = listScript_.begin() ; itrScript != listScript_.end() ; itrScript++)
	{
		gstd::ref_count_ptr<DxScriptForEvent> &script = (*itrScript);
		if(script == NULL)continue;
		if(script->IsScriptEnd())continue;

		RecordBuffer recScript;
		script->Write(recScript);
		record.SetRecordAsRecordBuffer(StringUtility::Format("Script%d", countScript), recScript);

		countScript++;
	}
	record.SetRecordAsInteger("ScriptCount", countScript);
}

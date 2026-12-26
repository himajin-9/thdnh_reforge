#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//EventScriptCodeExecuter
**********************************************************/
EventScriptCodeExecuter::EventScriptCodeExecuter(EventEngine* engine)
{
	engine_ = engine;
	bEnd_ = false;
}
EventScriptCodeExecuter::~EventScriptCodeExecuter()
{

}
int EventScriptCodeExecuter::_GetElementInteger(std::string value)
{
	EventValueParser parser(engine_);
	ref_count_ptr<EventValue> res = parser.GetEventValue(value);
	int result;
	if(!gstd::TryInt32(floorl(res->GetReal() + 0.5), result))
		throw gstd::wexception(L"Invalid event integer");
	return result;
}
double EventScriptCodeExecuter::_GetElementReal(std::string value)
{
	EventValueParser parser(engine_);
	ref_count_ptr<EventValue> res = parser.GetEventValue(value);
	return res->GetReal();
}
bool EventScriptCodeExecuter::_GetElementBoolean(std::string value)
{
	EventValueParser parser(engine_);
	ref_count_ptr<EventValue> res = parser.GetEventValue(value);
	return res->GetBoolean();
}
std::string EventScriptCodeExecuter::_GetElementString(std::string value)
{
	EventValueParser parser(engine_);
	ref_count_ptr<EventValue> res = parser.GetEventValue(value);
	return res->GetString();
}
bool EventScriptCodeExecuter::_IsValieElement(std::string value)
{
	return value != EventScriptCode::STRING_INVALID;
}
//EventScriptCodeExecuter_WaitClick
void EventScriptCodeExecuter_WaitClick::Execute()
{
	gstd::ref_count_ptr<EventKeyState> keyState = engine_->GetEventKeyState();
	bool bkeyNext = keyState->IsNext();
	bool bKeySkip = keyState->IsSkip();

	if(bkeyNext || bKeySkip)
	{
		bEnd_ = true;
	}
}

//EventScriptCodeExecuter_WaitNextPage
void EventScriptCodeExecuter_WaitNextPage::Execute()
{
	gstd::ref_count_ptr<EventKeyState> keyState = engine_->GetEventKeyState();
	bool bkeyNext = keyState->IsNext();
	bool bKeySkip = keyState->IsSkip();

	if(bkeyNext || bKeySkip)
	{
		bEnd_ = true;
	}
}

//EventScriptCodeExecuter_WaitTime
EventScriptCodeExecuter_WaitTime::EventScriptCodeExecuter_WaitTime(EventEngine* engine, EventScriptCode_WaitTime* code)
:EventScriptCodeExecuter(engine)
{
	count_ = 0;
	time_ = _GetElementInteger(code->GetTime());
	bSkipEnable_ = code->IsSkipEnable();
}
void EventScriptCodeExecuter_WaitTime::Execute()
{
	if(count_ >= time_)bEnd_ = true;
	if(bSkipEnable_)
	{
		gstd::ref_count_ptr<EventKeyState> keyState = engine_->GetEventKeyState();
		bool bKeySkip = keyState->IsSkip();
		if(bKeySkip)bEnd_ = true;
	}
	count_++;
}

//EventScriptCodeExecuter_Transition
EventScriptCodeExecuter_Transition::EventScriptCodeExecuter_Transition(EventEngine* engine, EventScriptCode_Transition* code)
:EventScriptCodeExecuter(engine)
{
	code_ = code;
	frame_ = 0;
}
void EventScriptCodeExecuter_Transition::Execute()
{
	if(frame_ == 0)
	{
		DirectGraphics* graphics = DirectGraphics::GetBase();
		TextureManager* manager = TextureManager::GetBase();
		gstd::ref_count_ptr<EventImage> image = engine_->GetEventImage();

		ref_count_ptr<Texture> texture = manager->GetTexture(TextureManager::TARGET_TRANSITION);
		if(!graphics->SetRenderTarget(texture))return;
		graphics->ClearRenderTarget();
		if(!graphics->BeginScene())return;

		//”wŒi‚Í•‚Å“h‚è‚Â‚Ô‚·
		{
			Sprite2D back;
			RECT_D rcDest = {0., 0., (double)graphics->GetScreenWidth(), (double)graphics->GetScreenHeight()};
			back.SetColorRGB(D3DCOLOR_ARGB(255, 0, 0, 0));
			back.SetDestinationRect(rcDest);
			back.Render();
		}

		image->Render(image->GetForegroundLayerIndex());

		graphics->EndScene();
		graphics->SetRenderTarget(NULL);
		image->SwapForeBackLayerIndex();

		int layer = image->GetForegroundLayerIndex();
		gstd::ref_count_ptr<DxScriptObjectManager> objManager = image->GetObjectManager(layer);
		DxScriptObjectBase* obj = NULL;
		int type = code_->GetTransType();
		switch(type)
		{
			case EventScriptCode_Transition::TRANS_NONE:
				break;
			case EventScriptCode_Transition::TRANS_FADE:
			{
				int frame = _GetElementInteger(code_->GetFrame());
				TransitionEffect_FadeOut* effect = new TransitionEffect_FadeOut();
				effect->Initialize(frame, texture);
				effect_ = effect;
				obj = new DxScriptRenderObject_Transition(effect_.GetPointer());

				objManager->AddObject(EventImage::ID_TRANSITION, obj);
				break;
			}
			case EventScriptCode_Transition::TRANS_SCRIPT:
			{
				RECT_D rect = {0., 0., (double)graphics->GetScreenWidth(), (double)graphics->GetScreenHeight()};
				DxScriptSpriteObject2D* sprite = new DxScriptSpriteObject2D();
				sprite->SetTexture(texture);
				sprite->SetRenderPriority(1.0);
				sprite->GetSpritePointer()->SetDestinationRect(rect);
				sprite->GetSpritePointer()->SetSourceRect(rect);
				obj = sprite;
				objManager->AddObject(EventImage::ID_TRANSITION, obj);

				std::string path = _GetElementString(code_->GetPath());
				std::string method = _GetElementString(code_->GetMethod());
				std::wstring wPath = StringUtility::ConvertMultiToWide(path);
				script_ = new DxScriptForEvent(engine_);
				script_->SetTargetId(EventImage::ID_TRANSITION);
				script_->SetMethod(method);
				script_->SetSourceFromFile(wPath);
				script_->Compile();
				script_->Run(method);

				break;
			}
		}
	}

	if(effect_ == NULL && script_ == NULL)
	{
		bEnd_ = true;
		return;
	}

	if(effect_ != NULL)
		effect_->Work();
	else if(script_ != NULL)
		script_->Run("MainLoop");

	gstd::ref_count_ptr<EventKeyState> keyState = engine_->GetEventKeyState();
	bool bkeyNext = keyState->IsNext();
	bool bKeySkip = keyState->IsSkip();

	if(effect_ != NULL)
		bEnd_ = effect_->IsEnd();
	else if(script_ != NULL)
		bEnd_ = script_->IsScriptEnd();

	if(bEnd_ || bkeyNext || bKeySkip)
	{
		gstd::ref_count_ptr<EventImage> image = engine_->GetEventImage();
		int layer = image->GetForegroundLayerIndex();
		gstd::ref_count_ptr<DxScriptObjectManager> objManager = image->GetObjectManager(layer);
		objManager->DeleteObject(EventImage::ID_TRANSITION);
	}
	frame_++;
}


//EventScriptCodeExecuter_Image
EventScriptCodeExecuter_Image::EventScriptCodeExecuter_Image(EventEngine* engine, EventScriptCode_Image* code)
:EventScriptCodeExecuter(engine)
{
	code_ = code;
	frame_ = 0;
	bTrans_ = false;

	EventValueParser parser(engine);
	std::string strPri = code_->GetPriority();
	ref_count_ptr<EventValue> val = parser.GetEventValue(strPri);
	priority_ = val->GetReal();
}
EventScriptCodeExecuter_Image::~EventScriptCodeExecuter_Image()
{
	objManager_ = NULL;
	nowSprite_ = NULL;
	oldSprite_ = NULL;
}
void EventScriptCodeExecuter_Image::_Initialize()
{
	ref_count_ptr<EventImage> imageManager = engine_->GetEventImage();
	int layer = code_->GetLayer();
	if(layer == EventImage::LAYER_FOREGROUND)
		layer = imageManager->GetForegroundLayerIndex();
	else if(layer == EventImage::LAYER_BACKGROUND)
		layer = imageManager->GetBackgroundLayerIndex();
	objManager_ = imageManager->GetObjectManager(layer);

	std::string path = _GetElementString(code_->GetPath());
	std::wstring wPath = StringUtility::ConvertMultiToWide(path);
	int idObj = _GetElementInteger(code_->GetObjectIdentifier());
	if(idObj < 0 || idObj >= objManager_->GetMaxObject())
		throw gstd::wexception(L"Invalid event image ID");
	nowSprite_ = ref_count_ptr<DxScriptSpriteObject2D>::unsync::DownCast(objManager_->GetObject(idObj));
	if(nowSprite_ == NULL && path.size() > 0)
	{
		nowSprite_ = new DxScriptSpriteObject2D();
		nowSprite_->SetRenderPriority(priority_);
		objManager_->AddObject(idObj, nowSprite_);
		bTrans_ = true;
	}

	//ƒpƒXŠm”F
	if(nowSprite_ != NULL)
	{
		ref_count_ptr<Texture> texture = nowSprite_->GetObjectPointer()->GetTexture();
		if(texture == NULL)
		{
			texture = new Texture();
			//texture->CreateFromFile(path);
			texture->CreateFromFileInLoadThread(wPath, true);
			nowSprite_->SetTexture(texture);
			Sprite2D* sprite = nowSprite_->GetSpritePointer();

			RECT_D rect = {0., 0., (double)texture->GetWidth(), (double)texture->GetHeight()};
			sprite->SetDestinationRect(rect);
			sprite->SetVertex(rect, rect, D3DCOLOR_ARGB(255,255,255,255));
			bTrans_ = true;
		}

		if(path.size() != 0)
		{
			if(texture->GetName() != wPath)
			{
				//‰æ‘œ•ÏX
				int idObjOld = EventImage::INDEX_OLD_START + idObj;
				oldSprite_ = new DxScriptSpriteObject2D();
				oldSprite_->Copy(nowSprite_.GetPointer());
				objManager_->AddObject(idObjOld, oldSprite_);

				Sprite2D* sprite = nowSprite_->GetSpritePointer();
				texture = new Texture();
				//texture->CreateFromFile(path);
				texture->CreateFromFileInLoadThread(wPath, true);
				nowSprite_->SetTexture(texture);
				RECT_D rect = {0., 0., (double)texture->GetWidth(), (double)texture->GetHeight()};
				sprite->SetDestinationRect(rect);
				sprite->SetVertex(rect, rect, D3DCOLOR_ARGB(255,255,255,255));
				bTrans_ = true;
			}
		}
		else
		{
			int idObjOld = EventImage::INDEX_OLD_START + idObj;
			oldSprite_ = new DxScriptSpriteObject2D();
			oldSprite_->Copy(nowSprite_.GetPointer());
			objManager_->AddObject(idObjOld, oldSprite_);

			objManager_->DeleteObject(idObj);
			nowSprite_ = NULL;
			bTrans_ = true;
		}

	}

	if(nowSprite_ != NULL)
	{
		if(_IsValieElement(code_->GetLeftDestPoint()))
			nowSprite_->SetX(_GetElementInteger(code_->GetLeftDestPoint()));
		if(_IsValieElement(code_->GetTopDestPoint()))
			nowSprite_->SetY(_GetElementInteger(code_->GetTopDestPoint()));
		if(_IsValieElement(code_->GetPriority()))
			nowSprite_->SetRenderPriority(_GetElementReal(code_->GetPriority()));
	}

	if(_IsValieElement(code_->GetTransition()))
		bTrans_ &= _GetElementBoolean(code_->GetTransition());
}
void EventScriptCodeExecuter_Image::Execute()
{
	const int frameTrans = 10;
	if(frame_ == 0)_Initialize();

	gstd::ref_count_ptr<EventKeyState> keyState = engine_->GetEventKeyState();
	bool bkeyNext = keyState->IsNext();
	bool bKeySkip = keyState->IsSkip();

	if(frame_ >= frameTrans || !bTrans_ || bkeyNext || bKeySkip)
	{
		if(oldSprite_ != NULL)
		{
			objManager_->DeleteObject(oldSprite_->GetObjectID());
		}
		if(nowSprite_ != NULL)
			nowSprite_->SetAlpha(255);
		bEnd_ = true;
		return;
	}

	double dAlpha = (double)255 / (double)frameTrans;

	if(nowSprite_ != NULL)
		nowSprite_->SetAlpha(gstd::ClampInt32(dAlpha * frame_));
	if(oldSprite_ != NULL)
	{
		oldSprite_->SetAlpha(gstd::ClampInt32(255 - dAlpha * frame_));
	}

	frame_++;
}

//EventScriptCodeExecuter_Script
EventScriptCodeExecuter_Script::EventScriptCodeExecuter_Script(EventEngine* engine, DxScriptForEvent* script)
:EventScriptCodeExecuter(engine)
{
	script_ = script;
}
void EventScriptCodeExecuter_Script::Execute()
{
	if(script_->IsScriptEnd())bEnd_ = true;
}

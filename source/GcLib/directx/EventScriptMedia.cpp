#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//EventEngine
**********************************************************/
//EventScriptObjectManager
int EventScriptObjectManager::AddObject(gstd::ref_count_ptr<DxScriptObjectBase>::unsync obj)
{
	int res = DxScript::ID_INVALID;
	if(listUnusedIndex_.size() != 0)
	{
		std::list<int>::iterator itr = listUnusedIndex_.begin();
		for(; itr != listUnusedIndex_.end() ; itr++)
		{
			int index = (*itr);
			if(index >= INDEX_FREE_START)
			{
				res = index;
				listUnusedIndex_.erase(itr);
				break;
			}
		}

		if(res == DxScript::ID_INVALID)return res;
		obj_[res] = obj;
		obj->SetActive(true);
		listActiveObject_.push_back(obj);
		_SetObjectID(obj.GetPointer(), res);
	}
	return res;
}
void EventScriptObjectManager::Read(gstd::RecordBuffer& record)
{
	if(!record.IsExists("count"))return;

	//有効なID数
	int countObj;
	if(!record.GetRecord("count", countObj) || countObj < 0 || countObj > EventImage::INDEX_OLD_START)
		throw gstd::wexception(L"Invalid event image count");
	if(!countObj)return;
	std::vector<int> listValidId(countObj);
	if(!record.GetRecord("ids", listValidId.data(), static_cast<DWORD>(countObj * sizeof(int))))
		throw gstd::wexception(L"Invalid event image IDs");

	std::vector<ref_count_ptr<DxScriptSpriteObject2D>::unsync> restored(countObj);
	bool seen[EventImage::INDEX_OLD_START] = {};
	for(int iObj = 0; iObj < countObj; ++iObj)
	{
		int index = listValidId[iObj];
		if(index < 0 || index >= EventImage::INDEX_OLD_START || index >= obj_.size() || seen[index])
			throw gstd::wexception(L"Invalid event image index");
		seen[index] = true;
		RecordBuffer recObj;
		if(!record.GetRecordAsRecordBuffer(StringUtility::Format("vertex%d", iObj), recObj))
			throw gstd::wexception(L"Missing event image data");

		// Legacy saves include "pri", but restoring it would change draw order (#39 L10).
		D3DXVECTOR3 pos, angle, scale;
		int countVertex = recObj.GetRecordAsInteger("countVertex");
		if(countVertex < 4 || countVertex > INT_MAX / sizeof(VERTEX_TLX) ||
			recObj.GetEntrySize("vertex") != countVertex * sizeof(VERTEX_TLX) ||
			!recObj.GetRecord("pos", pos) || !recObj.GetRecord("angle", angle) || !recObj.GetRecord("scale", scale))
			throw gstd::wexception(L"Invalid event image geometry");

		restored[iObj] = new DxScriptSpriteObject2D();
		Sprite2D* sprite = restored[iObj]->GetSpritePointer();
		sprite->SetVertexCount(countVertex);
		if(!recObj.GetRecord("vertex", sprite->GetVertex(0), static_cast<DWORD>(countVertex * sizeof(VERTEX_TLX))))
			throw gstd::wexception(L"Invalid event image vertices");
		std::wstring pathTexture = PathProperty::GetModuleDirectory() + recObj.GetRecordAsStringW("texture");
		ref_count_ptr<Texture> texture = new Texture();
		if(!texture->CreateFromFile(pathTexture))throw gstd::wexception(L"Cannot restore event texture: " + pathTexture);
		sprite->SetTexture(texture);
		restored[iObj]->SetPosition(pos);
		restored[iObj]->SetAngle(angle);
		restored[iObj]->SetScale(scale);
	}
	for(int iObj = 0; iObj < countObj; ++iObj)
		obj_[listValidId[iObj]] = restored[iObj];
}
void EventScriptObjectManager::Write(gstd::RecordBuffer& record)
{
	int iObj = 0;
	std::vector<int> listValidId;
	for(iObj = 0 ; iObj < EventImage::INDEX_OLD_START && iObj < obj_.size() ; iObj++)
	{
		gstd::ref_count_ptr<DxScriptObjectBase>::unsync obj = obj_[iObj];
		if(obj == NULL)continue;

		listValidId.push_back(iObj);
	}
	if(listValidId.size() == 0)return;

	//有効なID数
	record.SetRecordAsInteger("count", CheckedCount(listValidId.size()));
	record.SetRecord("ids", listValidId.data(), static_cast<DWORD>(listValidId.size() * sizeof(int)));

	//オブジェクト
	for(iObj = 0 ; iObj < listValidId.size() ; iObj++)
	{
		int index = listValidId[iObj];
		gstd::ref_count_ptr<DxScriptSpriteObject2D>::unsync obj =
			gstd::ref_count_ptr<DxScriptSpriteObject2D>::unsync::DownCast(obj_[index]);
		if(obj == NULL)throw gstd::wexception(L"Invalid event sprite");
		Sprite2D* sprite = obj->GetSpritePointer();

		RecordBuffer recObj;
		recObj.SetRecordAsDouble("pri", obj->GetRenderPriority());
		gstd::ref_count_ptr<Texture> texture = sprite->GetTexture();
		if(texture == NULL)throw gstd::wexception(L"Missing event image texture");
		std::wstring pathTexture = texture->GetName();
		pathTexture = PathProperty::GetPathWithoutModuleDirectory(pathTexture);
		recObj.SetRecordAsStringW("texture", pathTexture);

		int countVertex = sprite->GetVertexCount();
		D3DXVECTOR3 pos = obj->GetPosition();
		D3DXVECTOR3 angle = obj->GetAngle();
		D3DXVECTOR3 scale = obj->GetScale();
		recObj.SetRecordAsInteger("countVertex", countVertex);
		VERTEX_TLX* pVertex = sprite->GetVertex(0);
		recObj.SetRecord("vertex", pVertex, countVertex * sizeof(VERTEX_TLX));
		recObj.SetRecord("pos", &pos, sizeof(D3DXVECTOR3));
		recObj.SetRecord("angle", &angle, sizeof(D3DXVECTOR3));
		recObj.SetRecord("scale", &scale, sizeof(D3DXVECTOR3));
		record.SetRecordAsRecordBuffer(StringUtility::Format("vertex%d", iObj), recObj);
	}

}

//EventImage
EventImage::EventImage()
{
	objManager_.resize(2);
	for(int iManager = 0 ; iManager < objManager_.size() ; iManager++)
	{
		EventScriptObjectManager* manager = new EventScriptObjectManager();
		manager->SetMaxObject(MAX_OBJECT);
		objManager_[iManager] = manager;
	}
	indexForeground_ = 0;
}
EventImage::~EventImage()
{
}
void EventImage::Render(int layer)
{
	GetObjectManager(layer)->RenderObject();
}
int EventImage::GetForegroundLayerIndex()
{
	return indexForeground_;
}
int EventImage::GetBackgroundLayerIndex()
{
	return 1-indexForeground_;
}
void EventImage::SwapForeBackLayerIndex()
{
	indexForeground_ = 1 - indexForeground_;
}
void EventImage::Read(gstd::RecordBuffer& record)
{
	//前景インデックス
	int foreground = record.GetRecordAsInteger("fore");
	if(foreground < 0 || foreground >= objManager_.size())throw gstd::wexception(L"Invalid event foreground layer");

	//オブジェクト管理
	for(int iManager = 0 ; iManager < objManager_.size() ; iManager++)
	{
		RecordBuffer recManager;
		std::string key = StringUtility::Format("manager%d", iManager);
		if(record.IsExists(key) && !record.GetRecordAsRecordBuffer(key, recManager))
			throw gstd::wexception(L"Invalid event image manager");
		objManager_[iManager]->Read(recManager);
	}
	indexForeground_ = foreground;
}
void EventImage::Write(gstd::RecordBuffer& record)
{
	//前景インデックス
	record.SetRecordAsInteger("fore", indexForeground_);

	//オブジェクト管理
	for(int iManager = 0 ; iManager < objManager_.size() ; iManager++)
	{
		RecordBuffer recManager;
		objManager_[iManager]->Write(recManager);

		record.SetRecordAsRecordBuffer(StringUtility::Format("manager%d", iManager), recManager);
	}
}

//EventKeyState
EventKeyState::EventKeyState(EventEngine* engine)
{
	engine_ = engine;
	bNextEnable_ = true;
}
EventKeyState::~EventKeyState()
{
}
void EventKeyState::Work()
{
	bNextEnable_ = true;
}
bool EventKeyState::IsNext()
{
	if(!bNextEnable_)return false;

	bool res = false;
	DirectInput* input = DirectInput::GetBase();

	gstd::ref_count_ptr<EventWindowManager> mngWindow = engine_->GetWindowManager();
	gstd::ref_count_ptr<DxWindowEvent> wndEvent = mngWindow->GetMouseCaptureLayer()->GetEvent();

	res |= (wndEvent != NULL && wndEvent->HasEventType(DxWindowEvent::TYPE_MOUSE_LEFT_CLICK));
	res |= (input->GetKeyState(DIK_Z) == KEY_PUSH);
	res |= (input->GetKeyState(DIK_RETURN) == KEY_PUSH);
	res |= (input->GetMouseMoveZ() < 0);

	return res;
}
bool EventKeyState::IsSkip()
{
	bool res = false;
	DirectInput* input = DirectInput::GetBase();
	res |= (input->GetKeyState(DIK_LCONTROL) == KEY_HOLD);
	return res;
}

//EventSound
EventSound::EventSound()
{
}
EventSound::~EventSound()
{
	if(playerBgm_ != NULL)playerBgm_->Delete();
	if(playerSe_ != NULL)playerSe_->Delete();
}
void EventSound::Play(int type, std::string path)
{
	DirectSoundManager* manager = DirectSoundManager::GetBase();
	gstd::ref_count_ptr<SoundPlayer> player =
		type == TYPE_BGM ? playerBgm_ : playerSe_;
	if(player != NULL)
	{
		if(type == TYPE_BGM)
		{
			player->SetFadeDelete(-10);
			playerBgm_ = NULL;
		}
		else
		{
			player->Stop();
			player->Delete();
			playerSe_ = NULL;
		}
	}

	std::wstring wPath = StringUtility::ConvertMultiToWide(path);
	player = manager->GetPlayer(wPath);
	if(player != NULL)
	{
		bool bLoop = type == TYPE_BGM;
		SoundPlayer::PlayStyle style;
		style.SetLoopEnable(bLoop);
		player->Play(style);
		if(type == TYPE_BGM)playerBgm_ = player;
		else playerSe_ = player;
	}
}
void EventSound::Delete(int type)
{
	gstd::ref_count_ptr<SoundPlayer> player =
		type == TYPE_BGM ? playerBgm_ : playerSe_;
	if(player != NULL)
	{
		if(type == TYPE_BGM)
		{
			player->SetFadeDelete(-20);
			playerBgm_ = NULL;
		}
		else
		{
			player->Stop();
			player->Delete();
			playerSe_ = NULL;
		}
	}
}
void EventSound::Read(gstd::RecordBuffer& record)
{
	if(!record.IsExists("path"))return;
	std::string path = record.GetRecordAsStringA("path");
	std::string dirModule = StringUtility::ConvertWideToMulti(PathProperty::GetModuleDirectory());
	path = dirModule + path;
	Play(TYPE_BGM, path);
}
void EventSound::Write(gstd::RecordBuffer& record)
{
	if(playerBgm_ == NULL)return;
	std::wstring path = playerBgm_->GetPath();
	path = PathProperty::GetPathWithoutModuleDirectory(path);

	std::string sPath = StringUtility::ConvertWideToMulti(path);
	record.SetRecordAsStringA("path", sPath);
}

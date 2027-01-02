#include "StgStageScriptInternal.hpp"
#include <array>

using namespace stage_script_detail;

/**********************************************************
//StgStageScriptManager
**********************************************************/
StgStageScriptManager::StgStageScriptManager(StgStageController* stageController)
{
	stageController_ = stageController;
	objManager_ = stageController_->GetMainObjectManager();
	idPlayerScript_ = ID_INVALID;
	idItemScript_ = ID_INVALID;
	idShotScript_ = ID_INVALID;
}
StgStageScriptManager::~StgStageScriptManager()
{

}

void StgStageScriptManager::SetError(std::wstring error)
{
	StgControlScriptManager::SetError(error);
	stageController_->GetSystemInformation()->SetError(error);
}
bool StgStageScriptManager::IsError()
{
	bool res = error_ != L"" || stageController_->GetSystemInformation()->IsError();
	return res;
}

ref_count_ptr<ManagedScript> StgStageScriptManager::Create(int type)
{
	ref_count_ptr<ManagedScript> res = NULL;
	switch(type)
	{
		case StgStageScript::TYPE_STAGE:
			res = new StgStageScript(stageController_);
			// System_PluralStage starts the work's actual main script synchronously.
			if(GetCurrentThreadId() == GetMainThreadID() && startingPlural_)
			{
				startingPlural_ = false;
				static_cast<StgStageScript*>(res.GetPointer())->controlsPlay_ = true;
			}
			break;
		case StgStageScript::TYPE_SYSTEM:
			res = new StgStageSystemScript(stageController_);
			break;
		case StgStageScript::TYPE_ITEM:
			res = new StgStageItemScript(stageController_);
			break;
		case StgStageScript::TYPE_SHOT:
			res = new StgStageShotScript(stageController_);
			break;
		case StgStageScript::TYPE_PLAYER:
			res = new StgStagePlayerScript(stageController_);
			break;

	}

	if(res != NULL)
	{
		res->SetScriptManager(stageController_->GetScriptManagerP());
	}

	return res;
}
ref_count_ptr<ManagedScript> StgStageScriptManager::GetItemScript()
{
	ref_count_ptr<ManagedScript> res = NULL;
	if(idItemScript_ != StgControlScriptManager::ID_INVALID)
	{
		res = GetScript(idItemScript_);
	}
	return res;
}
ref_count_ptr<ManagedScript> StgStageScriptManager::GetShotScript()
{
	ref_count_ptr<ManagedScript> res = NULL;
	if(idShotScript_ != StgControlScriptManager::ID_INVALID)
	{
		res = GetScript(idShotScript_);
	}
	return res;
}


/**********************************************************
//StgStageScriptObjectManager
**********************************************************/
StgStageScriptObjectManager::StgStageScriptObjectManager(StgStageController* stageController)
{
	stageController_ = stageController;
	SetMaxObject(256 * 256);

	idObjPleyer_ = DxScript::ID_INVALID;
}
StgStageScriptObjectManager::~StgStageScriptObjectManager()
{
	if(idObjPleyer_ != DxScript::ID_INVALID)
	{
		ref_count_ptr<StgPlayerObject>::unsync obj = ref_count_ptr<StgPlayerObject>::unsync::DownCast(GetObject(idObjPleyer_));
		if(obj != NULL)
			obj->Clear();
	}
}
void StgStageScriptObjectManager::DeleteObject(int id)
{
	if(id == attackScene_)
	{
		attackScene_ = DxScript::ID_INVALID;
		if(auto* scene = dynamic_cast<StgEnemyBossSceneObject*>(GetObjectPointer(id)))scene->AbortAttack();
	}
	DxScriptObjectManager::DeleteObject(id);
}
void StgStageScriptObjectManager::RenderObject()
{
/*
	if(invalidPriMin_ < 0 && invalidPriMax_ < 0) 
	{
		RenderObject(0, objRender_.size());
	}
	else
	{
		RenderObject(0, invalidPriMin_);
		RenderObject(invalidPriMax_ + 1, objRender_.size());
	}
*/
}

void StgStageScriptObjectManager::RenderObject(int priMin, int priMax)
{
/*
	std::list<gstd::ref_count_ptr<DxScriptObjectBase>::unsync >::iterator itr;
	for(itr = listActiveObject_.begin() ; itr != listActiveObject_.end() ; itr++)
	{
		gstd::ref_count_ptr<DxScriptObjectBase>::unsync obj = (*itr);
		if(obj == NULL || obj->IsDeleted())continue;
		if(!obj->IsVisible())continue;
		AddRenderObject(obj);
	}

	DirectGraphics* graphics = DirectGraphics::GetBase();
	gstd::ref_count_ptr<DxCamera> camera3D = graphics->GetCamera();
	gstd::ref_count_ptr<DxCamera2D> camera2D = graphics->GetCamera2D();

	ref_count_ptr<StgStageInformation> stageInfo = stageController_->GetStageInformation();
	RECT rcStgFrame = stageInfo->GetStgFrameRect();
	int stgWidth = rcStgFrame.right - rcStgFrame.left;
	int stgHeight = rcStgFrame.bottom - rcStgFrame.top;
	POINT stgCenter = {rcStgFrame.left + stgWidth / 2, rcStgFrame.top + stgHeight / 2};
	int priMinStgFrame = stageInfo->GetStgFrameMinPriority();
	int priMaxStgFrame = stageInfo->GetStgFrameMaxPriority();
	int priShot = stageInfo->GetShotObjectPriority();
	int priItem = stageInfo->GetItemObjectPriority();
	int priCamera = stageInfo->GetCameraFocusPermitPriority();

	double focusRatio = camera2D->GetRatio();
	D3DXVECTOR2 orgFocusPos = camera2D->GetFocusPosition();
	D3DXVECTOR2 focusPos = orgFocusPos;
	focusPos.x -= stgWidth / 2;
	focusPos.y -= stgHeight / 2;

	//フォグ設定
	graphics->SetVertexFog(bFogEnable_, fogColor_, fogStart_, fogEnd_);

	//描画開始前リセット
	camera2D->SetEnable(false);
	camera2D->Reset();
	graphics->ResetViewPort();	

	bool bClearZBufferFor2DCoordinate = false;
	bool bRunMinStgFrame = false;
	bool bRunMaxStgFrame = false;
	for(int iPri = priMin ; iPri <= priMax ; iPri++)
	{
		if(iPri >= objRender_.size())break;

		if(iPri >= priMinStgFrame && !bRunMinStgFrame)
		{
			//STGフレーム開始
			graphics->ClearRenderTarget(rcStgFrame);
			camera2D->SetEnable(true);
			camera2D->SetRatio(focusRatio);
			camera2D->SetClip(rcStgFrame);
			camera2D->SetFocus(stgCenter.x + focusPos.x, stgCenter.y + focusPos.y);
			camera3D->SetProjectionMatrix(rcStgFrame.right - rcStgFrame.left, rcStgFrame.bottom - rcStgFrame.top, 10, 2000);
			camera3D->UpdateDeviceProjectionMatrix();

			graphics->SetViewPort(rcStgFrame.left, rcStgFrame.top, stgWidth, stgHeight);

			bRunMinStgFrame = true;
			bClearZBufferFor2DCoordinate = false;
		}
		if(iPri == priShot)
		{
			//弾描画
			stageController_->GetShotManager()->Render();
		}
		if(iPri == priItem)
		{
			//アイテム描画
			stageController_->GetItemManager()->Render();
		}

		std::list<gstd::ref_count_ptr<DxScriptObjectBase>::unsync >::iterator itr;
		for(itr = objRender_[iPri].begin() ; itr != objRender_[iPri].end() ; itr++)
		{
			if(!bClearZBufferFor2DCoordinate)
			{
				DxScriptMeshObject* objMesh = dynamic_cast<DxScriptMeshObject*>((*itr).GetPointer());
				if(objMesh != NULL)
				{
					gstd::ref_count_ptr<DxMesh>& mesh = objMesh->GetMesh();
					if(mesh != NULL && mesh->IsCoordinate2D())
					{
						graphics->GetDevice()->Clear(0, NULL, D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0,0,0), 1.0,0);
						bClearZBufferFor2DCoordinate = true;
					}
				}
			}
			(*itr)->Render();
		}
		objRender_[iPri].clear();

		if(iPri == priCamera)
		{
			camera2D->SetFocus(stgCenter.x, stgCenter.y);
			camera2D->SetRatio(1);
		}
		if(iPri >= priMaxStgFrame && !bRunMaxStgFrame)
		{
			//STGフレーム終了
			camera2D->SetEnable(false);
			camera2D->Reset();
			graphics->ResetViewPort();

			bRunMaxStgFrame = true;
			bClearZBufferFor2DCoordinate = false;
		}
	}
	camera2D->SetFocus(orgFocusPos);
	camera2D->SetRatio(focusRatio);
*/
}
int StgStageScriptObjectManager::CreatePlayerObject()
{
	//自機オブジェクト生成
	ref_count_ptr<StgPlayerObject>::unsync objPlayer = new StgPlayerObject(stageController_);
	idObjPleyer_ = AddObject(objPlayer);
	return idObjPleyer_;
}


/**********************************************************
//StgStageScript
**********************************************************/
function const stgFunction[] =  
{
	//STG共通関数：共通データ
	{"SaveCommonDataAreaToReplayFile", StgStageScript::Func_SaveCommonDataAreaToReplayFile, 1},
	{"LoadCommonDataAreaFromReplayFile", StgStageScript::Func_LoadCommonDataAreaFromReplayFile, 1},

	//STG共通関数：システム関連
	{"GetMainStgScriptPath", StgStageScript::Func_GetMainStgScriptPath, 0},
	{"GetMainStgScriptDirectory", StgStageScript::Func_GetMainStgScriptDirectory, 0},
	{"SetStgFrame", StgStageScript::Func_SetStgFrame, 6},
	{"SetItemRenderPriorityI", StgStageScript::Func_SetItemRenderPriorityI, 1},
	{"SetShotRenderPriorityI", StgStageScript::Func_SetShotRenderPriorityI, 1},
	{"GetStgFrameRenderPriorityMinI", StgStageScript::Func_GetStgFrameRenderPriorityMinI, 0},
	{"GetStgFrameRenderPriorityMaxI", StgStageScript::Func_GetStgFrameRenderPriorityMaxI, 0},
	{"GetItemRenderPriorityI", StgStageScript::Func_GetItemRenderPriorityI, 0},
	{"GetShotRenderPriorityI", StgStageScript::Func_GetShotRenderPriorityI, 0},
	{"GetPlayerRenderPriorityI", StgStageScript::Func_GetPlayerRenderPriorityI, 0},
	{"GetCameraFocusPermitPriorityI", StgStageScript::Func_GetCameraFocusPermitPriorityI, 0},
	{"CloseStgScene", StgStageScript::Func_CloseStgScene, 0},
	{"GetReplayFps", StgStageScript::Func_GetReplayFps, 0},

	//STG共通関数：自機
	{"GetPlayerObjectID", StgStageScript::Func_GetPlayerObjectID, 0},
	{"SetPlayerSpeed", StgStageScript::Func_SetPlayerSpeed, 2},
	{"SetPlayerClip", StgStageScript::Func_SetPlayerClip, 4},
	{"SetPlayerLife", StgStageScript::Func_SetPlayerLife, 1},
	{"SetPlayerSpell", StgStageScript::Func_SetPlayerSpell, 1},
	{"SetPlayerPower", StgStageScript::Func_SetPlayerPower, 1},
	{"SetPlayerInvincibilityFrame", StgStageScript::Func_SetPlayerInvincibilityFrame, 1},
	{"SetPlayerDownStateFrame", StgStageScript::Func_SetPlayerDownStateFrame, 1},
	{"SetPlayerRebirthFrame", StgStageScript::Func_SetPlayerRebirthFrame, 1},
	{"SetPlayerRebirthLossFrame", StgStageScript::Func_SetPlayerRebirthLossFrame, 1},
	{"SetPlayerAutoItemCollectLine", StgStageScript::Func_SetPlayerAutoItemCollectLine, 1},
	{"SetForbidPlayerShot", StgStageScript::Func_SetForbidPlayerShot, 1},
	{"SetForbidPlayerSpell", StgStageScript::Func_SetForbidPlayerSpell, 1},
	{"GetPlayerX", StgStageScript::Func_GetPlayerX, 0},
	{"GetPlayerY", StgStageScript::Func_GetPlayerY, 0},
	{"GetPlayerState", StgStageScript::Func_GetPlayerState, 0},
	{"GetPlayerSpeed", StgStageScript::Func_GetPlayerSpeed, 0},
	{"GetPlayerClip", StgStageScript::Func_GetPlayerClip, 0},
	{"GetPlayerLife", StgStageScript::Func_GetPlayerLife, 0},
	{"GetPlayerSpell", StgStageScript::Func_GetPlayerSpell, 0},
	{"GetPlayerPower", StgStageScript::Func_GetPlayerPower, 0},
	{"GetPlayerInvincibilityFrame", StgStageScript::Func_GetPlayerInvincibilityFrame, 0},
	{"GetPlayerDownStateFrame", StgStageScript::Func_GetPlayerDownStateFrame, 0},
	{"GetPlayerRebirthFrame", StgStageScript::Func_GetPlayerRebirthFrame, 0},
	{"GetAngleToPlayer", StgStageScript::Func_GetAngleToPlayer, 1},
	{"IsPermitPlayerShot", StgStageScript::Func_IsPermitPlayerShot, 0},
	{"IsPermitPlayerSpell", StgStageScript::Func_IsPermitPlayerSpell, 0},
	{"IsPlayerLastSpellWait", StgStageScript::Func_IsPlayerLastSpellWait, 0},
	{"IsPlayerSpellActive", StgStageScript::Func_IsPlayerSpellActive, 0},
	{"GetPlayerScriptID", StgStageScript::Func_GetPlayerScriptID, 0},

	//STG共通関数：敵
	{"GetEnemyBossSceneObjectID", StgStageScript::Func_GetEnemyBossSceneObjectID, 0},
	{"GetEnemyBossObjectID", StgStageScript::Func_GetEnemyBossObjectID, 0},
	{"GetAllEnemyID", StgStageScript::Func_GetAllEnemyID, 0},
	{"GetIntersectionRegistedEnemyID", StgStageScript::Func_GetIntersectionRegistedEnemyID, 0},
	{"GetAllEnemyIntersectionPosition", StgStageScript::Func_GetAllEnemyIntersectionPosition, 0},
	{"GetEnemyIntersectionPosition", StgStageScript::Func_GetEnemyIntersectionPosition, 3},
	{"GetEnemyIntersectionPositionByIdA1", StgStageScript::Func_GetEnemyIntersectionPositionByIdA1, 1},
	{"GetEnemyIntersectionPositionByIdA2", StgStageScript::Func_GetEnemyIntersectionPositionByIdA2, 3},
	{"LoadEnemyShotData", StgStageScript::Func_LoadEnemyShotData, 1},
	{"ReloadEnemyShotData", StgStageScript::Func_ReloadEnemyShotData, 1},

	//STG共通関数：弾
	{"DeleteShotAll", StgStageScript::Func_DeleteShotAll, 2},
	{"DeleteShotInCircle", StgStageScript::Func_DeleteShotInCircle, 5},
	{"CreateShotA1", StgStageScript::Func_CreateShotA1, 6},
	{"CreateShotA2", StgStageScript::Func_CreateShotA2, 8},
	{"CreateShotOA1", StgStageScript::Func_CreateShotOA1, 5},
	{"CreateShotB1", StgStageScript::Func_CreateShotB1, 6},
	{"CreateShotB2", StgStageScript::Func_CreateShotB2, 10},
	{"CreateShotOB1", StgStageScript::Func_CreateShotOB1, 5},
	{"CreateLooseLaserA1", StgStageScript::Func_CreateLooseLaserA1, 8},
	{"CreateStraightLaserA1", StgStageScript::Func_CreateStraightLaserA1, 8},
	{"CreateCurveLaserA1", StgStageScript::Func_CreateCurveLaserA1, 8},
	//{"StgStraightLaserA1", StgStageScript::Func_CreateStraightLaserA1, 8},
	{"SetShotIntersectionCircle", StgStageScript::Func_SetShotIntersectionCircle, 3},
	{"SetShotIntersectionLine", StgStageScript::Func_SetShotIntersectionLine, 5},
	{"GetShotIdInCircleA1", StgStageScript::Func_GetShotIdInCircleA1, 3},
	{"GetShotIdInCircleA2", StgStageScript::Func_GetShotIdInCircleA2, 4},
	{"GetShotCount", StgStageScript::Func_GetShotCount, 1},
	{"SetShotAutoDeleteClip", StgStageScript::Func_SetShotAutoDeleteClip, 4},
	{"GetShotDataInfoA1", StgStageScript::Func_GetShotDataInfoA1, 3},
	{"StartShotScript", StgStageScript::Func_StartShotScript, 1},

	//STG共通関数：アイテム
	{"CreateItemA1", StgStageScript::Func_CreateItemA1, 4},
	{"CreateItemA2", StgStageScript::Func_CreateItemA2, 6},
	{"CreateItemU1", StgStageScript::Func_CreateItemU1, 4},
	{"CreateItemU2", StgStageScript::Func_CreateItemU2, 6},
	{"CreateItemScore", StgStageScript::Func_CreateItemScore, 3},
	{"CollectAllItems", StgStageScript::Func_CollectAllItems, 0},
	{"CollectItemsByType", StgStageScript::Func_CollectItemsByType, 1},
	{"CollectItemsInCircle", StgStageScript::Func_CollectItemsInCircle, 3},
	{"CancelCollectItems", StgStageScript::Func_CancelCollectItems, 0},
	{"StartItemScript", StgStageScript::Func_StartItemScript, 1},
	{"SetDefaultBonusItemEnable", StgStageScript::Func_SetDefaultBonusItemEnable, 1},
	{"LoadItemData", StgStageScript::Func_LoadItemData, 1},
	{"ReloadItemData", StgStageScript::Func_ReloadItemData, 1},

	//STG共通関数：その他
	{"StartSlow", StgStageScript::Func_StartSlow, 2},
	{"StopSlow", StgStageScript::Func_StopSlow, 1},
	{"IsIntersected_Line_Circle", StgStageScript::Func_IsIntersected_Line_Circle, 8},
	{"IsIntersected_Obj_Obj", StgStageScript::Func_IsIntersected_Obj_Obj, 2},

	//STG共通関数：移動オブジェクト操作
	{"ObjMove_SetX", StgStageScript::Func_ObjMove_SetX, 2},
	{"ObjMove_SetY", StgStageScript::Func_ObjMove_SetY, 2},
	{"ObjMove_SetPosition", StgStageScript::Func_ObjMove_SetPosition, 3},
	{"ObjMove_SetSpeed", StgStageScript::Func_ObjMove_SetSpeed, 2},
	{"ObjMove_SetAngle", StgStageScript::Func_ObjMove_SetAngle, 2},
	{"ObjMove_SetAcceleration", StgStageScript::Func_ObjMove_SetAcceleration, 2},
	{"ObjMove_SetMaxSpeed", StgStageScript::Func_ObjMove_SetMaxSpeed, 2},
	{"ObjMove_SetAngularVelocity", StgStageScript::Func_ObjMove_SetAngularVelocity, 2},
	{"ObjMove_SetDestAtSpeed", StgStageScript::Func_ObjMove_SetDestAtSpeed, 4},
	{"ObjMove_SetDestAtFrame", StgStageScript::Func_ObjMove_SetDestAtFrame, 4},
	{"ObjMove_SetDestAtWeight", StgStageScript::Func_ObjMove_SetDestAtWeight, 5},
	{"ObjMove_AddPatternA1", StgStageScript::Func_ObjMove_AddPatternA1, 4},
	{"ObjMove_AddPatternA2", StgStageScript::Func_ObjMove_AddPatternA2, 7},
	{"ObjMove_AddPatternA3", StgStageScript::Func_ObjMove_AddPatternA3, 8},
	{"ObjMove_AddPatternA4", StgStageScript::Func_ObjMove_AddPatternA4, 9},
	{"ObjMove_AddPatternB1", StgStageScript::Func_ObjMove_AddPatternB1, 4},
	{"ObjMove_AddPatternB2", StgStageScript::Func_ObjMove_AddPatternB2, 8},
	{"ObjMove_AddPatternB3", StgStageScript::Func_ObjMove_AddPatternB3, 9},
	{"ObjMove_GetX", StgStageScript::Func_ObjMove_GetX, 1},
	{"ObjMove_GetY", StgStageScript::Func_ObjMove_GetY, 1},
	{"ObjMove_GetSpeed", StgStageScript::Func_ObjMove_GetSpeed, 1},
	{"ObjMove_GetAngle", StgStageScript::Func_ObjMove_GetAngle, 1},

	//STG共通関数：敵オブジェクト操作
	{"ObjEnemy_Create", StgStageScript::Func_ObjEnemy_Create, 1},
	{"ObjEnemy_Regist", StgStageScript::Func_ObjEnemy_Regist, 1},
	{"ObjEnemy_GetInfo", StgStageScript::Func_ObjEnemy_GetInfo, 2},
	{"ObjEnemy_SetLife", StgStageScript::Func_ObjEnemy_SetLife, 2},
	{"ObjEnemy_AddLife", StgStageScript::Func_ObjEnemy_AddLife, 2},
	{"ObjEnemy_SetDamageRate", StgStageScript::Func_ObjEnemy_SetDamageRate, 3},
	{"ObjEnemy_AddIntersectionCircleA", StgStageScript::Func_ObjEnemy_AddIntersectionCircleA, 4},
	{"ObjEnemy_SetIntersectionCircleToShot", StgStageScript::Func_ObjEnemy_SetIntersectionCircleToShot, 4},
	{"ObjEnemy_SetIntersectionCircleToPlayer", StgStageScript::Func_ObjEnemy_SetIntersectionCircleToPlayer, 4},

	//STG共通関数：敵ボスシーンオブジェクト操作
	{"ObjEnemyBossScene_Create", StgStageScript::Func_ObjEnemyBossScene_Create, 0},
	{"ObjEnemyBossScene_Regist", StgStageScript::Func_ObjEnemyBossScene_Regist, 1},
	{"ObjEnemyBossScene_Add", StgStageScript::Func_ObjEnemyBossScene_Add, 3},
	{"ObjEnemyBossScene_LoadInThread", StgStageScript::Func_ObjEnemyBossScene_LoadInThread, 1},
	{"ObjEnemyBossScene_GetInfo", StgStageScript::Func_ObjEnemyBossScene_GetInfo, 2},
	{"ObjEnemyBossScene_SetSpellTimer", StgStageScript::Func_ObjEnemyBossScene_SetSpellTimer, 2},
	{"ObjEnemyBossScene_StartSpell", StgStageScript::Func_ObjEnemyBossScene_StartSpell, 1},

	//STG共通関数：弾オブジェクト操作
	{"ObjShot_Create", StgStageScript::Func_ObjShot_Create, 1},
	{"ObjShot_Regist", StgStageScript::Func_ObjShot_Regist, 1},
	{"ObjShot_SetAutoDelete", StgStageScript::Func_ObjShot_SetAutoDelete, 2},
	{"ObjShot_FadeDelete", StgStageScript::Func_ObjShot_FadeDelete, 1},
	{"ObjShot_SetDeleteFrame", StgStageScript::Func_ObjShot_SetDeleteFrame, 2},
	{"ObjShot_SetDelay", StgStageScript::Func_ObjShot_SetDelay, 2},
	{"ObjShot_SetSpellResist", StgStageScript::Func_ObjShot_SetSpellResist, 2},
	{"ObjShot_SetGraphic", StgStageScript::Func_ObjShot_SetGraphic, 2},
	{"ObjShot_SetSourceBlendType", StgStageScript::Func_ObjShot_SetSourceBlendType, 2},
	{"ObjShot_SetDamage", StgStageScript::Func_ObjShot_SetDamage, 2},
	{"ObjShot_SetPenetration", StgStageScript::Func_ObjShot_SetPenetration, 2},
	{"ObjShot_SetEraseShot", StgStageScript::Func_ObjShot_SetEraseShot, 2},
	{"ObjShot_SetSpellFactor", StgStageScript::Func_ObjShot_SetSpellFactor, 2},
	{"ObjShot_ToItem", StgStageScript::Func_ObjShot_ToItem, 1},
	{"ObjShot_AddShotA1", StgStageScript::Func_ObjShot_AddShotA1, 3},
	{"ObjShot_AddShotA2", StgStageScript::Func_ObjShot_AddShotA2, 5},
	{"ObjShot_SetIntersectionCircleA1", StgStageScript::Func_ObjShot_SetIntersectionCircleA1, 2},
	{"ObjShot_SetIntersectionCircleA2", StgStageScript::Func_ObjShot_SetIntersectionCircleA2, 4},
	{"ObjShot_SetIntersectionLine", StgStageScript::Func_ObjShot_SetIntersectionLine, 6},
	{"ObjShot_SetIntersectionEnable", StgStageScript::Func_ObjShot_SetIntersectionEnable, 2},
	{"ObjShot_SetItemChange", StgStageScript::Func_ObjShot_SetItemChange, 2},
	{"ObjShot_GetDelay", StgStageScript::Func_ObjShot_GetDelay, 1},
	{"ObjShot_GetDamage", StgStageScript::Func_ObjShot_GetDamage, 1},
	{"ObjShot_GetPenetration", StgStageScript::Func_ObjShot_GetPenetration, 1},
	{"ObjShot_IsSpellResist", StgStageScript::Func_ObjShot_IsSpellResist, 1},
	{"ObjShot_GetImageID", StgStageScript::Func_ObjShot_GetImageID, 1},

	{"ObjLaser_SetLength", StgStageScript::Func_ObjLaser_SetLength, 2},
	{"ObjLaser_SetRenderWidth", StgStageScript::Func_ObjLaser_SetRenderWidth, 2},
	{"ObjLaser_SetIntersectionWidth", StgStageScript::Func_ObjLaser_SetIntersectionWidth, 2},
	{"ObjLaser_SetInvalidLength", StgStageScript::Func_ObjLaser_SetInvalidLength, 3},
	{"ObjLaser_SetGrazeInvalidFrame", StgStageScript::Func_ObjLaser_SetGrazeInvalidFrame, 2},
	{"ObjLaser_SetItemDistance", StgStageScript::Func_ObjLaser_SetItemDistance, 2},
	{"ObjLaser_GetLength", StgStageScript::Func_ObjLaser_GetLength, 1},
	{"ObjLaser_GetRenderWidth", StgStageScript::Func_ObjLaser_GetRenderWidth, 1},
	{"ObjLaser_GetIntersectionWidth", StgStageScript::Func_ObjLaser_GetIntersectionWidth, 1},
	{"ObjStLaser_SetAngle", StgStageScript::Func_ObjStLaser_SetAngle, 2},
	{"ObjStLaser_GetAngle", StgStageScript::Func_ObjStLaser_GetAngle, 1},
	{"ObjStLaser_SetSource", StgStageScript::Func_ObjStLaser_SetSource, 2},
	{"ObjCrLaser_SetTipDecrement", StgStageScript::Func_ObjCrLaser_SetTipDecrement, 2},

	//STG共通関数：アイテムオブジェクト操作
	{"ObjItem_Create", StgStageScript::Func_ObjItem_Create, 1},
	{"ObjItem_Regist", StgStageScript::Func_ObjItem_Regist, 1},
	{"ObjItem_SetItemID", StgStageScript::Func_ObjItem_SetItemID, 2},
	{"ObjItem_SetRenderScoreEnable", StgStageScript::Func_ObjItem_SetRenderScoreEnable, 2},
	{"ObjItem_SetAutoCollectEnable", StgStageScript::Func_ObjItem_SetAutoCollectEnable, 2},
	{"ObjItem_SetDefinedMovePatternA1", StgStageScript::Func_ObjItem_SetDefinedMovePatternA1, 2},
	{"ObjItem_GetInfo", StgStageScript::Func_ObjItem_GetInfo, 2},

	//STG共通関数：自機オブジェクト操作
	{"ObjPlayer_AddIntersectionCircleA1", StgStageScript::Func_ObjPlayer_AddIntersectionCircleA1, 5},
	{"ObjPlayer_AddIntersectionCircleA2", StgStageScript::Func_ObjPlayer_AddIntersectionCircleA2, 4},
	{"ObjPlayer_ClearIntersection", StgStageScript::Func_ObjPlayer_ClearIntersection, 1},

	//STG共通関数：当たり判定オブジェクト操作
	{"ObjCol_IsIntersected", StgStageScript::Func_ObjCol_IsIntersected, 1},
	{"ObjCol_GetListOfIntersectedEnemyID", StgStageScript::Func_ObjCol_GetListOfIntersectedEnemyID, 1},
	{"ObjCol_GetIntersectedCount", StgStageScript::Func_ObjCol_GetIntersectedCount, 1},

	//定数
	{"SCREEN_WIDTH", constant<640>::func, 0},
	{"SCREEN_HEIGHT", constant<480>::func, 0},
	{"TYPE_ALL", constant<StgStageScript::TYPE_ALL>::func, 0},
	{"TYPE_SHOT", constant<StgStageScript::TYPE_SHOT>::func, 0},
	{"TYPE_CHILD", constant<StgStageScript::TYPE_CHILD>::func, 0},
	{"TYPE_IMMEDIATE", constant<StgStageScript::TYPE_IMMEDIATE>::func, 0},
	{"TYPE_FADE", constant<StgStageScript::TYPE_FADE>::func, 0},
	{"TYPE_ITEM", constant<StgStageScript::TYPE_ITEM>::func, 0},

	{"STATE_NORMAL", constant<StgPlayerObject::STATE_NORMAL>::func, 0},
	{"STATE_HIT", constant<StgPlayerObject::STATE_HIT>::func, 0},
	{"STATE_DOWN", constant<StgPlayerObject::STATE_DOWN>::func, 0},
	{"STATE_END", constant<StgPlayerObject::STATE_END>::func, 0},

	{"ITEM_1UP", constant<StgItemObject::ITEM_1UP>::func, 0},
	{"ITEM_1UP_S", constant<StgItemObject::ITEM_1UP_S>::func, 0},
	{"ITEM_SPELL", constant<StgItemObject::ITEM_SPELL>::func, 0},
	{"ITEM_SPELL_S", constant<StgItemObject::ITEM_SPELL_S>::func, 0},
	{"ITEM_POWER", constant<StgItemObject::ITEM_POWER>::func, 0},
	{"ITEM_POWER_S", constant<StgItemObject::ITEM_POWER_S>::func, 0},
	{"ITEM_POINT", constant<StgItemObject::ITEM_POINT>::func, 0},
	{"ITEM_POINT_S", constant<StgItemObject::ITEM_POINT_S>::func, 0},
	{"ITEM_USER", constant<StgItemObject::ITEM_USER>::func, 0},

	{"ITEM_MOVE_DOWN", constant<StgMovePattern_Item::MOVE_DOWN>::func, 0},
	{"ITEM_MOVE_TOPLAYER", constant<StgMovePattern_Item::MOVE_TOPLAYER>::func, 0},

	{"OBJ_PLAYER", constant<StgStageScript::OBJ_PLAYER>::func, 0},
	{"OBJ_SPELL_MANAGE", constant<StgStageScript::OBJ_SPELL_MANAGE>::func, 0},
	{"OBJ_SPELL", constant<StgStageScript::OBJ_SPELL>::func, 0},
	{"OBJ_ENEMY", constant<StgStageScript::OBJ_ENEMY>::func, 0},
	{"OBJ_ENEMY_BOSS", constant<StgStageScript::OBJ_ENEMY_BOSS>::func, 0},
	{"OBJ_ENEMY_BOSS_SCENE", constant<StgStageScript::OBJ_ENEMY_BOSS_SCENE>::func, 0},
	{"OBJ_SHOT", constant<StgStageScript::OBJ_SHOT>::func, 0},
	{"OBJ_LOOSE_LASER", constant<StgStageScript::OBJ_LOOSE_LASER>::func, 0},
	{"OBJ_STRAIGHT_LASER", constant<StgStageScript::OBJ_STRAIGHT_LASER>::func, 0},
	{"OBJ_CURVE_LASER", constant<StgStageScript::OBJ_CURVE_LASER>::func, 0},
	{"OBJ_ITEM", constant<StgStageScript::OBJ_ITEM>::func, 0},

	{"INFO_LIFE", constant<StgStageScript::INFO_LIFE>::func, 0},
	{"INFO_DAMAGE_RATE_SHOT", constant<StgStageScript::INFO_DAMAGE_RATE_SHOT>::func, 0},
	{"INFO_DAMAGE_RATE_SPELL", constant<StgStageScript::INFO_DAMAGE_RATE_SPELL>::func, 0},
	{"INFO_SHOT_HIT_COUNT", constant<StgStageScript::INFO_SHOT_HIT_COUNT>::func, 0},
	{"INFO_TIMER", constant<StgStageScript::INFO_TIMER>::func, 0},
	{"INFO_TIMERF", constant<StgStageScript::INFO_TIMERF>::func, 0},
	{"INFO_ORGTIMERF", constant<StgStageScript::INFO_ORGTIMERF>::func, 0},
	{"INFO_IS_SPELL", constant<StgStageScript::INFO_IS_SPELL>::func, 0},
	{"INFO_IS_LAST_SPELL", constant<StgStageScript::INFO_IS_LAST_SPELL>::func, 0},
	{"INFO_IS_DURABLE_SPELL", constant<StgStageScript::INFO_IS_DURABLE_SPELL>::func, 0},
	{"INFO_SPELL_SCORE", constant<StgStageScript::INFO_SPELL_SCORE>::func, 0},
	{"INFO_REMAIN_STEP_COUNT", constant<StgStageScript::INFO_REMAIN_STEP_COUNT>::func, 0},
	{"INFO_ACTIVE_STEP_LIFE_COUNT", constant<StgStageScript::INFO_ACTIVE_STEP_LIFE_COUNT>::func, 0},
	{"INFO_ACTIVE_STEP_TOTAL_MAX_LIFE", constant<StgStageScript::INFO_ACTIVE_STEP_TOTAL_MAX_LIFE>::func, 0},
	{"INFO_ACTIVE_STEP_TOTAL_LIFE", constant<StgStageScript::INFO_ACTIVE_STEP_TOTAL_LIFE>::func, 0},
	{"INFO_ACTIVE_STEP_LIFE_RATE_LIST", constant<StgStageScript::INFO_ACTIVE_STEP_LIFE_RATE_LIST>::func, 0},
	{"INFO_IS_LAST_STEP", constant<StgStageScript::INFO_IS_LAST_STEP>::func, 0},
	{"INFO_PLAYER_SHOOTDOWN_COUNT", constant<StgStageScript::INFO_PLAYER_SHOOTDOWN_COUNT>::func, 0},
	{"INFO_PLAYER_SPELL_COUNT", constant<StgStageScript::INFO_PLAYER_SPELL_COUNT>::func, 0},
	{"INFO_CURRENT_LIFE", constant<StgStageScript::INFO_CURRENT_LIFE>::func, 0},
	{"INFO_CURRENT_LIFE_MAX", constant<StgStageScript::INFO_CURRENT_LIFE_MAX>::func, 0},

	{"INFO_ITEM_SCORE", constant<StgStageScript::INFO_ITEM_SCORE>::func, 0},

	{"INFO_RECT", constant<StgStageScript::INFO_RECT>::func, 0},
	{"INFO_DELAY_COLOR", constant<StgStageScript::INFO_DELAY_COLOR>::func, 0},
	{"INFO_BLEND", constant<StgStageScript::INFO_BLEND>::func, 0},
	{"INFO_COLLISION", constant<StgStageScript::INFO_COLLISION>::func, 0},
	{"INFO_COLLISION_LIST", constant<StgStageScript::INFO_COLLISION_LIST>::func, 0},

	{"EV_REQUEST_LIFE", constant<StgStageScript::EV_REQUEST_LIFE>::func, 0},
	{"EV_REQUEST_TIMER", constant<StgStageScript::EV_REQUEST_TIMER>::func, 0},
	{"EV_REQUEST_IS_SPELL", constant<StgStageScript::EV_REQUEST_IS_SPELL>::func, 0},
	{"EV_REQUEST_IS_LAST_SPELL", constant<StgStageScript::EV_REQUEST_IS_LAST_SPELL>::func, 0},
	{"EV_REQUEST_IS_DURABLE_SPELL", constant<StgStageScript::EV_REQUEST_IS_DURABLE_SPELL>::func, 0},
	{"EV_REQUEST_SPELL_SCORE", constant<StgStageScript::EV_REQUEST_SPELL_SCORE>::func, 0},
	{"EV_REQUEST_REPLAY_TARGET_COMMON_AREA", constant<StgStageScript::EV_REQUEST_REPLAY_TARGET_COMMON_AREA>::func, 0},

	{"EV_TIMEOUT", constant<StgStageScript::EV_TIMEOUT>::func, 0},
	{"EV_START_BOSS_SPELL", constant<StgStageScript::EV_START_BOSS_SPELL>::func, 0},
	{"EV_GAIN_SPELL", constant<StgStageScript::EV_GAIN_SPELL>::func, 0},
	{"EV_START_BOSS_STEP", constant<StgStageScript::EV_START_BOSS_STEP>::func, 0},
	{"EV_END_BOSS_STEP", constant<StgStageScript::EV_END_BOSS_STEP>::func, 0},

	{"EV_PLAYER_SHOOTDOWN", constant<StgStageScript::EV_PLAYER_SHOOTDOWN>::func, 0},
	{"EV_PLAYER_SPELL", constant<StgStageScript::EV_PLAYER_SPELL>::func, 0},
	{"EV_PLAYER_REBIRTH", constant<StgStageScript::EV_PLAYER_REBIRTH>::func, 0},

	{"EV_PAUSE_ENTER", constant<StgStageScript::EV_PAUSE_ENTER>::func, 0},
	{"EV_PAUSE_LEAVE", constant<StgStageScript::EV_PAUSE_LEAVE>::func, 0},

	{"TARGET_ALL", constant<StgStageScript::TARGET_ALL>::func, 0},
	{"TARGET_ENEMY", constant<StgStageScript::TARGET_ENEMY>::func, 0},
	{"TARGET_PLAYER", constant<StgStageScript::TARGET_PLAYER>::func, 0},

	{"NO_CHANGE", constant<StgMovePattern::NO_CHANGE>::func, 0},
};
static constexpr std::array<gstd::function, 1> qualifiedStage = {{
	{"Move::SetVelocity", StgStageScript::Func_Move_SetVelocity, 3},
}};

static constexpr std::array<gstd::function, 6> qualifiedAttack = {{
	{"Attack::EnableEndEvent", StgStageScript::Func_EnableEndEvent, 0},
	{"Attack::GetEndReason", StgStageScript::Func_GetEndReason, 0},
	{"Attack::GetEndDestination", StgStageScript::Func_GetEndDestination, 0},
	{"Attack::IsLastAttack", StgStageScript::Func_IsLastAttack, 0},
	{"Attack::HasNextAttack", StgStageScript::Func_HasNextAttack, 0},
	{"Attack::WaitForEffect", StgStageScript::Func_WaitForEffect, 2},
}};
static constexpr std::array<gstd::function, 1> qualifiedAttackConstant = {{
	{"Attack::End", StgStageScript::Func_AttackEnd, 0},
}};

// This compiler only sees the function tables. Never create a script_machine
// or call any registered stage function without a running stage.
void StgStageScript::CheckSource(const std::wstring& path, const gstd::ScriptEncoding::Source& source,
	const gstd::ScriptEncoding::Overrides& choices)
{
	struct Compiler : StgControlScript {
		Compiler() : StgControlScript(ObjectManagerRef()) {
			_AddFunction(stgFunction, sizeof(stgFunction) / sizeof(function), gstd::BuiltinTable::Stage);
			_AddFunction(qualifiedStage.data(), static_cast<int>(qualifiedStage.size()), gstd::BuiltinTable::QualifiedStage);

			_AddFunction(qualifiedAttack.data(), static_cast<int>(qualifiedAttack.size()), gstd::BuiltinTable::QualifiedAttack);

			_AddFunction(qualifiedAttackConstant.data(), static_cast<int>(qualifiedAttackConstant.size()), gstd::BuiltinTable::QualifiedAttackConstant);
		}
		void Check(const std::wstring& path, const gstd::ScriptEncoding::Source& source) {
			_BeginSource(path);
			_SetSource(source);
			_CompileEngine();
		}
	};
	Compiler compiler;
	compiler.SetSourceEncodings(choices);
	compiler.Check(path, source);
}

StgStageScript::StgStageScript(StgStageController* stageController)
	: StgControlScript(stageController->GetSystemController(), stageController->GetScriptManagerP()->GetObjectManager())
{
	stageController_ = stageController;

	typeScript_ = TYPE_STAGE;
	_AddFunction(stgFunction, sizeof(stgFunction) / sizeof(function), gstd::BuiltinTable::Stage);
	_AddFunction(qualifiedStage.data(), static_cast<int>(qualifiedStage.size()), gstd::BuiltinTable::QualifiedStage);

	_AddFunction(qualifiedAttack.data(), static_cast<int>(qualifiedAttack.size()), gstd::BuiltinTable::QualifiedAttack);

	_AddFunction(qualifiedAttackConstant.data(), static_cast<int>(qualifiedAttackConstant.size()), gstd::BuiltinTable::QualifiedAttackConstant);

	ref_count_ptr<StgStageInformation> info = stageController_->GetStageInformation();
	mt_ = info->GetMersenneTwister();

	scriptManager_ = stageController_->GetScriptManagerP();
}
StgStageScript::~StgStageScript()
{
	// Also handle an owner dropped directly from the running list.
	StgStageScript::ReleaseExecutionState();
}
ref_count_ptr<StgStageScriptObjectManager> StgStageScript::GetStgObjectManager()
{
	StgStageScriptManager* scriptManager = (StgStageScriptManager*)scriptManager_;
	ref_count_ptr<StgStageScriptObjectManager> objectManager = scriptManager->GetObjectManager();
	return objectManager;
}


//STG制御共通関数：共通データ
gstd::value StgStageScript::Func_SaveCommonDataAreaToReplayFile(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> infoStage = stageController->GetStageInformation();
	ref_count_ptr<ReplayInformation::StageData> replayStageData = infoStage->GetReplayData();
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	if(infoStage->IsReplay())
		script->RaiseError(L"call only in normal play (not replay)");

	std::string area = to_mbcs(argv[0].as_string());
	ref_count_ptr<ScriptCommonData> commonDataO = commonDataManager->GetData(area);
	if(commonDataO == NULL)
		return value(machine->get_engine()->get_boolean_type(), false);

	// SetCommonData serializes the values immediately into a private record.
	replayStageData->SetCommonData(area, commonDataO);

	return value(machine->get_engine()->get_boolean_type(), true);
}
gstd::value StgStageScript::Func_LoadCommonDataAreaFromReplayFile(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> infoStage = stageController->GetStageInformation();
	ref_count_ptr<ReplayInformation::StageData> replayStageData = infoStage->GetReplayData();
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	if(!infoStage->IsReplay())
		script->RaiseError(L"call only in replay");

	std::string area = to_mbcs(argv[0].as_string());
	ref_count_ptr<ScriptCommonData> commonDataS = replayStageData->GetCommonData(area);
	if(commonDataS == NULL)
		return value(machine->get_engine()->get_boolean_type(), false);

	// GetCommonData decodes a fresh area on every successful read.
	commonDataManager->SetData(area, commonDataS);

	return value(machine->get_engine()->get_boolean_type(), true);
}

//STG共通関数：システム関連
gstd::value StgStageScript::Func_GetMainStgScriptPath(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<ScriptInformation> infoMain = stageController->GetStageInformation()->GetMainScriptInformation();

	std::wstring path = infoMain->GetScriptPath();
	path = PathProperty::GetUnique(path);

	return value(machine->get_engine()->get_string_type(), path);
}	
gstd::value StgStageScript::Func_GetMainStgScriptDirectory(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<ScriptInformation> infoMain = stageController->GetStageInformation()->GetMainScriptInformation();

	std::wstring path = infoMain->GetScriptPath();
	path = PathProperty::GetUnique(path);

	std::wstring dir = PathProperty::GetFileDirectory(path);

	return value(machine->get_engine()->get_string_type(), dir);
}
gstd::value StgStageScript::Func_SetStgFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int left, top, right, bottom;
	if(!gstd::TryInt32(argv[0].as_real(), left) ||
		!gstd::TryInt32(argv[1].as_real(), top) ||
		!gstd::TryInt32(argv[2].as_real(), right) ||
		!gstd::TryInt32(argv[3].as_real(), bottom) ||
		!gstd::FitsIntDifference(right, left) ||
		!gstd::FitsIntDifference(bottom, top))return value();
	RECT rect = {left, top, right, bottom};

	int min, max;
	if(!gstd::TryInt32(argv[4].as_real(), min) || !gstd::TryInt32(argv[5].as_real(), max))return value();

	ref_count_ptr<StgStageInformation> stageInfo = stageController->GetStageInformation();
	stageInfo->SetStgFrameRect(rect);
	stageInfo->SetStgFrameMinPriority(min);
	stageInfo->SetStgFrameMaxPriority(max);

	return value();
}

gstd::value StgStageScript::Func_SetItemRenderPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> info = stageController->GetStageInformation();
	int pri = gstd::ScriptIndex(argv[0].as_real());
	if(pri < 0 || pri >= stageController->GetMainObjectManager()->GetRenderBucketCapacity())return value();
	//pri = min(pri, info->GetStgFrameMaxPriority());
	//pri = max(pri, info->GetStgFrameMinPriority());
	info->SetItemObjectPriority(pri);
	return value();
}
gstd::value StgStageScript::Func_SetShotRenderPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> info = stageController->GetStageInformation();
	int pri = gstd::ScriptIndex(argv[0].as_real());
	if(pri < 0 || pri >= stageController->GetMainObjectManager()->GetRenderBucketCapacity())return value();
	//pri = min(pri, info->GetStgFrameMaxPriority());
	//pri = max(pri, info->GetStgFrameMinPriority());
	info->SetShotObjectPriority(pri);
	return value();
}
gstd::value StgStageScript::Func_GetStgFrameRenderPriorityMinI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	long double res = stageController->GetStageInformation()->GetStgFrameMinPriority();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgStageScript::Func_GetStgFrameRenderPriorityMaxI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	long double res = stageController->GetStageInformation()->GetStgFrameMaxPriority();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgStageScript::Func_GetItemRenderPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	long double res = stageController->GetStageInformation()->GetItemObjectPriority();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgStageScript::Func_GetShotRenderPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	long double res = stageController->GetStageInformation()->GetShotObjectPriority();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgStageScript::Func_GetCameraFocusPermitPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	long double res = stageController->GetStageInformation()->GetCameraFocusPermitPriority();
	return value(machine->get_engine()->get_real_type(), res);
}

gstd::value StgStageScript::Func_CloseStgScene(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgSystemController* systemController = script->stageController_->GetSystemController();

	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> info = stageController->GetStageInformation();
	info->SetEnd();
	// This can be called by the waiting task or by a script ahead of it.
	if(script->mainThreadID_ == GetCurrentThreadId() && stageController->GetEnemyManager())
		stageController->GetEnemyManager()->UpdateEffect(StgAttack::EffectUpdate::Cancel);

	return value();
}
gstd::value StgStageScript::Func_GetReplayFps(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> infoStage = stageController->GetStageInformation();

	int fps = 0;
	if(infoStage != NULL && infoStage->IsReplay())
	{
		ref_count_ptr<ReplayInformation::StageData> replayStageData = infoStage->GetReplayData();
		if(replayStageData != NULL)fps = replayStageData->GetFramePerSecond(infoStage->GetCurrentFrame());
	}

	return value(machine->get_engine()->get_real_type(), (long double)fps);
}

//STG共通関数：その他
gstd::value StgStageScript::Func_StartSlow(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	(void)argv[0].as_real(); // Legacy target is read but slow motion always applies to all (L08).
	int fps;
	if(!gstd::TryInt32(argv[1].as_real(), fps))return value();

	int slowTarget = PseudoSlowInformation::TARGET_ALL;
	int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
		PseudoSlowInformation::OWNER_PLAYER : PseudoSlowInformation::OWNER_ENEMY;

	ref_count_ptr<PseudoSlowInformation> infoSlow = stageController->GetSlowInformation();
	infoSlow->AddSlow(fps, typeOwner, slowTarget);

	return value();
}
gstd::value StgStageScript::Func_StopSlow(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	(void)argv[0].as_real(); // Legacy target is read but slow motion always applies to all (L08).

	int slowTarget = PseudoSlowInformation::TARGET_ALL;
	int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
		PseudoSlowInformation::OWNER_PLAYER : PseudoSlowInformation::OWNER_ENEMY;

	ref_count_ptr<PseudoSlowInformation> infoSlow = stageController->GetSlowInformation();
	infoSlow->RemoveSlow(typeOwner, slowTarget);

	return value();
}
gstd::value StgStageScript::Func_IsIntersected_Line_Circle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxWidthLine line(
		argv[0].as_real(),
		argv[1].as_real(),
		argv[2].as_real(),
		argv[3].as_real(),
		argv[4].as_real()
	);

	DxCircle circle(
		argv[5].as_real(),
		argv[6].as_real(),
		argv[7].as_real()
	);

	bool res = DxMath::IsIntersected(circle, line);
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_IsIntersected_Obj_Obj(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* first = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	auto* second = ReadStageObjectArgument<StgShotObject>(machine, argv[1]);
	auto* booleanType = machine->get_engine()->get_boolean_type();
	if(first == NULL || second == NULL)return value(booleanType, false);

	auto firstTargets = first->GetIntersectionTargetList();
	if(firstTargets.empty())return value(booleanType, false);
	auto secondTargets = second->GetIntersectionTargetList();
	for(auto& a : firstTargets)
	{
		for(auto& b : secondTargets)
		{
			if(StgIntersectionManager::IsIntersected(a, b))return value(booleanType, true);
		}
	}
	return value(booleanType, false);
}


//STD共通関数：移動オブジェクト操作
static ref_count_ptr<StgMovePattern_Angle>::unsync GetOrCreateAnglePattern(StgMoveObject* obj)
{
	auto pattern = ref_count_ptr<StgMovePattern_Angle>::unsync::DownCast(obj->GetPattern());
	if(pattern == NULL)
	{
		pattern = new StgMovePattern_Angle(obj);
		obj->SetPattern(pattern);
	}
	return pattern;
}

gstd::value StgStageScript::Func_ObjMove_SetX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double pos = argv[1].as_real();
	obj->SetPositionX(pos);

	DxScriptRenderObject* objR = dynamic_cast<DxScriptRenderObject*>(obj);
	if(objR == NULL)return value();
	objR->SetX(pos);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double pos = argv[1].as_real();
	obj->SetPositionY(pos);

	DxScriptRenderObject* objR = dynamic_cast<DxScriptRenderObject*>(obj);
	if(objR == NULL)return value();
	objR->SetY(pos);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetPosition(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double posX = argv[1].as_real();
	double posY = argv[2].as_real();
	obj->SetPositionX(posX);
	obj->SetPositionY(posY);

	DxScriptRenderObject* objR = dynamic_cast<DxScriptRenderObject*>(obj);
	if(objR == NULL)return value();
	objR->SetX(posX);
	objR->SetY(posY);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double speed = argv[1].as_real();
	obj->SetSpeed(speed);
	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetAngle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double angle = argv[1].as_real();
	obj->SetDirectionAngle(angle);
	return value();
}
gstd::value StgStageScript::Func_Move_SetVelocity(gstd::script_machine* machine, int, gstd::value const* argv)
{
	// The VM has already evaluated all three arguments. Keep both legacy
	// conversions, ID lookups and pattern changes in the original order.
	Func_ObjMove_SetSpeed(machine, 2, argv);
	const gstd::value direction[] = {argv[0], argv[2]};
	return Func_ObjMove_SetAngle(machine, 2, direction);
}
gstd::value StgStageScript::Func_ObjMove_SetAcceleration(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();
	auto pattern = GetOrCreateAnglePattern(obj);

	double param = argv[1].as_real();
	pattern->SetAcceleration(param);
	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetAngularVelocity(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();
	auto pattern = GetOrCreateAnglePattern(obj);

	double param = argv[1].as_real();
	pattern->SetAngularVelocity(param);
	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetMaxSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();
	auto pattern = GetOrCreateAnglePattern(obj);

	double param = argv[1].as_real();
	pattern->SetMaxSpeed(param);
	return value();
}

gstd::value StgStageScript::Func_ObjMove_SetDestAtSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double tx = argv[1].as_real();
	double ty = argv[2].as_real();
	double speed = argv[3].as_real();

	ref_count_ptr<StgMovePattern_Line>::unsync pattern = new StgMovePattern_Line(obj);
	pattern->SetAtSpeed(tx, ty, speed);
	obj->SetPattern(pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetDestAtFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double tx = argv[1].as_real();
	double ty = argv[2].as_real();
	int frame;
	if(!gstd::TryInt32(argv[3].as_real(), frame))return value();

	ref_count_ptr<StgMovePattern_Line>::unsync pattern = new StgMovePattern_Line(obj);
	pattern->SetAtFrame(tx, ty, frame);
	obj->SetPattern(pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_SetDestAtWeight(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double tx = argv[1].as_real();
	double ty = argv[2].as_real();
	double weight = argv[3].as_real();
	double maxSpeed = argv[4].as_real();

	ref_count_ptr<StgMovePattern_Line>::unsync pattern = new StgMovePattern_Line(obj);
	pattern->SetAtWait(tx, ty, weight, maxSpeed);
	obj->SetPattern(pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speed = argv[2].as_real();
	double angle = argv[3].as_real();

	ref_count_ptr<StgMovePattern_Angle>::unsync pattern = new StgMovePattern_Angle(obj);
	pattern->SetSpeed(speed);
	pattern->SetDirectionAngle(angle);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speed = argv[2].as_real();
	double angle = argv[3].as_real();
	double accele = argv[4].as_real();
	double angV = argv[5].as_real();
	double maxSpeed = argv[6].as_real();

	ref_count_ptr<StgMovePattern_Angle>::unsync pattern = new StgMovePattern_Angle(obj);
	pattern->SetSpeed(speed);
	pattern->SetDirectionAngle(angle);
	pattern->SetAcceleration(accele);
	pattern->SetAngularVelocity(angV);
	pattern->SetMaxSpeed(maxSpeed);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternA3(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speed = argv[2].as_real();
	double angle = argv[3].as_real();
	double accele = argv[4].as_real();
	double angV = argv[5].as_real();
	double maxSpeed = argv[6].as_real();
	int idShot;
	if(!gstd::TryInt32(argv[7].as_real(), idShot))return value();

	ref_count_ptr<StgMovePattern_Angle>::unsync pattern = new StgMovePattern_Angle(obj);
	pattern->SetSpeed(speed);
	pattern->SetDirectionAngle(angle);
	pattern->SetAcceleration(accele);
	pattern->SetAngularVelocity(angV);
	pattern->SetMaxSpeed(maxSpeed);
	pattern->SetShotDataID(idShot);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternA4(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speed = argv[2].as_real();
	double angle = argv[3].as_real();
	double accele = argv[4].as_real();
	double angV = argv[5].as_real();
	double maxSpeed = argv[6].as_real();
	int idRelative = gstd::ScriptIndex(argv[7].as_real());
	int idShot;
	if(!gstd::TryInt32(argv[8].as_real(), idShot))return value();

	ref_count_ptr<StgMovePattern_Angle>::unsync pattern = new StgMovePattern_Angle(obj);
	pattern->SetSpeed(speed);
	pattern->SetDirectionAngle(angle);
	pattern->SetAcceleration(accele);
	pattern->SetAngularVelocity(angV);
	pattern->SetMaxSpeed(maxSpeed);
	pattern->SetShotDataID(idShot);
	pattern->SetRelativeObjectID(idRelative);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternB1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speedX = argv[2].as_real();
	double speedY = argv[3].as_real();

	ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj);
	pattern->SetSpeedX(speedX);
	pattern->SetSpeedY(speedY);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternB2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speedX = argv[2].as_real();
	double speedY = argv[3].as_real();
	double accelX = argv[4].as_real();
	double accelY = argv[5].as_real();
	double maxSpeedX = argv[6].as_real();
	double maxSpeedY = argv[7].as_real();

	ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj);
	pattern->SetSpeedX(speedX);
	pattern->SetSpeedY(speedY);
	pattern->SetAccelerationX(accelX);
	pattern->SetAccelerationY(accelY);
	pattern->SetMaxSpeedX(maxSpeedX);
	pattern->SetMaxSpeedY(maxSpeedY);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_AddPatternB3(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	double speedX = argv[2].as_real();
	double speedY = argv[3].as_real();
	double accelX = argv[4].as_real();
	double accelY = argv[5].as_real();
	double maxSpeedX = argv[6].as_real();
	double maxSpeedY = argv[7].as_real();
	int idShot;
	if(!gstd::TryInt32(argv[8].as_real(), idShot))return value();

	ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj);
	pattern->SetSpeedX(speedX);
	pattern->SetSpeedY(speedY);
	pattern->SetAccelerationX(accelX);
	pattern->SetAccelerationY(accelY);
	pattern->SetMaxSpeedX(maxSpeedX);
	pattern->SetMaxSpeedY(maxSpeedY);
	pattern->SetShotDataID(idShot);
	obj->AddPattern(frame, pattern);

	return value();
}
gstd::value StgStageScript::Func_ObjMove_GetX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	double pos = obj->GetPositionX();
	return value(machine->get_engine()->get_real_type(),(long double)pos);
}
gstd::value StgStageScript::Func_ObjMove_GetY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	double pos = obj->GetPositionY();
	return value(machine->get_engine()->get_real_type(),(long double)pos);
}
gstd::value StgStageScript::Func_ObjMove_GetSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value(machine->get_engine()->get_real_type(),(long double)0);

	double speed = obj->GetSpeed();
	return value(machine->get_engine()->get_real_type(),(long double)speed);
}
gstd::value StgStageScript::Func_ObjMove_GetAngle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgMoveObject>(machine, argv[0]);
	if(obj == NULL)return value(machine->get_engine()->get_real_type(),(long double)0);

	double angle = obj->GetDirectionAngle();
	return value(machine->get_engine()->get_real_type(),(long double)angle);
}

//STG共通関数：当たり判定オブジェクト操作
static ref_count_ptr<StgIntersectionObject>::unsync ReadIntersectionArgument(DxScript* script, const gstd::value& arg)
{
	int id = gstd::ScriptIndex(arg.as_real());
	return ref_count_ptr<StgIntersectionObject>::unsync::DownCast(script->GetObject(id));
}

gstd::value StgStageScript::Func_ObjCol_IsIntersected(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<DxScript*>(machine->data);
	auto obj = ReadIntersectionArgument(script, argv[0]);
	if(obj == NULL)return value();
	
	bool res = obj->IsIntersected();
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_ObjCol_GetListOfIntersectedEnemyID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<DxScript*>(machine->data);
	auto obj = ReadIntersectionArgument(script, argv[0]);
	if(obj == NULL)return value();
	
	const auto& list = obj->GetIntersectedIdList();
	std::vector<long double> listLD;
	for(int idObject : list)
	{
		ref_count_ptr<StgEnemyObject>::unsync objEnemy = 
			ref_count_ptr<StgEnemyObject>::unsync::DownCast(script->GetObject(idObject));
		if(objEnemy != NULL)
			listLD.push_back(idObject);
	}

	return script->CreateRealArrayValue(listLD);
}
gstd::value StgStageScript::Func_ObjCol_GetIntersectedCount(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<DxScript*>(machine->data);
	auto obj = ReadIntersectionArgument(script, argv[0]);
	if(obj == NULL)
		return value(machine->get_engine()->get_real_type(), (long double)0);
	
	const auto& list = obj->GetIntersectedIdList();
	long double res = list.size();
	return value(machine->get_engine()->get_real_type(), res);
}

/**********************************************************
//StgSystemScript
**********************************************************/
function const stgSystemFunction[] =  
{
	//関数：


	//定数
	{"__stgSystemFunction__",constant<0>::func, 0},
};
StgStageSystemScript::StgStageSystemScript(StgStageController* stageController) : StgStageScript(stageController)
{
	typeScript_ = TYPE_SYSTEM;
	_AddFunction(stgSystemFunction, sizeof(stgSystemFunction) / sizeof(function));
}
StgStageSystemScript::~StgStageSystemScript()
{
}

/**********************************************************
//StgStageItemScript
**********************************************************/
function const stgItemFunction[] =  
{
	//定数
	{"EV_GET_ITEM", constant<StgStageItemScript::EV_GET_ITEM>::func, 0},
	{"EV_DELETE_SHOT_TO_ITEM", constant<StgStageItemScript::EV_DELETE_SHOT_TO_ITEM>::func, 0},

	{"EV_GRAZE", constant<StgStagePlayerScript::EV_GRAZE>::func, 0},
};
StgStageItemScript::StgStageItemScript(StgStageController* stageController) : StgStageScript(stageController)
{
	typeScript_ = TYPE_ITEM;
	_AddFunction(stgItemFunction, sizeof(stgItemFunction) / sizeof(function));
}
StgStageItemScript::~StgStageItemScript()
{
}

/**********************************************************
//StgStageShotScript
**********************************************************/
function const stgShotFunction[] =  
{
	//定数
	{"EV_DELETE_SHOT_IMMEDIATE", constant<StgStageScript::EV_DELETE_SHOT_IMMEDIATE>::func, 0},
	{"EV_DELETE_SHOT_TO_ITEM", constant<StgStageScript::EV_DELETE_SHOT_TO_ITEM>::func, 0},
	{"EV_DELETE_SHOT_FADE", constant<StgStageScript::EV_DELETE_SHOT_FADE>::func, 0},

	{"SetShotDeleteEventEnable", StgStageShotScript::Func_SetShotDeleteEventEnable, 2},
};
StgStageShotScript::StgStageShotScript(StgStageController* stageController) : StgStageScript(stageController)
{
	typeScript_ = TYPE_SHOT;
	_AddFunction(stgShotFunction, sizeof(stgShotFunction) / sizeof(function));
}
StgStageShotScript::~StgStageShotScript()
{
}

/**********************************************************
//StgPlayerScript
**********************************************************/
function const stgPlayerFunction[] =  
{
	//関数：
	{"CreatePlayerShotA1", StgStagePlayerScript::Func_CreatePlayerShotA1, 7},
	{"CallSpell", StgStagePlayerScript::Func_CallSpell, 0},
	{"LoadPlayerShotData", StgStagePlayerScript::Func_LoadPlayerShotData, 1},
	{"ReloadPlayerShotData", StgStagePlayerScript::Func_ReloadPlayerShotData, 1},
	{"GetSpellManageObject", StgStagePlayerScript::Func_GetSpellManageObject, 0},

	//自機専用関数：スペルオブジェクト操作
	{"ObjSpell_Create", StgStagePlayerScript::Func_ObjSpell_Create, 0},
	{"ObjSpell_Regist", StgStagePlayerScript::Func_ObjSpell_Regist, 1},
	{"ObjSpell_SetDamage", StgStagePlayerScript::Func_ObjSpell_SetDamage, 2},
	{"ObjSpell_SetPenetration", StgStagePlayerScript::Func_ObjSpell_SetPenetration, 2},
	{"ObjSpell_SetEraseShot", StgStagePlayerScript::Func_ObjSpell_SetEraseShot, 2},
	{"ObjSpell_SetIntersectionCircle", StgStagePlayerScript::Func_ObjSpell_SetIntersectionCircle, 4},
	{"ObjSpell_SetIntersectionLine", StgStagePlayerScript::Func_ObjSpell_SetIntersectionLine, 6},

	//定数
	{"EV_REQUEST_SPELL", constant<StgStagePlayerScript::EV_REQUEST_SPELL>::func, 0},
	{"EV_GRAZE", constant<StgStagePlayerScript::EV_GRAZE>::func, 0},
	{"EV_HIT", constant<StgStagePlayerScript::EV_HIT>::func, 0},

	{"EV_GET_ITEM", constant<StgStageItemScript::EV_GET_ITEM>::func, 0},
};
StgStagePlayerScript::StgStagePlayerScript(StgStageController* stageController) : StgStageScript(stageController)
{
	typeScript_ = TYPE_PLAYER;
	_AddFunction(stgPlayerFunction, sizeof(stgPlayerFunction) / sizeof(function), gstd::BuiltinTable::Player);
}
StgStagePlayerScript::~StgStagePlayerScript()
{
}

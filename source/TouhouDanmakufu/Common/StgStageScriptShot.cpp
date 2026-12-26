#include "../../GcLib/gstd/PlayProfile.hpp"
#include "StgStageScriptInternal.hpp"

using namespace stage_script_detail;

gstd::value StgStageScript::_LoadShotData(gstd::script_machine* machine, const gstd::value& path, int owner, bool reload)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgShotManager* manager = script->stageController_->GetShotManager();
	const std::wstring file = PathProperty::GetUnique(path.as_string());
	const bool loaded = owner == StgShotObject::OWNER_PLAYER ?
		manager->LoadPlayerShotData(file, reload) : manager->LoadEnemyShotData(file, reload);
	return value(machine->get_engine()->get_boolean_type(), loaded);
}

gstd::value StgStageScript::Func_LoadEnemyShotData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadShotData(machine, argv[0], StgShotObject::OWNER_ENEMY, false);
}
gstd::value StgStageScript::Func_ReloadEnemyShotData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadShotData(machine, argv[0], StgShotObject::OWNER_ENEMY, true);
}

//STG共通関数：弾
gstd::value StgStageScript::Func_DeleteShotAll(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int typeDel;
	if(!gstd::TryInt32(argv[0].as_real(), typeDel))return value();
	int typeTo;
	if(!gstd::TryInt32(argv[1].as_real(), typeTo))return value();

	switch(typeDel)
	{
	case TYPE_ALL:typeDel = StgShotManager::DEL_TYPE_ALL;break;
	case TYPE_SHOT:typeDel = StgShotManager::DEL_TYPE_SHOT;break;
	case TYPE_CHILD:typeDel = StgShotManager::DEL_TYPE_CHILD;break;
	}

	switch(typeTo)
	{
	case TYPE_IMMEDIATE:typeTo = StgShotManager::TO_TYPE_IMMEDIATE;break;
	case TYPE_FADE:typeTo = StgShotManager::TO_TYPE_FADE;break;
	case TYPE_ITEM:typeTo = StgShotManager::TO_TYPE_ITEM;break;
	}

	stageController->GetShotManager()->DeleteInCircle(typeDel, typeTo, StgShotObject::OWNER_ENEMY, 0, 0, 256*256);

	return value();
}
gstd::value StgStageScript::Func_DeleteShotInCircle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int typeDel;
	if(!gstd::TryInt32(argv[0].as_real(), typeDel))return value();
	int typeTo;
	if(!gstd::TryInt32(argv[1].as_real(), typeTo))return value();
	int posX, posY;
	if(!gstd::TryInt32(argv[2].as_real(), posX) ||
		!gstd::TryInt32(argv[3].as_real(), posY))return value();
	double radius = argv[4].as_real();

	switch(typeDel)
	{
	case TYPE_ALL:typeDel = StgShotManager::DEL_TYPE_ALL;break;
	case TYPE_SHOT:typeDel = StgShotManager::DEL_TYPE_SHOT;break;
	case TYPE_CHILD:typeDel = StgShotManager::DEL_TYPE_CHILD;break;
	}

	switch(typeTo)
	{
	case TYPE_IMMEDIATE:typeTo = StgShotManager::TO_TYPE_IMMEDIATE;break;
	case TYPE_FADE:typeTo = StgShotManager::TO_TYPE_FADE;break;
	case TYPE_ITEM:typeTo = StgShotManager::TO_TYPE_ITEM;break;
	}

	stageController->GetShotManager()->DeleteInCircle(typeDel, typeTo, StgShotObject::OWNER_ENEMY, posX, posY, radius);

	return value();
}

int StgStageScript::_CreateNormalShot(ref_count_ptr<StgNormalShotObject>::unsync& obj)
{
	PlayProfile::Scope timing(PlayProfile::Spawn);
	obj = new StgNormalShotObject(stageController_);
	obj->SetObjectManager(objManager_.GetPointer());
	int id = AddObject(obj);
	if(id != ID_INVALID)stageController_->GetShotManager()->AddShot(obj);
	return id;
}

namespace {
struct NormalShotSettings
{
	int graphic;
	int delay;

	bool Read(const gstd::value& graphicArg, const gstd::value& delayArg)
	{
		return gstd::TryInt32(delayArg.as_real(), delay) &&
			gstd::TryInt32(graphicArg.as_real(), graphic);
	}

	void Apply(StgNormalShotObject* shot, int scriptType) const
	{
		shot->SetShotDataID(graphic);
		shot->SetDelay(delay);
		shot->SetOwnerType(scriptType == StgStageScript::TYPE_PLAYER ?
			StgShotObject::OWNER_PLAYER : StgShotObject::OWNER_ENEMY);
	}
};
}

gstd::value StgStageScript::Func_CreateShotA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[4], argv[5]))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speed = argv[2].as_real();
		long double angle = argv[3].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		settings.Apply(obj.GetPointer(), script->GetScriptType());
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateShotA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[6], argv[7]))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speed = argv[2].as_real();
		long double angle = argv[3].as_real();
		long double accele = argv[4].as_real();
		long double maxSpeed = argv[5].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		settings.Apply(obj.GetPointer(), script->GetScriptType());

		StgMoveObject* objMove = (StgMoveObject*)obj.GetPointer();
		StgMovePattern_Angle* pattern = (StgMovePattern_Angle*)objMove->GetPattern().GetPointer();
		pattern->SetAcceleration(accele);
		pattern->SetMaxSpeed(maxSpeed);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateShotOA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[3], argv[4]))return script->CreateRealValue(ID_INVALID);

	int tId = gstd::ScriptIndex(argv[0].as_real());
	DxScriptRenderObject* tObj = dynamic_cast<DxScriptRenderObject*>(script->GetObjectPointer(tId));
	if(tObj == NULL)
		return value(machine->get_engine()->get_real_type(),(long double)ID_INVALID);

	double posX = tObj->GetPosition().x;
	double posY = tObj->GetPosition().y;

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double speed = argv[1].as_real();
		long double angle = argv[2].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		settings.Apply(obj.GetPointer(), script->GetScriptType());
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateShotB1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[4], argv[5]))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speedX = argv[2].as_real();
		long double speedY = argv[3].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		settings.Apply(obj.GetPointer(), script->GetScriptType());

		ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj.GetPointer());
		pattern->SetSpeedX(speedX);
		pattern->SetSpeedY(speedY);
		obj->SetPattern(pattern);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateShotB2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[8], argv[9]))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speedX = argv[2].as_real();
		long double speedY = argv[3].as_real();
		long double accelX = argv[4].as_real();
		long double accelY = argv[5].as_real();
		long double maxSpeedX = argv[6].as_real();
		long double maxSpeedY = argv[7].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		settings.Apply(obj.GetPointer(), script->GetScriptType());

		ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj.GetPointer());
		pattern->SetSpeedX(speedX);
		pattern->SetSpeedY(speedY);
		pattern->SetAccelerationX(accelX);
		pattern->SetAccelerationY(accelY);
		pattern->SetMaxSpeedX(maxSpeedX);
		pattern->SetMaxSpeedY(maxSpeedY);
		obj->SetPattern(pattern);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateShotOB1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	NormalShotSettings settings;
	if(!settings.Read(argv[3], argv[4]))return script->CreateRealValue(ID_INVALID);

	int tId = gstd::ScriptIndex(argv[0].as_real());
	DxScriptRenderObject* tObj = dynamic_cast<DxScriptRenderObject*>(script->GetObjectPointer(tId));
	if(tObj == NULL)
		return value(machine->get_engine()->get_real_type(),(long double)ID_INVALID);

	double posX = tObj->GetPosition().x;
	double posY = tObj->GetPosition().y;

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double speedX = argv[1].as_real();
		long double speedY = argv[2].as_real();
		obj->SetX(posX);
		obj->SetY(posY);
		settings.Apply(obj.GetPointer(), script->GetScriptType());

		ref_count_ptr<StgMovePattern_XY>::unsync pattern = new StgMovePattern_XY(obj.GetPointer());
		pattern->SetSpeedX(speedX);
		pattern->SetSpeedY(speedY);
		obj->SetPattern(pattern);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}

gstd::value StgStageScript::Func_CreateLooseLaserA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int length, width, delay;
	if(!gstd::TryInt32(argv[4].as_real(), length) ||
		!gstd::TryInt32(argv[5].as_real(), width) ||
		!gstd::TryInt32(argv[7].as_real(), delay))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int idShot;
	if(!gstd::TryInt32(argv[6].as_real(), idShot))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgLooseLaserObject>::unsync obj = new StgLooseLaserObject(stageController);
	obj->SetObjectManager(script->objManager_.GetPointer());
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		stageController->GetShotManager()->AddShot(obj);
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speed = argv[2].as_real();
		long double angle = argv[3].as_real();
		int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
			StgShotObject::OWNER_PLAYER : StgShotObject::OWNER_ENEMY;

		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		obj->SetLength(length);
		obj->SetRenderWidth(width);
		obj->SetShotDataID(idShot);
		obj->SetDelay(delay);
		obj->SetOwnerType(typeOwner);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}

gstd::value StgStageScript::Func_CreateStraightLaserA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int length, width, deleteFrame, delay;
	if(!gstd::TryInt32(argv[3].as_real(), length) ||
		!gstd::TryInt32(argv[4].as_real(), width) ||
		!gstd::TryInt32(argv[5].as_real(), deleteFrame) ||
		!gstd::TryInt32(argv[7].as_real(), delay))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int idShot;
	if(!gstd::TryInt32(argv[6].as_real(), idShot))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgStraightLaserObject>::unsync obj = new StgStraightLaserObject(stageController);
	obj->SetObjectManager(script->objManager_.GetPointer());
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		stageController->GetShotManager()->AddShot(obj);
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double angle = argv[2].as_real();
		int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
			StgShotObject::OWNER_PLAYER : StgShotObject::OWNER_ENEMY;

		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetLaserAngle(angle);
		obj->SetLength(length);
		obj->SetRenderWidth(width);
		obj->SetAutoDeleteFrame(deleteFrame);
		obj->SetShotDataID(idShot);
		obj->SetDelay(delay);
		obj->SetOwnerType(typeOwner);
	}
	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateCurveLaserA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int length, width, delay;
	if(!gstd::TryInt32(argv[4].as_real(), length) ||
		!gstd::TryInt32(argv[5].as_real(), width) ||
		!gstd::TryInt32(argv[7].as_real(), delay))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int idShot;
	if(!gstd::TryInt32(argv[6].as_real(), idShot))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgCurveLaserObject>::unsync obj = new StgCurveLaserObject(stageController);
	obj->SetObjectManager(script->objManager_.GetPointer());
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		stageController->GetShotManager()->AddShot(obj);
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speed = argv[2].as_real();
		long double angle = argv[3].as_real();
		int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
			StgShotObject::OWNER_PLAYER : StgShotObject::OWNER_ENEMY;

		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		obj->SetLength(length);
		obj->SetRenderWidth(width);
		obj->SetShotDataID(idShot);
		obj->SetDelay(delay);
		obj->SetOwnerType(typeOwner);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}

static ref_count_ptr<StgShotObject>::unsync ReadIntersectionShot(StgStageScript* script, const gstd::value& arg)
{
	int id = gstd::ScriptIndex(arg.as_real());
	auto shot = ref_count_ptr<StgShotObject>::unsync::DownCast(script->GetObject(id));
	if(shot == NULL || shot->GetDelay() > 0)return NULL;
	return shot;
}

static int ShotIntersectionType(StgStageScript* script, StgShotObject* shot)
{
	bool player = shot ? shot->GetOwnerType() == StgShotObject::OWNER_PLAYER :
		script->GetScriptType() == StgStageScript::TYPE_PLAYER;
	return player ? StgIntersectionTarget::TYPE_PLAYER_SHOT : StgIntersectionTarget::TYPE_ENEMY_SHOT;
}

gstd::value StgStageScript::Func_SetShotIntersectionCircle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int type = ShotIntersectionType(script, nullptr);
	auto* manager = script->stageController_->GetIntersectionManager();
	int px, py, radius;
	if(!gstd::TryInt32(argv[0].as_real(), px) ||
		!gstd::TryInt32(argv[1].as_real(), py) ||
		!gstd::TryInt32(argv[2].as_real(), radius))return value();
	RegisterShotCircle(manager, type, px, py, radius);
	return value();
}
gstd::value StgStageScript::Func_SetShotIntersectionLine(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int type = ShotIntersectionType(script, nullptr);
	auto* manager = script->stageController_->GetIntersectionManager();
	int px1, py1, px2, py2, width;
	if(!gstd::TryInt32(argv[0].as_real(), px1) ||
		!gstd::TryInt32(argv[1].as_real(), py1) ||
		!gstd::TryInt32(argv[2].as_real(), px2) ||
		!gstd::TryInt32(argv[3].as_real(), py2) ||
		!gstd::TryInt32(argv[4].as_real(), width))return value();
	RegisterShotLine(manager, type, px1, py1, px2, py2, width);
	return value();
}
gstd::value StgStageScript::Func_GetShotIdInCircleA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	StgShotManager* shotManager = stageController->GetShotManager();
	int px, py, radius;
	if(!gstd::TryInt32(argv[0].as_real(), px) ||
		!gstd::TryInt32(argv[1].as_real(), py) ||
		!gstd::TryInt32(argv[2].as_real(), radius))
		return script->CreateRealArrayValue({});
	int typeOwner = script->GetScriptType() == TYPE_PLAYER ? StgShotObject::OWNER_ENEMY : StgShotObject::OWNER_PLAYER;

	std::vector<int> listID = shotManager->GetShotIdInCircle(typeOwner, px, py, radius);
	std::vector<long double> listRes;
	for(int iID = 0 ; iID < listID.size() ; iID++)
		listRes.push_back(listID[iID]);
	gstd::value res = script->CreateRealArrayValue(listRes);

	return res;
}
gstd::value StgStageScript::Func_GetShotIdInCircleA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	StgShotManager* shotManager = stageController->GetShotManager();
	int px, py, radius;
	if(!gstd::TryInt32(argv[0].as_real(), px) ||
		!gstd::TryInt32(argv[1].as_real(), py) ||
		!gstd::TryInt32(argv[2].as_real(), radius))
		return script->CreateRealArrayValue({});
	int target;
	if(!gstd::TryInt32(argv[3].as_real(), target))return script->CreateRealArrayValue({});

	int typeOwner = StgShotObject::OWNER_NULL;
	switch(target)
	{
	case TARGET_ALL:typeOwner = StgShotObject::OWNER_NULL;break;
	case TARGET_PLAYER:typeOwner = StgShotObject::OWNER_PLAYER;break;
	case TARGET_ENEMY:typeOwner = StgShotObject::OWNER_ENEMY;break;
	}

	std::vector<int> listID = shotManager->GetShotIdInCircle(typeOwner, px, py, radius);
	std::vector<long double> listRes;
	for(int iID = 0 ; iID < listID.size() ; iID++)
		listRes.push_back(listID[iID]);
	gstd::value res = script->CreateRealArrayValue(listRes);

	return res;
}
gstd::value StgStageScript::Func_GetShotCount(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgShotManager* shotManager = stageController->GetShotManager();

	int target;
	if(!gstd::TryInt32(argv[0].as_real(), target))return script->CreateRealValue(0);
	int typeOwner = StgShotObject::OWNER_NULL;
	switch(target)
	{
	case TARGET_ALL:typeOwner = StgShotObject::OWNER_NULL;break;
	case TARGET_PLAYER:typeOwner = StgShotObject::OWNER_PLAYER;break;
	case TARGET_ENEMY:typeOwner = StgShotObject::OWNER_ENEMY;break;
	}

	int res = shotManager->GetShotCount(typeOwner);
	return value(machine->get_engine()->get_real_type(),(long double)res);
}
gstd::value StgStageScript::Func_SetShotAutoDeleteClip(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgStageInformation> infoStage = stageController->GetStageInformation();

	int left, top, right, bottom;
	if(!gstd::TryInt32(argv[0].as_real(), left) ||
		!gstd::TryInt32(argv[1].as_real(), top) ||
		!gstd::TryInt32(argv[2].as_real(), right) ||
		!gstd::TryInt32(argv[3].as_real(), bottom) ||
		left == INT_MIN ||
		top == INT_MIN)return value();
	RECT rect = {-left, -top, right, bottom};
	infoStage->SetShotAutoDeleteClip(rect);

	return value();
}
gstd::value StgStageScript::Func_GetShotDataInfoA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int idShot;
	if(!gstd::TryInt32(argv[0].as_real(), idShot))
		throw gstd::wexception(L"GetShotDataInfoA1: invalid selector");
	int target;
	if(!gstd::TryInt32(argv[1].as_real(), target))
		throw gstd::wexception(L"GetShotDataInfoA1: invalid selector");
	int type;
	if(!gstd::TryInt32(argv[2].as_real(), type))
		throw gstd::wexception(L"GetShotDataInfoA1: invalid selector");

	StgShotManager* shotManager = stageController->GetShotManager();
	StgShotDataList* dataList = (target == TARGET_PLAYER) ?
		shotManager->GetPlayerShotDataList() : shotManager->GetEnemyShotDataList();

	ref_count_ptr<StgShotData>::unsync shotData = NULL;
	if(dataList != NULL)
		shotData = dataList->GetData(idShot);

	if(shotData == NULL)
		script->RaiseError(ErrorUtility::GetErrorMessage(ErrorUtility::ERROR_OUTOFRANGE_INDEX));

	gstd::value res;
	switch(type)
	{
		case INFO_RECT:
		{
			RECT rect = shotData->GetRect(0);
			std::vector<long double> list;
			list.reserve(4);
			list.push_back(rect.left);
			list.push_back(rect.top);
			list.push_back(rect.right);
			list.push_back(rect.bottom);
			res = script->CreateRealArrayValue(list);
			break;
		}

		case INFO_DELAY_COLOR:
		{
			D3DCOLOR color = shotData->GetDelayColor();
			int colorR = ColorAccess::GetColorR(color);
			int colorG = ColorAccess::GetColorG(color);
			int colorB = ColorAccess::GetColorB(color);

			std::vector<long double> list;
			list.reserve(3);
			list.push_back(colorR);
			list.push_back(colorG);
			list.push_back(colorB);
			res = script->CreateRealArrayValue(list);
			break;
		}

		case INFO_BLEND:
		{
			int blendType = shotData->GetRenderType();
			res = value(machine->get_engine()->get_real_type(),(long double)blendType);
			break;
		}

		case INFO_COLLISION:
		{
			double radius = 0;
			std::vector<DxCircle>* listCircle = shotData->GetIntersectionCircleList();
			if(listCircle->size() > 0)
			{
				DxCircle circle = listCircle->at(0);
				radius = circle.GetR();
			}
			res = value(machine->get_engine()->get_real_type(),(long double)radius);
			break;
		}

		case INFO_COLLISION_LIST:
		{
			std::vector<DxCircle>* listCircle = shotData->GetIntersectionCircleList();
			std::vector<gstd::value> listValue;
			for(int iCircle = 0 ; iCircle < listCircle->size() ; iCircle++)
			{
				DxCircle circle = listCircle->at(iCircle);
				std::vector<long double> list;
				list.reserve(3);
				list.push_back(circle.GetR());
				list.push_back(circle.GetX());
				list.push_back(circle.GetY());
				gstd::value val = script->CreateRealArrayValue(list);
				listValue.push_back(val);
			}
			res = script->CreateValueArrayValue(listValue);
			break;
		}
	}

	return res;
}

gstd::value StgStageScript::Func_StartShotScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgStageScriptManager* scriptManager = stageController->GetScriptManagerP();

	if(scriptManager->GetShotScriptID() != StgControlScriptManager::ID_INVALID)
		script->RaiseError(L"already started shot script");

	const _int64 id = LoadAndStartStageScript(scriptManager, argv[0], StgStageScript::TYPE_SHOT);
	scriptManager->SetShotScriptID(id);
	return value();
}

//STG共通関数：弾オブジェクト操作
gstd::value StgStageScript::Func_ObjShot_Create(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	script->CheckRunInMainThread();
	StgStageController* stageController = script->stageController_;

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return script->CreateRealValue(ID_INVALID);
	ref_count_ptr<StgShotObject>::unsync obj;
	if(type == OBJ_SHOT)
	{
		obj = new StgNormalShotObject(stageController);
	}
	else if(type == OBJ_LOOSE_LASER)
	{
		obj = new StgLooseLaserObject(stageController);
	}
	else if(type == OBJ_STRAIGHT_LASER)
	{
		obj = new StgStraightLaserObject(stageController);
	}
	else if(type == OBJ_CURVE_LASER)
	{
		obj = new StgCurveLaserObject(stageController);
	}

	int id = ID_INVALID;
	if(obj != NULL)
	{
		int typeOwner = script->GetScriptType() == TYPE_PLAYER ?
			StgShotObject::OWNER_PLAYER : StgShotObject::OWNER_ENEMY;
		obj->SetOwnerType(typeOwner);

		obj->SetObjectManager(script->objManager_.GetPointer());
		id = script->AddObject(obj, false);
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
gstd::value StgStageScript::Func_ObjShot_Regist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int id = gstd::ScriptIndex(argv[0].as_real());

	ref_count_ptr<StgShotObject>::unsync objShot =
		ref_count_ptr<StgShotObject>::unsync::DownCast(stageController->GetMainRenderObject(id));
	if(objShot != NULL)
	{
		if(script->GetScriptType() == TYPE_PLAYER)
		{
			ref_count_ptr<StgPlayerObject>::unsync objPlayer = stageController->GetPlayerObject();
			if(objPlayer != NULL && !objPlayer->IsPermitShot())return value();
		}

		StgShotManager* shotManager = stageController->GetShotManager();
		shotManager->AddShot(objShot);
		objShot->Activate();

		script->ActivateObject(objShot->GetObjectID(), true);
	}

	return value();
}

gstd::value StgStageScript::Func_ObjShot_SetAutoDelete(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bAutoDelete = argv[1].as_boolean();
	obj->SetAutoDelete(bAutoDelete);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_FadeDelete(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	obj->SetFadeDelete();

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetDeleteFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	obj->SetAutoDeleteFrame(frame);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetDelay(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int delay;
	if(!gstd::TryInt32(argv[1].as_real(), delay))return value();
	obj->SetDelay(delay);

	return value();
}

gstd::value StgStageScript::Func_ObjShot_SetSpellResist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bRegist = argv[1].as_boolean();
	double life = obj->GetLife();
	if(bRegist)
	{
		life = StgShotObject::LIFE_SPELL_REGIST;
	}
	else
	{
		if(life >= StgShotObject::LIFE_SPELL_UNREGIST)
			life = StgShotObject::LIFE_SPELL_UNREGIST;
	}
	obj->SetLife(life);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetGraphic(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int grf;
	if(!gstd::TryInt32(argv[1].as_real(), grf))return value();
	obj->SetShotDataID(grf);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetSourceBlendType(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int typeBlend;
	if(!gstd::TryInt32(argv[1].as_real(), typeBlend))return value();
	obj->SetSourceBlendType(typeBlend);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetDamage(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double damage = argv[1].as_real();
	obj->SetDamage(damage);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetPenetration(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double life = argv[1].as_real();
	obj->SetLife(life);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetEraseShot(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bErase = argv[1].as_boolean();
	obj->SetEraseShot(bErase);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetSpellFactor(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bErase = argv[1].as_boolean();
	obj->SetSpellFactor(bErase);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_ToItem(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	StgShotObject* obj = dynamic_cast<StgShotObject*>(script->GetObjectPointer(id));
	if(obj == NULL)return value();

	obj->ConvertToItem();

	return value();
}
gstd::value StgStageScript::Func_ObjShot_AddShotA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	StgShotObject* obj = dynamic_cast<StgShotObject*>(script->GetObjectPointer(id));
	if(obj == NULL)return value();

	int idShot = gstd::ScriptIndex(argv[1].as_real());
	if(idShot == ID_INVALID)return value();
	int frame;
	if(!gstd::TryInt32(argv[2].as_real(), frame))return value();
	obj->AddShot(frame, idShot, 0, 0);
	return value();
}
gstd::value StgStageScript::Func_ObjShot_AddShotA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	StgShotObject* obj = dynamic_cast<StgShotObject*>(script->GetObjectPointer(id));
	if(obj == NULL)return value();

	int idShot = gstd::ScriptIndex(argv[1].as_real());
	if(idShot == ID_INVALID)return value();
	int frame;
	if(!gstd::TryInt32(argv[2].as_real(), frame))return value();
	int radius, angle;
	if(!gstd::TryInt32(argv[3].as_real(), radius) ||
		!gstd::TryInt32(argv[4].as_real(), angle))return value();
	obj->AddShot(frame, idShot, radius, angle);
	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetIntersectionCircleA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	auto obj = ReadIntersectionShot(script, argv[0]);
	if(obj == NULL)return value();
	int type = ShotIntersectionType(script, obj.GetPointer());
	auto* manager = script->stageController_->GetIntersectionManager();
	int px, py, radius;
	if(!gstd::TryInt32(obj->GetPositionX(), px) ||
		!gstd::TryInt32(obj->GetPositionY(), py) ||
		!gstd::TryInt32(argv[1].as_real(), radius))return value();
	obj->SetUserIntersectionMode(true);
	RegisterShotCircle(manager, type, px, py, radius, obj);
	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetIntersectionCircleA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	auto obj = ReadIntersectionShot(script, argv[0]);
	if(obj == NULL)return value();
	int type = ShotIntersectionType(script, obj.GetPointer());
	auto* manager = script->stageController_->GetIntersectionManager();
	int px, py, radius;
	if(!gstd::TryInt32(argv[1].as_real(), px) ||
		!gstd::TryInt32(argv[2].as_real(), py) ||
		!gstd::TryInt32(argv[3].as_real(), radius))return value();
	obj->SetUserIntersectionMode(true);
	RegisterShotCircle(manager, type, px, py, radius, obj);
	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetIntersectionLine(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	auto obj = ReadIntersectionShot(script, argv[0]);
	if(obj == NULL)return value();
	int type = ShotIntersectionType(script, obj.GetPointer());
	auto* manager = script->stageController_->GetIntersectionManager();
	int px1, py1, px2, py2, width;
	if(!gstd::TryInt32(argv[1].as_real(), px1) ||
		!gstd::TryInt32(argv[2].as_real(), py1) ||
		!gstd::TryInt32(argv[3].as_real(), px2) ||
		!gstd::TryInt32(argv[4].as_real(), py2) ||
		!gstd::TryInt32(argv[5].as_real(), width))return value();
	obj->SetUserIntersectionMode(true);
	RegisterShotLine(manager, type, px1, py1, px2, py2, width, obj);
	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetIntersectionEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bEnable = argv[1].as_boolean();
	obj->SetIntersectionEnable(bEnable);

	return value();
}
gstd::value StgStageScript::Func_ObjShot_SetItemChange(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bEnable = argv[1].as_boolean();
	obj->SetItemChangeEnable(bEnable);

	return value();
}

gstd::value StgStageScript::Func_ObjShot_GetDelay(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int res = obj->GetDelay();
	return value(machine->get_engine()->get_real_type(),(long double)res);
}
gstd::value StgStageScript::Func_ObjShot_GetDamage(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	const int res = gstd::ClampInt32(obj->GetDamage());
	return value(machine->get_engine()->get_real_type(),(long double)res);
}
gstd::value StgStageScript::Func_ObjShot_GetPenetration(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	const int res = gstd::ClampInt32(obj->GetLife());
	return value(machine->get_engine()->get_real_type(),(long double)res);
}
gstd::value StgStageScript::Func_ObjShot_IsSpellResist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool res = obj->GetLife() == StgShotObject::LIFE_SPELL_REGIST;
	return value(machine->get_engine()->get_boolean_type(), res);
}

gstd::value StgStageScript::Func_ObjShot_GetImageID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgShotObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int res = obj->GetShotDataID();
	return value(machine->get_engine()->get_real_type(),(long double)res);
}


gstd::value StgStageScript::Func_ObjLaser_SetLength(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int length;
	if(!gstd::TryInt32(argv[1].as_real(), length))return value();
	obj->SetLength(length);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_SetRenderWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int width;
	if(!gstd::TryInt32(argv[1].as_real(), width))return value();
	obj->SetRenderWidth(width);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_SetIntersectionWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int width;
	if(!gstd::TryInt32(argv[1].as_real(), width))return value();
	width /= 2;
	obj->SetIntersectionWidth(width);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_SetInvalidLength(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int start, end;
	if(!gstd::TryInt32(argv[1].as_real(), start) ||
		!gstd::TryInt32(argv[2].as_real(), end))return value();
	obj->SetInvalidLength(start, end);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_SetGrazeInvalidFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int frame;
	if(!gstd::TryInt32(argv[1].as_real(), frame))return value();
	obj->SetGrazeInvalidFrame(frame);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_SetItemDistance(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double dist = argv[1].as_real();
	obj->SetItemDistance(dist);

	return value();
}
gstd::value StgStageScript::Func_ObjLaser_GetLength(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	int length = obj->GetLength();
	return value(machine->get_engine()->get_real_type(),(long double)length);
}
gstd::value StgStageScript::Func_ObjLaser_GetRenderWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	int width = obj->GetRenderWidth();
	return value(machine->get_engine()->get_real_type(),(long double)width);
}
gstd::value StgStageScript::Func_ObjLaser_GetIntersectionWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgLaserObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	int width = obj->GetIntersectionWidth();
	return value(machine->get_engine()->get_real_type(),(long double)width);
}
gstd::value StgStageScript::Func_ObjStLaser_SetAngle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgStraightLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double angle = argv[1].as_real();
	obj->SetLaserAngle(angle);

	return value();
}
gstd::value StgStageScript::Func_ObjStLaser_GetAngle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgStraightLaserObject>(machine, argv[0]);
	if(obj == NULL)return static_cast<StgStageScript*>(machine->data)->CreateRealValue(0);

	double angle = obj->GetLaserAngle();
	return value(machine->get_engine()->get_real_type(),(long double)angle);
}
gstd::value StgStageScript::Func_ObjStLaser_SetSource(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgStraightLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bEnable = argv[1].as_boolean();
	obj->SetSourceEnable(bEnable);

	return value();
}
gstd::value StgStageScript::Func_ObjCrLaser_SetTipDecrement(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgCurveLaserObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double dec = argv[1].as_real();
	dec = min(dec, 1);
	dec = max(dec, 0);
	obj->SetTipDecrement(dec);

	return value();
}

gstd::value StgStageShotScript::Func_SetShotDeleteEventEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageShotScript* script = (StgStageShotScript*)machine->data;
	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return value();
	bool bEnable = argv[1].as_boolean();

	StgStageController* stageController = script->stageController_;
	StgShotManager* shotManager = stageController->GetShotManager();
	shotManager->SetDeleteEventEnableByType(type, bEnable);

	return value();
}

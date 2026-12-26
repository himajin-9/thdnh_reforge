#include "StgStageScriptInternal.hpp"

using namespace stage_script_detail;

static StgPlayerObject* GetScriptPlayerObject(StgStageScript* script, StgStageScriptObjectManager* manager)
{
	return dynamic_cast<StgPlayerObject*>(script->GetObjectPointer(manager->GetPlayerObjectID()));
}

gstd::value StgStageScript::Func_GetPlayerRenderPriorityI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	ref_count_ptr<StgStageScriptObjectManager> objectManager = script->GetStgObjectManager();
	auto* player = GetScriptPlayerObject(script, objectManager.GetPointer());
	long double res = 30;
	if(player != NULL)
		res = player->GetRenderPriority() * (objectManager->GetRenderBucketCapacity() - 1);
	return value(machine->get_engine()->get_real_type(), res);
}

//STG共通関数：自機
gstd::value StgStageScript::Func_GetPlayerObjectID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	ref_count_ptr<StgStageScriptObjectManager> objectManager = script->GetStgObjectManager();
	long double res = objectManager->GetPlayerObjectID();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgStageScript::Func_GetPlayerScriptID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgStageScriptManager* scriptManager = stageController->GetScriptManagerP();

	_int64 res = scriptManager->GetPlayerScriptID();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_SetPlayerSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStagePlayerScript* script = (StgStagePlayerScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	double speedFast = argv[0].as_real();
	double speedSlow = argv[1].as_real();
	obj->SetFastSpeed(speedFast);
	obj->SetSlowSpeed(speedSlow);
	return value();
}
gstd::value StgStageScript::Func_SetPlayerClip(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	ref_count_ptr<StgStageScriptObjectManager> objectManager = script->GetStgObjectManager();
	auto* obj = GetScriptPlayerObject(script, objectManager.GetPointer());
	if(obj == NULL)return value();

	int left, top, right, bottom;
	if(!gstd::TryInt32(argv[0].as_real(), left) ||
		!gstd::TryInt32(argv[1].as_real(), top) ||
		!gstd::TryInt32(argv[2].as_real(), right) ||
		!gstd::TryInt32(argv[3].as_real(), bottom))return value();
	RECT rect = {left, top, right, bottom};
	obj->SetClip(rect);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerLife(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	double life = argv[0].as_real();
	obj->SetLife(life);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	double spell = argv[0].as_real();
	obj->SetSpell(spell);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerPower(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	double power = argv[0].as_real();
	obj->SetPower(power);

	return value();
}

static ref_count_ptr<StgPlayerObject>::unsync ReadPlayerIntSetting(
	StgStageController* stage, const gstd::value& arg, int& setting)
{
	auto player = stage->GetPlayerObject();
	if(player == NULL || !gstd::TryInt32(arg.as_real(), setting))return NULL;
	return player;
}

gstd::value StgStageScript::Func_SetPlayerInvincibilityFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int frame;
	auto player = ReadPlayerIntSetting(script->stageController_, argv[0], frame);
	if(player == NULL)return value();
	player->SetInvincibilityFrame(frame);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerDownStateFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int frame;
	auto player = ReadPlayerIntSetting(script->stageController_, argv[0], frame);
	if(player == NULL)return value();
	player->SetDownStateFrame(frame);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerRebirthFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int frame;
	auto player = ReadPlayerIntSetting(script->stageController_, argv[0], frame);
	if(player == NULL)return value();
	player->SetRebirthFrame(frame);
	player->SetRebirthFrameMax(frame);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerRebirthLossFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int frame;
	auto player = ReadPlayerIntSetting(script->stageController_, argv[0], frame);
	if(player == NULL)return value();
	player->SetRebirthLossFrame(frame);

	return value();
}
gstd::value StgStageScript::Func_SetPlayerAutoItemCollectLine(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	int posY;
	auto player = ReadPlayerIntSetting(script->stageController_, argv[0], posY);
	if(player == NULL)return value();
	player->SetAutoItemCollectY(posY);

	return value();
}
gstd::value StgStageScript::Func_SetForbidPlayerShot(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	bool bForbid = argv[0].as_boolean();
	obj->SetForbidShot(bForbid);

	return value();
}
gstd::value StgStageScript::Func_SetForbidPlayerSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	if(obj == NULL)return value();

	bool bForbid = argv[0].as_boolean();
	obj->SetForbidSpell(bForbid);

	return value();
}
gstd::value StgStageScript::Func_GetPlayerX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetX() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetY() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerState(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetState() : StgPlayerObject::STATE_END;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerSpeed(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();

	std::vector<long double> listValue;
	listValue.push_back(obj->GetFastSpeed());
	listValue.push_back(obj->GetSlowSpeed());

	gstd::value res = script->CreateRealArrayValue(listValue);
	return res;
}
gstd::value StgStageScript::Func_GetPlayerClip(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();

	RECT clip = obj->GetClip();
	std::vector<long double> listValue;
	listValue.push_back(clip.left);
	listValue.push_back(clip.top);
	listValue.push_back(clip.right);
	listValue.push_back(clip.bottom);

	gstd::value res = script->CreateRealArrayValue(listValue);
	return res;
}
gstd::value StgStageScript::Func_GetPlayerLife(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetLife() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetSpell() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerPower(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetPower() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerInvincibilityFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetInvincibilityFrame() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerDownStateFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetDownStateFrame() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetPlayerRebirthFrame(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	double res = obj != NULL ? obj->GetRebirthFrame() : 0;
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetAngleToPlayer(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync objPlayer = stageController->GetPlayerObject();
	if(objPlayer == NULL)return value(machine->get_engine()->get_real_type(), (long double)-1);
	double px = objPlayer->GetPositionX();
	double py = objPlayer->GetPositionY();

	int id = gstd::ScriptIndex(argv[0].as_real());
	ref_count_ptr<DxScriptRenderObject>::unsync objMove =
		ref_count_ptr<DxScriptRenderObject>::unsync::DownCast(script->GetObject(id));
	if(objMove == NULL)return value(machine->get_engine()->get_real_type(), (long double)-1);
	const auto position = objMove->GetPosition();
	long double angle = atan2(py - position.y, px - position.x) * 180 / PAI;
	return value(machine->get_engine()->get_real_type(), (long double)angle);
}

gstd::value StgStageScript::Func_IsPermitPlayerShot(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	bool res = obj != NULL ? obj->IsPermitShot() : false;
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_IsPermitPlayerSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	bool res = obj != NULL ? obj->IsPermitSpell() : false;
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_IsPlayerLastSpellWait(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	bool res = obj != NULL ? obj->IsWaitLastSpell() : false;
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_IsPlayerSpellActive(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	bool res = false;
	ref_count_ptr<StgPlayerObject>::unsync objPlayer = stageController->GetPlayerObject();
	if(objPlayer != NULL)
	{
		ref_count_ptr<StgPlayerSpellManageObject>::unsync objSpell = objPlayer->GetSpellManageObject();
		res = (objSpell != NULL && !objSpell->IsDeleted());
	}
	return value(machine->get_engine()->get_boolean_type(), res);
}

//STG共通関数：自機オブジェクト操作
static ref_count_ptr<StgPlayerObject>::unsync ReadPlayerArgument(gstd::script_machine* machine, const gstd::value& arg)
{
	auto* script = static_cast<DxScript*>(machine->data);
	int id = gstd::ScriptIndex(arg.as_real());
	return ref_count_ptr<StgPlayerObject>::unsync::DownCast(script->GetObject(id));
}

static gstd::value AddPlayerCircles(gstd::script_machine* machine, const gstd::value& id,
	const gstd::value& x, const gstd::value& y, const gstd::value* hit, const gstd::value& graze)
{
	auto obj = ReadPlayerArgument(machine, id);
	if(obj == NULL)return value();

	int px, py;
	if(!gstd::TryInt32(x.as_real(), px) ||
		!gstd::TryInt32(y.as_real(), py))return value();
	double rHit = hit ? hit->as_real() : 0;
	double rGraze = graze.as_real();

	ref_count_weak_ptr<StgPlayerObject>::unsync owner = obj;
	auto add = [&](bool isGraze, DxCircle& circle) {
		ref_count_ptr<StgIntersectionTarget_Player>::unsync target = new StgIntersectionTarget_Player(isGraze);
		target->SetObject(owner);
		target->SetCircle(circle);
		obj->AddIntersectionRelativeTarget(target);
	};

	DxCircle circle(px, py, rHit);
	if(hit)add(false, circle);
	circle.SetR(hit ? rHit + rGraze : rGraze);
	add(true, circle);
	return value();
}

gstd::value StgStageScript::Func_ObjPlayer_AddIntersectionCircleA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return AddPlayerCircles(machine, argv[0], argv[1], argv[2], &argv[3], argv[4]);
}
gstd::value StgStageScript::Func_ObjPlayer_AddIntersectionCircleA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return AddPlayerCircles(machine, argv[0], argv[1], argv[2], nullptr, argv[3]);
}
gstd::value StgStageScript::Func_ObjPlayer_ClearIntersection(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto obj = ReadPlayerArgument(machine, argv[0]);
	if(obj == NULL)return value();
	obj->ClearIntersectionRelativeTarget();

	return value();
}

//自機専用関数
gstd::value StgStagePlayerScript::Func_CreatePlayerShotA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStagePlayerScript* script = (StgStagePlayerScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int idShot;
	if(!gstd::TryInt32(argv[6].as_real(), idShot))return script->CreateRealValue(ID_INVALID);

	ref_count_ptr<StgPlayerObject>::unsync objPlayer = stageController->GetPlayerObject();
	if(objPlayer != NULL && !objPlayer->IsPermitShot())return value();

	ref_count_ptr<StgNormalShotObject>::unsync obj;
	int id = script->_CreateNormalShot(obj);
	if(id != ID_INVALID)
	{
		long double posX = argv[0].as_real();
		long double posY = argv[1].as_real();
		long double speed = argv[2].as_real();
		long double angle = argv[3].as_real();
		double damage = (double)argv[4].as_real();
		double life = (double)argv[5].as_real();

		obj->SetOwnerType(StgShotObject::OWNER_PLAYER);
		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetSpeed(speed);
		obj->SetDirectionAngle(angle);
		obj->SetLife(life);
		obj->SetDamage(damage);
		obj->SetShotDataID(idShot);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStagePlayerScript::Func_CallSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStagePlayerScript* script = (StgStagePlayerScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	ref_count_ptr<StgPlayerObject>::unsync objPlayer = stageController->GetPlayerObject();
	if(objPlayer == NULL)return value();

	objPlayer->CallSpell();

	return value();
}
gstd::value StgStagePlayerScript::Func_LoadPlayerShotData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadShotData(machine, argv[0], StgShotObject::OWNER_PLAYER, false);
}
gstd::value StgStagePlayerScript::Func_ReloadPlayerShotData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	return _LoadShotData(machine, argv[0], StgShotObject::OWNER_PLAYER, true);
}
gstd::value StgStagePlayerScript::Func_GetSpellManageObject(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStagePlayerScript* script = (StgStagePlayerScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	ref_count_ptr<StgPlayerObject>::unsync obj = stageController->GetPlayerObject();
	int id = ID_INVALID;
	if(obj != NULL)
	{
		ref_count_ptr<StgPlayerSpellManageObject>::unsync objManage = obj->GetSpellManageObject();
		if(objManage != NULL)
		{
			id = objManage->GetObjectID();
		}
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}

//自機専用関数：スペルオブジェクト操作
gstd::value StgStagePlayerScript::Func_ObjSpell_Create(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStagePlayerScript* script = (StgStagePlayerScript*)machine->data;
	script->CheckRunInMainThread();
	StgStageController* stageController = script->stageController_;

	ref_count_ptr<StgPlayerSpellObject>::unsync obj = new StgPlayerSpellObject(stageController);

	int id = ID_INVALID;
	if(obj != NULL)
	{
		obj->SetObjectManager(script->objManager_.GetPointer());
		id = script->AddObject(obj, false);
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
static ref_count_ptr<StgPlayerSpellObject>::unsync ReadPlayerSpellArgument(
	StgStageController* stage, const gstd::value& arg)
{
	int id = gstd::ScriptIndex(arg.as_real());
	return ref_count_ptr<StgPlayerSpellObject>::unsync::DownCast(stage->GetMainRenderObject(id));
}

gstd::value StgStagePlayerScript::Func_ObjSpell_Regist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell != NULL)
	{
		script->ActivateObject(objSpell->GetObjectID(), true);
	}

	return value();
}
gstd::value StgStagePlayerScript::Func_ObjSpell_SetDamage(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell == NULL)return value();

	double damage = argv[1].as_real();
	objSpell->SetDamage(damage);
	return value();
}
gstd::value StgStagePlayerScript::Func_ObjSpell_SetPenetration(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell == NULL)return value();

	double life = argv[1].as_real();
	objSpell->SetLife(life);
	return value();
}
gstd::value StgStagePlayerScript::Func_ObjSpell_SetEraseShot(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell == NULL)return value();

	bool bEraseShot = argv[1].as_boolean();
	objSpell->SetEraseShot(bEraseShot);
	return value();
}
gstd::value StgStagePlayerScript::Func_ObjSpell_SetIntersectionCircle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell == NULL)return value();

	StgIntersectionManager* intersectionManager = script->stageController_->GetIntersectionManager();
	int px, py, radius;
	if(!gstd::TryInt32(argv[1].as_real(), px) ||
		!gstd::TryInt32(argv[2].as_real(), py) ||
		!gstd::TryInt32(argv[3].as_real(), radius))return value();
	RegisterShotCircle<StgPlayerSpellObject>(intersectionManager, StgIntersectionTarget::TYPE_PLAYER_SPELL,
		px, py, radius, objSpell);
	return value();
}
gstd::value StgStagePlayerScript::Func_ObjSpell_SetIntersectionLine(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStagePlayerScript*>(machine->data);
	auto objSpell = ReadPlayerSpellArgument(script->stageController_, argv[0]);
	if(objSpell == NULL)return value();

	StgIntersectionManager* intersectionManager = script->stageController_->GetIntersectionManager();
	int px1, py1, px2, py2, width;
	if(!gstd::TryInt32(argv[1].as_real(), px1) ||
		!gstd::TryInt32(argv[2].as_real(), py1) ||
		!gstd::TryInt32(argv[3].as_real(), px2) ||
		!gstd::TryInt32(argv[4].as_real(), py2) ||
		!gstd::TryInt32(argv[5].as_real(), width))return value();
	RegisterShotLine<StgPlayerSpellObject>(intersectionManager, StgIntersectionTarget::TYPE_PLAYER_SPELL,
		px1, py1, px2, py2, width, objSpell);
	return value();
}

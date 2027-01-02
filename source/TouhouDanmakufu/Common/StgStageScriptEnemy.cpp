#include "StgStageScriptInternal.hpp"

using namespace stage_script_detail;

void StgStageScript::SetEndScript()
{
	if(attack_)
	{
		attack_->BeginClose();
		_UpdateEffect(StgAttack::EffectUpdate::Cancel);
	}
	ManagedScript::SetEndScript();
}

void StgStageScript::ReleaseExecutionState() noexcept
{
	if(!attack_)return;
	_UpdateEffect(StgAttack::EffectUpdate::Cancel);
	attack_->ReleaseOwner();
	attack_.reset();
}

void StgStageScript::_NotifyAttackEnd()
{
	if(!enableEnd_ || !attack_ || attack_->notified || IsEndScript() ||
		bError_ || !machine_ || machine_->get_error() || machine_->get_stopped())return;
	attack_->notified = true;
	StgAttack::Dispatch dispatch(attack_);
	script_machine::SynchronousEvent scope(*machine_, std::shared_ptr<const bool>(attack_, &attack_->active));
	RequestEvent(StgAttack::End, {CreateRealValue(static_cast<long double>(GetScriptID())),
		CreateRealValue(static_cast<long double>(attack_->ordinal))});

	// Registration may precede or follow the spawn. Capture exactly once,
	// after the outer handler (including nested notifications) has returned.
	if(!scope.effectFrames || !machine_->capture_effect(scope.effectGroup))return;
	if(!_CanWaitForEffect() || scope.active.get() != &attack_->active)
	{
		machine_->stop_effect();
		return;
	}
	attack_->effectFramesLeft = scope.effectFrames;
	attack_->lastEffectFrame = stageController_->GetStageInformation()->GetCurrentFrame();
}

bool StgStageScript::_CanWaitForEffect()
{
	return attack_ && attack_->CanWait() && !IsEndScript() && !bError_ &&
		!machine_->get_error() && !machine_->get_stopped() &&
		!stageController_->IsAttackInterrupted() && !stageController_->GetStageInformation()->IsEnd();
}

void StgStageScript::_UpdateEffect(StgAttack::EffectUpdate update)
{
	if(!attack_->effectFramesLeft)return;
	if(update == StgAttack::EffectUpdate::FrameEnd && _CanWaitForEffect())
	{
		// No wall clock, render tick or pause tick. Frame zero never
		// consumes the budget, even when the limit is one.
		int frame = stageController_->GetStageInformation()->GetCurrentFrame();
		if(attack_->lastEffectFrame == frame)return;
		attack_->lastEffectFrame = frame;
		if(!machine_->has_effect())
		{
			attack_->effectFramesLeft = 0;
			return;
		}
		if(--attack_->effectFramesLeft)return;
	}
	attack_->effectFramesLeft = 0;
	machine_->stop_effect();
}

const StgAttack* StgStageScript::_Ended(script_machine* machine)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	if(script->mainThreadID_ != GetCurrentThreadId())return nullptr;
	auto* state = script->attack_.get();
	return state && state->active && state->reason ? state : nullptr;
}
gstd::value StgStageScript::Func_AttackEnd(script_machine* machine, int, value const*)
{
	return value(machine->get_engine()->get_real_type(), static_cast<long double>(StgAttack::End));
}
gstd::value StgStageScript::Func_EnableEndEvent(script_machine* machine, int, value const*)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	script->enableEnd_ = true;
	return value();
}
gstd::value StgStageScript::Func_WaitForEffect(script_machine* machine, int, const value* args)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	auto* engine = machine->get_engine();
	bool accepted = false;
	if(script->mainThreadID_ == GetCurrentThreadId() && script->typeEvent_ == StgAttack::End &&
		script->_CanWaitForEffect() && args[0].has_data() && args[0].get_type() == engine->get_string_type() &&
		args[1].has_data() && args[1].get_type() == engine->get_real_type())
	{
		const long double frames = args[1].as_real();
		if(frames >= 1 && frames <= 3600 && frames == static_cast<int>(frames))
			accepted = machine->request_effect(&script->attack_->active, args[0].as_string(), static_cast<int>(frames));
	}
	return value(engine->get_boolean_type(), accepted);
}
gstd::value StgStageScript::Func_GetEndReason(script_machine* machine, int, value const*)
{
	auto* state = _Ended(machine);
	return value(machine->get_engine()->get_string_type(), std::wstring(state ? state->reason : L"unknown"));
}
gstd::value StgStageScript::Func_GetEndDestination(script_machine* machine, int, value const*)
{
	auto* state = _Ended(machine);
	return value(machine->get_engine()->get_string_type(), std::wstring(state ? state->destination : L"unknown"));
}
gstd::value StgStageScript::Func_IsLastAttack(script_machine* machine, int, value const*)
{
	auto* state = _Ended(machine);
	return value(machine->get_engine()->get_real_type(), state ? (state->last ? 1.L : 0.L) : -1.L);
}
gstd::value StgStageScript::Func_HasNextAttack(script_machine* machine, int, value const*)
{
	auto* state = _Ended(machine);
	return value(machine->get_engine()->get_real_type(), state ? static_cast<long double>(state->next) : -1.L);
}

//STG共通関数：敵
gstd::value StgStageScript::Func_GetEnemyBossSceneObjectID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgEnemyManager* enemyManager = stageController->GetEnemyManager();

	int res = ID_INVALID;
	ref_count_ptr<StgEnemyBossSceneObject>::unsync obj = enemyManager->GetBossSceneObject();
	if(obj != NULL && !obj->IsDeleted())
		res = obj->GetObjectID();

	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgStageScript::Func_GetEnemyBossObjectID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgEnemyManager* enemyManager = stageController->GetEnemyManager();
	ref_count_ptr<StgEnemyBossSceneObject>::unsync scene = enemyManager->GetBossSceneObject();

	std::vector<long double> listLD;
	if(scene != NULL)
	{
		ref_count_ptr<StgEnemyBossSceneData>::unsync data = scene->GetActiveData();
		if(data != NULL)
		{
			std::vector<ref_count_ptr<StgEnemyBossObject>::unsync > listEnemy = data->GetEnemyObjectList();
			for(int iEnemy = 0 ; iEnemy < listEnemy.size() ; iEnemy++)
			{
				ref_count_ptr<StgEnemyBossObject>::unsync obj = listEnemy[iEnemy];
				if(obj->IsDeleted())continue;
				int id = obj->GetObjectID();
				listLD.push_back(id);
			}
		}
	}

	return script->CreateRealArrayValue(listLD);
}
gstd::value StgStageScript::Func_GetAllEnemyID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgEnemyManager* enemyManager = stageController->GetEnemyManager();

	std::list<ref_count_ptr<StgEnemyObject>::unsync >& listEnemy = enemyManager->GetEnemyList();

	std::vector<long double> listLD;
	std::list<ref_count_ptr<StgEnemyObject>::unsync >::iterator itr = listEnemy.begin();
	for(; itr != listEnemy.end() ; itr++)
	{
		ref_count_ptr<StgEnemyObject>::unsync obj = (*itr);
		if(obj->IsDeleted())continue;
		int id = obj->GetObjectID();
		listLD.push_back(id);
	}

	return script->CreateRealArrayValue(listLD);
}
gstd::value StgStageScript::Func_GetIntersectionRegistedEnemyID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgIntersectionManager* interSectionManager = stageController->GetIntersectionManager();

	auto& points = *interSectionManager->GetAllEnemyTargetPoint();
	std::vector<long double> ids;
	ids.reserve(points.size());
	for(auto& target : points)ids.push_back(target.GetObjectID());
	return script->CreateRealArrayValue(ids);
}

static gstd::value CreateEnemyPoint(StgStageScript* script, POINT pos)
{
	return script->CreateRealArrayValue({static_cast<long double>(pos.x), static_cast<long double>(pos.y)});
}

gstd::value StgStageScript::Func_GetAllEnemyIntersectionPosition(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgIntersectionManager* interSectionManager = stageController->GetIntersectionManager();

	auto& points = *interSectionManager->GetAllEnemyTargetPoint();
	std::vector<gstd::value> result;
	result.reserve(points.size());
	for(auto& target : points)result.push_back(CreateEnemyPoint(script, target.GetPoint()));
	return script->CreateValueArrayValue(result);
}
// Widen before subtraction. Two squared differences of LONGs can exceed int64.
static double DistanceSquared(POINT pos, int x, int y)
{
	const double dx = static_cast<double>(pos.x) - x;
	const double dy = static_cast<double>(pos.y) - y;
	return dx * dx + dy * dy;
}
gstd::value StgStageScript::Func_GetEnemyIntersectionPosition(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgIntersectionManager* intersectionManager = stageController->GetIntersectionManager();

	const int posX = gstd::ClampInt32(argv[0].as_real());
	const int posY = gstd::ClampInt32(argv[1].as_real());
	const int count = gstd::ClampInt32(argv[2].as_real());

	auto& points = *intersectionManager->GetAllEnemyTargetPoint();
	std::vector<gstd::value> result;
	if(count <= 0 || points.empty())return script->CreateValueArrayValue(result);

	// Keep the farthest selected point first. Earlier registrations win ties.
	using Candidate = std::pair<double, size_t>;
	const size_t limit = (std::min)(points.size(), static_cast<size_t>(count));
	std::vector<Candidate> nearest;
	nearest.reserve(limit);
	for(size_t i = 0; i < points.size(); ++i)
	{
		Candidate candidate(DistanceSquared(points[i].GetPoint(), posX, posY), i);
		if(nearest.size() == limit)
		{
			if(candidate >= nearest.front())continue;
			std::pop_heap(nearest.begin(), nearest.end());
			nearest.pop_back();
		}
		nearest.push_back(candidate);
		std::push_heap(nearest.begin(), nearest.end());
	}
	std::sort_heap(nearest.begin(), nearest.end());
	result.reserve(nearest.size());
	for(const auto& entry : nearest)
		result.push_back(CreateEnemyPoint(script, points[entry.second].GetPoint()));
	return script->CreateValueArrayValue(result);
}

static gstd::value GetEnemyPointsById(StgStageScript* script, StgIntersectionManager* manager,
	int id, int x, int y)
{
	// The ID-specific APIs keep only the last registered point at each distance.
	std::map<double, POINT> byDistance;
	for(auto& target : *manager->GetAllEnemyTargetPoint())
	{
		if(target.GetObjectID() != id)continue;
		POINT pos = target.GetPoint();
		byDistance[DistanceSquared(pos, x, y)] = pos;
	}

	std::vector<gstd::value> result;
	result.reserve(byDistance.size());
	for(const auto& entry : byDistance)result.push_back(CreateEnemyPoint(script, entry.second));
	return script->CreateValueArrayValue(result);
}

gstd::value StgStageScript::Func_GetEnemyIntersectionPositionByIdA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	const int id = gstd::ScriptIndex(argv[0].as_real());
	auto* obj = dynamic_cast<StgEnemyObject*>(script->GetObjectPointer(id));
	if(obj == NULL)
	{
		std::vector<gstd::value> empty;
		return script->CreateValueArrayValue(empty);
	}
	const int x = gstd::ClampInt32(obj->GetPositionX());
	const int y = gstd::ClampInt32(obj->GetPositionY());
	return GetEnemyPointsById(script, script->stageController_->GetIntersectionManager(), id, x, y);
}
gstd::value StgStageScript::Func_GetEnemyIntersectionPositionByIdA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	const int id = gstd::ScriptIndex(argv[0].as_real());
	auto* obj = dynamic_cast<StgEnemyObject*>(script->GetObjectPointer(id));
	if(obj == NULL)
	{
		std::vector<gstd::value> empty;
		return script->CreateValueArrayValue(empty);
	}
	const int x = gstd::ClampInt32(argv[1].as_real());
	const int y = gstd::ClampInt32(argv[2].as_real());
	return GetEnemyPointsById(script, script->stageController_->GetIntersectionManager(), id, x, y);
}

//STG共通関数：敵オブジェクト操作
gstd::value StgStageScript::Func_ObjEnemy_Create(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgEnemyManager* enemyManager = stageController->GetEnemyManager();

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return script->CreateRealValue(ID_INVALID);
	ref_count_ptr<DxScriptObjectBase>::unsync obj;
	if(type == OBJ_ENEMY)
	{
		obj = new StgEnemyObject(stageController);
	}
	else if(type == OBJ_ENEMY_BOSS)
	{
		ref_count_ptr<StgEnemyBossSceneObject>::unsync objScene = enemyManager->GetBossSceneObject();
		if(objScene == NULL)
		{
			throw gstd::wexception(L"EnemyBossSceneが作成されていません");
		}

		ref_count_ptr<StgEnemyBossSceneData>::unsync data = objScene->GetActiveData();
		int id = data->GetEnemyBossIdInCreate();
		return value(machine->get_engine()->get_real_type(), (long double)id);
	}

	int id = ID_INVALID;
	if(obj != NULL)
	{
		obj->SetObjectManager(script->objManager_.GetPointer());
		id = script->AddObject(obj, false);
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
gstd::value StgStageScript::Func_ObjEnemy_Regist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int id = gstd::ScriptIndex(argv[0].as_real());

	ref_count_ptr<StgEnemyObject>::unsync objEnemy =
		ref_count_ptr<StgEnemyObject>::unsync::DownCast(stageController->GetMainRenderObject(id));
	if(objEnemy != NULL)
	{
		StgEnemyManager* enemyManager = stageController->GetEnemyManager();
		enemyManager->AddEnemy(objEnemy);
		objEnemy->Activate();

		script->ActivateObject(objEnemy->GetObjectID(), true);
	}

	return value();
}
gstd::value StgStageScript::Func_ObjEnemy_GetInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"ObjEnemy_GetInfo: invalid selector");

	StgEnemyObject* obj = dynamic_cast<StgEnemyObject*>(script->GetObjectPointer(id));
	if(obj == NULL)
	{
		switch(type)
		{
			case INFO_LIFE:
			case INFO_DAMAGE_RATE_SHOT:
			case INFO_DAMAGE_RATE_SPELL:
			case INFO_SHOT_HIT_COUNT:
				return value(machine->get_engine()->get_real_type(), (long double)0);
		}
		return value();
	}

	switch(type)
	{
		case INFO_LIFE:
			return value(machine->get_engine()->get_real_type(), (long double)obj->GetLife());
		case INFO_DAMAGE_RATE_SHOT:
			return value(machine->get_engine()->get_real_type(), (long double)obj->GetShotDamageRate());
		case INFO_DAMAGE_RATE_SPELL:
			return value(machine->get_engine()->get_real_type(), (long double)obj->GetSpellDamageRate());
		case INFO_SHOT_HIT_COUNT:
			return value(machine->get_engine()->get_real_type(), (long double)obj->GetIntersectedPlayerShotCount());
	}

	return value();
}
gstd::value StgStageScript::Func_ObjEnemy_SetLife(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgEnemyObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double param = argv[1].as_real();
	obj->SetLife(param);

	return value();
}
gstd::value StgStageScript::Func_ObjEnemy_AddLife(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgEnemyObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double inc = argv[1].as_real();
	obj->AddLife(inc);

	return value();
}
gstd::value StgStageScript::Func_ObjEnemy_SetDamageRate(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgEnemyObject>(machine, argv[0]);
	if(obj == NULL)return value();

	double rateShot = argv[1].as_real();
	double rateSpell = argv[2].as_real();
	obj->SetDamageRate(rateShot, rateSpell);

	return value();
}
enum class EnemyCircleTarget { Relative, Shot, Player };

static gstd::value RegisterEnemyCircle(StgStageScript* script, StgStageController* stageController,
	EnemyCircleTarget kind,
	const gstd::value& idArg, const gstd::value& x, const gstd::value& y, const gstd::value& radiusArg)
{
	StgIntersectionManager* intersectionManager = stageController->GetIntersectionManager();

	int id = gstd::ScriptIndex(idArg.as_real());
	ref_count_ptr<StgEnemyObject>::unsync obj =
		ref_count_ptr<StgEnemyObject>::unsync::DownCast(script->GetObject(id));
	if(obj == NULL)return value();

	int px, py;
	if(!gstd::TryInt32(x.as_real(), px) ||
		!gstd::TryInt32(y.as_real(), py))return value();
	double radius = radiusArg.as_real();

	DxCircle circle(px, py, radius);

	//当たり判定
	ref_count_weak_ptr<StgEnemyObject>::unsync wObj = obj;
	ref_count_ptr<StgIntersectionTarget_Circle>::unsync target =
		ref_count_ptr<StgIntersectionTarget_Circle>::unsync::DownCast(intersectionManager->GetPoolObject(StgIntersectionTarget::SHAPE_CIRCLE));
	target->SetTargetType(StgIntersectionTarget::TYPE_ENEMY);
	target->SetObject(wObj);
	target->SetCircle(circle);
	switch(kind)
	{
	case EnemyCircleTarget::Relative:
		obj->AddIntersectionRelativeTarget(target);
		break;
	case EnemyCircleTarget::Shot:
		intersectionManager->AddEnemyTargetToShot(target);
		break;
	case EnemyCircleTarget::Player:
		intersectionManager->AddEnemyTargetToPlayer(target);
		break;
	}
	return value();
}

gstd::value StgStageScript::Func_ObjEnemy_AddIntersectionCircleA(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	return RegisterEnemyCircle(script, script->stageController_, EnemyCircleTarget::Relative,
		argv[0], argv[1], argv[2], argv[3]);
}

gstd::value StgStageScript::Func_ObjEnemy_SetIntersectionCircleToShot(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	return RegisterEnemyCircle(script, script->stageController_, EnemyCircleTarget::Shot,
		argv[0], argv[1], argv[2], argv[3]);
}

gstd::value StgStageScript::Func_ObjEnemy_SetIntersectionCircleToPlayer(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	return RegisterEnemyCircle(script, script->stageController_, EnemyCircleTarget::Player,
		argv[0], argv[1], argv[2], argv[3]);
}

//STG共通関数：敵ボスシーンオブジェクト操作
gstd::value StgStageScript::Func_ObjEnemyBossScene_Create(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	script->CheckRunInMainThread();
	StgStageController* stageController = script->stageController_;
	StgEnemyManager* enemyManager = stageController->GetEnemyManager();

	ref_count_ptr<DxScriptObjectBase>::unsync obj = new StgEnemyBossSceneObject(stageController);

	int id = ID_INVALID;
	if(obj != NULL)
	{
		obj->SetObjectManager(script->objManager_.GetPointer());
		id = script->AddObject(obj, false);
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
gstd::value StgStageScript::Func_ObjEnemyBossScene_Regist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int id = gstd::ScriptIndex(argv[0].as_real());

	StgEnemyManager* enemyManager = stageController->GetEnemyManager();

	ref_count_ptr<StgEnemyBossSceneObject>::unsync objScene =
		ref_count_ptr<StgEnemyBossSceneObject>::unsync::DownCast(stageController->GetMainRenderObject(id));
	if(objScene != NULL)
	{
		enemyManager->SetBossSceneObject(objScene);
		objScene->Activate();
		script->ActivateObject(objScene->GetObjectID(), true);
	}

	return value();
}
gstd::value StgStageScript::Func_ObjEnemyBossScene_Add(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgEnemyBossSceneObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int step = gstd::ScriptIndex(argv[1].as_real());
	if(!gstd::CanGrowScriptList(step))return value();
	std::wstring path = argv[2].as_string();
	path = PathProperty::GetUnique(path);

	ref_count_ptr<StgEnemyBossSceneData>::unsync data = new StgEnemyBossSceneData();
	data->SetPath(path);
	obj->AddData(step, data);

	return value();
}
gstd::value StgStageScript::Func_ObjEnemyBossScene_LoadInThread(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgEnemyBossSceneObject>(machine, argv[0]);
	if(obj == NULL)return value();

	obj->LoadAllScriptInThread();
	return value();
}
gstd::value StgStageScript::Func_ObjEnemyBossScene_GetInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"ObjEnemyBossScene_GetInfo: invalid selector");

	StgEnemyBossSceneObject* obj = dynamic_cast<StgEnemyBossSceneObject*>(script->GetObjectPointer(id));
	if(obj == NULL)
	{
		switch(type)
		{
			case INFO_IS_SPELL:
			case INFO_IS_LAST_SPELL:
			case INFO_IS_DURABLE_SPELL:
			case INFO_IS_LAST_STEP:
				return value(machine->get_engine()->get_boolean_type(), false);
			case INFO_TIMER:
			case INFO_TIMERF:
			case INFO_ORGTIMERF:
			case INFO_SPELL_SCORE:
			case INFO_REMAIN_STEP_COUNT:
			case INFO_ACTIVE_STEP_LIFE_COUNT:
			case INFO_ACTIVE_STEP_TOTAL_MAX_LIFE:
			case INFO_ACTIVE_STEP_TOTAL_LIFE:
			case INFO_PLAYER_SHOOTDOWN_COUNT:
			case INFO_PLAYER_SPELL_COUNT:
			case INFO_CURRENT_LIFE:
			case INFO_CURRENT_LIFE_MAX:
				return value(machine->get_engine()->get_real_type(), (long double)0);
			case INFO_ACTIVE_STEP_LIFE_RATE_LIST:
				return script->CreateRealArrayValue(std::vector<long double>());

		}
		return value();
	}

	ref_count_ptr<StgEnemyBossSceneData>::unsync sceneData = obj->GetActiveData();
	switch(type)
	{
		case INFO_IS_SPELL:
		{
			bool res = false;
			if(sceneData != NULL)res = sceneData->IsSpellCard();
				return value(machine->get_engine()->get_boolean_type(), res);
		}
		case INFO_IS_LAST_SPELL:
		{
			bool res = false;
			if(sceneData != NULL)res = sceneData->IsLastSpell();
				return value(machine->get_engine()->get_boolean_type(), res);
		}
		case INFO_IS_DURABLE_SPELL:
		{
			bool res = false;
			if(sceneData != NULL)res = sceneData->IsDurable();
			return value(machine->get_engine()->get_boolean_type(), res);
		}
		case INFO_TIMER:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				int timer = sceneData->GetSpellTimer();
				if(timer < 0)res = 99;
				else res = timer / STANDARD_FPS;
			}
			return script->CreateRealValue(res);
		}
		case INFO_TIMERF:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				res = sceneData->GetSpellTimer();
			}
			return script->CreateRealValue(res);
		}
		case INFO_ORGTIMERF:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				res = sceneData->GetOriginalSpellTimer();
			}
			return script->CreateRealValue(res);
		}
		case INFO_SPELL_SCORE:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				res = sceneData->GetCurrentSpellScore();
			}
			return script->CreateRealValue(res);
		}
		case INFO_REMAIN_STEP_COUNT:
			return script->CreateRealValue(obj->GetRemainStepCount());
		case INFO_ACTIVE_STEP_LIFE_COUNT:
			return script->CreateRealValue(obj->GetActiveStepLifeCount());
		case INFO_ACTIVE_STEP_TOTAL_MAX_LIFE:
			return script->CreateRealValue(obj->GetActiveStepTotalMaxLife());
		case INFO_ACTIVE_STEP_TOTAL_LIFE:
			return script->CreateRealValue(obj->GetActiveStepTotalLife());
		case INFO_ACTIVE_STEP_LIFE_RATE_LIST:
		{
			std::vector<long double> listLD;
			std::vector<double> listD = obj->GetActiveStepLifeRateList();
			for(int iLife = 0 ; iLife < listD.size() ; iLife++)
				listLD.push_back(listD[iLife]);
			return script->CreateRealArrayValue(listLD);
		}
		case INFO_IS_LAST_STEP:
		{
			bool res = obj->GetRemainStepCount() == 0;
			res &= (obj->GetActiveStepTotalLife() == 0);
			return value(machine->get_engine()->get_boolean_type(), res);
		}
		case INFO_PLAYER_SHOOTDOWN_COUNT:
		{
			long double res = 0;
			if(sceneData != NULL)
				res = sceneData->GetPlayerShootDownCount();
			return script->CreateRealValue(res);
		}
		case INFO_PLAYER_SPELL_COUNT:
		{
			long double res = 0;
			if(sceneData != NULL)
				res = sceneData->GetPlayerSpellCount();
			return script->CreateRealValue(res);
		}
		case INFO_CURRENT_LIFE:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				int dataIndex = obj->GetDataIndex();
				res = obj->GetActiveStepLife(dataIndex);
			}
			return script->CreateRealValue(res);
		}
		case INFO_CURRENT_LIFE_MAX:
		{
			long double res = 0;
			if(sceneData != NULL)
			{
				int dataIndex = obj->GetDataIndex();
				std::vector<double>& listLife = sceneData->GetLifeList();
				for(int iLife = 0 ; iLife < listLife.size(); iLife++)
				{
					res += listLife[iLife];
				}
			}
			return script->CreateRealValue(res);
		}

	}

	return value();
}

static ref_count_ptr<StgEnemyBossSceneData>::unsync ReadActiveBossData(gstd::script_machine* machine, const gstd::value& arg)
{
	auto* obj = ReadStageObjectArgument<StgEnemyBossSceneObject>(machine, arg);
	if(obj == NULL)return NULL;
	return obj->GetActiveData();
}

gstd::value StgStageScript::Func_ObjEnemyBossScene_SetSpellTimer(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto sceneData = ReadActiveBossData(machine, argv[0]);
	if(sceneData == NULL)return value();

	sceneData->SetSpellTimer(StgEnemyBossSceneData::ToSpellFrames(argv[1].as_real()));
	return value();
}
gstd::value StgStageScript::Func_ObjEnemyBossScene_StartSpell(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto sceneData = ReadActiveBossData(machine, argv[0]);
	if(sceneData == NULL)return value();

	sceneData->SetSpellCard(true);
	auto* script = static_cast<StgStageScript*>(machine->data);
	ScriptManager* scriptManager = script->scriptManager_;
	scriptManager->RequestEventAll(EV_START_BOSS_SPELL);
	return value();
}

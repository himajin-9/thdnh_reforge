#include"StgEnemy.hpp"
#include"StgSystem.hpp"
#include "../../GcLib/gstd/IntegerConversion.hpp"

/**********************************************************
//StgEnemyManager
**********************************************************/
StgEnemyManager::StgEnemyManager(StgStageController* stageController)
{
	stageController_ = stageController;
}
StgEnemyManager::~StgEnemyManager()
{
	for(auto& obj : listObj_)
		if(obj != NULL)obj->ClearEnemyObject();
}
void StgEnemyManager::Work()
{
	for(auto itr = listObj_.begin(); itr != listObj_.end(); )
	{
		if(!(*itr)->IsDeleted()){
			++itr;
			continue;
		}
		(*itr)->ClearEnemyObject();
		itr = listObj_.erase(itr);
	}
}
bool StgEnemyManager::UpdateEffect(StgAttack::EffectUpdate update)
{
	return objBossScene_ != NULL && !objBossScene_->IsDeleted() && objBossScene_->_UpdateEffect(update);
}
void StgEnemyManager::RegistIntersectionTarget()
{
	for(auto& obj : listObj_)
	{
		if(obj->IsDeleted())continue;
		obj->ClearIntersectedIdList();
		obj->RegistIntersectionTarget();
	}
}
void StgEnemyManager::SetBossSceneObject(ref_count_ptr<StgEnemyBossSceneObject>::unsync obj)
{
	if(objBossScene_ != NULL && !objBossScene_->IsDeleted())
		throw gstd::wexception(L"すでにEnemyBossSceneオブジェクトが存在します");

	if(obj != NULL && !obj->HasData())
		throw gstd::wexception(L"ObjEnemyBossScene_Regist: 攻撃データがありません。ObjEnemyBossScene_Add の呼び出しとステップ番号を確認してください。");

	objBossScene_ = obj;
}
ref_count_ptr<StgEnemyBossSceneObject>::unsync StgEnemyManager::GetBossSceneObject()
{
	ref_count_ptr<StgEnemyBossSceneObject>::unsync res = NULL;
	if(objBossScene_ != NULL && !objBossScene_->IsDeleted())
		res = objBossScene_;
	return res;
}

/**********************************************************
//StgEnemyObject
**********************************************************/
StgEnemyObject::StgEnemyObject(StgStageController* stageController) : StgMoveObject(stageController)
{
	stageController_ = stageController;
	typeObject_ = StgStageScript::OBJ_ENEMY;
	
	SetRenderPriority(0.40);

	life_ = 0;
	rateDamageShot_ = 100;
	rateDamageSpell_ = 100;
	intersectedPlayerShotCount_ = 0;
}
StgEnemyObject:: ~StgEnemyObject()
{
}
void StgEnemyObject::Work()
{
	ClearIntersected();
	intersectedPlayerShotCount_ = 0;

	_Move();
}
void StgEnemyObject::_Move()
{
	StgMoveObject::_Move();
	SetX(posX_);
	SetY(posY_);
}
void StgEnemyObject::_AddRelativeIntersection()
{
	StgIntersectionManager* intersectionManager = stageController_->GetIntersectionManager();

	int x, y;
	if(!gstd::TryInt32(posX_, x) || !gstd::TryInt32(posY_, y))return;
	UpdateIntersectionRelativeTarget(x, y, 0);
	RegistIntersectionRelativeTarget(intersectionManager);
}
void StgEnemyObject::Activate()
{
}
void StgEnemyObject::Intersect(ref_count_ptr<StgIntersectionTarget>::unsync ownTarget, ref_count_ptr<StgIntersectionTarget>::unsync otherTarget)
{
	double damage = 0;
	if(otherTarget->GetTargetType() == StgIntersectionTarget::TYPE_PLAYER_SHOT)
	{
		StgShotObject* shot = (StgShotObject*)otherTarget->GetObject().GetPointer();
		if(shot != NULL)
		{
			damage = shot->GetDamage();
			if(shot->IsSpellFactor())
				damage = damage * rateDamageSpell_ / 100;
			else
				damage = damage * rateDamageShot_ / 100;
			intersectedPlayerShotCount_++;
		}
	}
	else if(otherTarget->GetTargetType() == StgIntersectionTarget::TYPE_PLAYER_SPELL)
	{
		StgPlayerSpellObject* spell = (StgPlayerSpellObject*)otherTarget->GetObject().GetPointer();
		if(spell != NULL)
		{
			damage = spell->GetDamage();
			damage = damage * rateDamageSpell_ / 100;
		}
	}
	life_ = max(life_ - damage, 0);
}
void StgEnemyObject::RegistIntersectionTarget()
{
	_AddRelativeIntersection();
}
ref_count_ptr<StgEnemyObject>::unsync StgEnemyObject::GetOwnObject()
{
	return ref_count_ptr<StgEnemyObject>::unsync::DownCast(stageController_->GetMainRenderObject(idObject_));
}

/**********************************************************
//StgEnemyBossObject
**********************************************************/
StgEnemyBossObject::StgEnemyBossObject(StgStageController* stageController) : StgEnemyObject(stageController)
{
	timeSpellCard_ = 0;
	typeObject_ = StgStageScript::OBJ_ENEMY_BOSS;
}

/**********************************************************
//StgEnemyBossSceneObject
**********************************************************/
StgEnemyBossSceneObject::StgEnemyBossSceneObject(StgStageController* stageController)
{
	stageController_ = stageController;
	typeObject_ = StgStageScript::OBJ_ENEMY_BOSS_SCENE;

	bVisible_ = false;
	bLoad_ = false;
	dataStep_ = 0;
	dataIndex_ = -1;
}
bool StgEnemyBossSceneObject::_UpdateEffect(StgAttack::EffectUpdate update)
{
	if(!attack_ || !attack_->effectFramesLeft)return false;
	// Borrow the manager's live owner only for this update. Neither
	// a stale weak pointer nor a reused script ID can authorize a VM.
	auto owner = stageController_->GetScriptManagerP()->GetScript(activeData_->GetScriptID());
	auto* script = static_cast<StgStageScript*>(owner.GetPointer());
	if(script && script == activeData_->owner_.GetPointer() && script->attack_ == attack_)
		script->_UpdateEffect(update);
	else attack_->effectFramesLeft = 0;
	return true;
}
void StgEnemyBossSceneObject::AbortAttack(const wchar_t* where)
{
	if(!attack_)return;
	// No later _NextStep is guaranteed. A confirmed end retires here.
	// Before ReadyNext there is no notification or group lock: only the
	// owner keeps the abort result for its remaining cleanup.
	_UpdateEffect(StgAttack::EffectUpdate::Cancel);
	auto state = std::move(attack_);
	if(state->reason)state->Retire();
	else state->Abort(where);
}
bool StgEnemyBossSceneObject::_NextStep()
{
	if(dataStep_ >= listData_.size())return false;

	StgStageScriptManager* scriptManager = stageController_->GetScriptManagerP();

	//現ステップ終了通知
	if(activeData_ != NULL)
	{
		StgAttack::Dispatch dispatch(attack_);
		if(attack_)attack_->Retire();
		scriptManager->RequestEventAll(StgStageScript::EV_END_BOSS_STEP);
		attack_.reset();
		if(IsDeleted())return false;
	}

	++dataIndex_;
	while(dataIndex_ >= listData_[dataStep_].size())
	{
		dataIndex_ = 0;
		if(++dataStep_ >= listData_.size())return false;
	}

	auto previous = activeData_;
	auto objectManager = stageController_->GetMainObjectManager();
	activeData_ = listData_[dataStep_][dataIndex_];
	auto& enemies = activeData_->GetEnemyObjectList();
	const auto& life = activeData_->GetLifeList();
	// Match by slot even if the previous step had a different enemy count.
	auto* oldEnemies = previous != NULL ? &previous->GetEnemyObjectList() : nullptr;
	for(size_t i = 0; i < enemies.size(); ++i)
	{
		auto& enemy = enemies[i];
		enemy->SetLife(life[i]);
		if(oldEnemies && i < oldEnemies->size())
		{
			auto& old = (*oldEnemies)[i];
			enemy->SetPositionX(old->GetPositionX());
			enemy->SetPositionY(old->GetPositionY());
		}
		objectManager->ActivateObject(enemy->GetObjectID(), true);
	}

	//スクリプト開始
	_int64 idScript = activeData_->GetScriptID();
	stageController_->GetSystemController()->LockPlayMode();
	const auto ordinal = nextOrdinal_++;
	if(activeData_->owner_.GetPointer())
	{
		auto owner = scriptManager->GetScript(idScript);
		if(owner != NULL && owner.GetPointer() == activeData_->owner_.GetPointer() && !owner->IsEndScript())
		{
			// Every launch has a fresh identity, even at the same step and index.
			auto* script = static_cast<StgStageScript*>(owner.GetPointer());
			attack_ = std::make_shared<StgAttack>(ordinal, !_HasFollowing());
			script->attack_ = attack_;
			objectManager->attackScene_ = GetObjectID();
		}
	}
	scriptManager->StartScript(idScript);

	//新ステップ開始通知
	scriptManager->RequestEventAll(StgStageScript::EV_START_BOSS_STEP);

	return true;
}
// Only a transition from one to zero fires EV_TIMEOUT. An initial zero
// and a disabled timer must not terminate an attack on their own.
static bool TickBossTimer(StgEnemyBossSceneData& data)
{
	const int timer = data.GetSpellTimer();
	if(timer <= 0)return false;
	data.SetSpellTimer(timer - 1);
	return timer == 1;
}

static bool CanGainSpell(StgEnemyBossSceneData& data)
{
	return data.IsSpellCard() && data.GetPlayerShootDownCount() == 0 &&
		data.GetPlayerSpellCount() == 0 && (data.IsDurable() || data.GetSpellTimer() > 0);
}

bool StgEnemyBossSceneObject::_HasFollowing() const
{
	if(static_cast<size_t>(dataIndex_) + 1 < listData_[dataStep_].size())return true;
	for(size_t step = dataStep_ + 1; step < listData_.size(); ++step)
		if(!listData_[step].empty())return true;
	return false;
}
void StgEnemyBossSceneObject::_FinishAttack(bool timeout, bool lostLastSpell)
{
	if(attack_->reason)return;
	const bool interrupted = stageController_->IsAttackInterrupted();
	const bool next = !interrupted && !stageController_->GetStageInformation()->IsEnd() && _HasFollowing();
	const auto* why = interrupted || lostLastSpell ? L"abort" : timeout ? L"timeout" : L"defeat";
	const auto* where = next ? L"next-attack" : stageController_->GetAttackDestination();
	if(!attack_->Finish(why, where, next ? 1 : 0))return;

	auto* manager = stageController_->GetScriptManagerP();
	if(IsDeleted() || manager->IsError())return;
	auto owner = manager->GetScript(activeData_->GetScriptID());
	if(owner == NULL || owner.GetPointer() != activeData_->owner_.GetPointer())return;
	auto* script = static_cast<StgStageScript*>(owner.GetPointer());
	if(script->attack_ == attack_)script->_NotifyAttackEnd();
}
void StgEnemyBossSceneObject::Work()
{
	if(working_ || IsDeleted())return;
	struct WorkScope {
		bool& flag;
		explicit WorkScope(bool& busy) : flag(busy){flag = true;}
		~WorkScope(){flag = false;}
	} guard(working_);

	if(activeData_->IsReadyNext())
	{
		if(attack_ && attack_->effectFramesLeft)return;
		// The script can keep defeated enemies alive for their exit animation.
		for(auto& enemy : activeData_->GetEnemyObjectList())
			if(!enemy->IsDeleted())return;
		if(_NextStep() || IsDeleted())return;

		auto* enemyManager = stageController_->GetEnemyManager();
		auto objectManager = stageController_->GetMainObjectManager();
		objectManager->DeleteObject(idObject_);
		enemyManager->SetBossSceneObject(NULL);
		return;
	}

	const bool timeout = TickBossTimer(*activeData_.GetPointer());
	const bool lostLastSpell = activeData_->IsLastSpell() && activeData_->GetPlayerShootDownCount() > 0;
	if(timeout || lostLastSpell)
	{
		for(auto& enemy : activeData_->GetEnemyObjectList())enemy->SetLife(0);
		if(timeout)stageController_->GetScriptManagerP()->RequestEventAll(StgStageScript::EV_TIMEOUT);
	}

	// The timeout handler may have changed life or spell conditions.
	for(auto& enemy : activeData_->GetEnemyObjectList())
		if(enemy->GetLife() > 0)return;

	if(CanGainSpell(*activeData_.GetPointer()))
	{
		// Legacy score evaluation. Scripts query INFO_SPELL_SCORE during the event.
		_int64 score = activeData_->GetCurrentSpellScore();
		stageController_->GetScriptManagerP()->RequestEventAll(StgStageScript::EV_GAIN_SPELL);
	}
	activeData_->SetReadyNext();
	if(attack_)_FinishAttack(timeout, lostLastSpell);
}
void StgEnemyBossSceneObject::Activate()
{
	using Trace = FpsController::TraceScope;
	Trace activation(Trace::BossActivate);
	//スクリプトを読み込んでいなかったら読み込む。
	if(!bLoad_)
		LoadAllScriptInThread();

	StgStageScriptManager* scriptManager = stageController_->GetScriptManagerP();
	ref_count_ptr<StgStageScriptObjectManager> objectManager = stageController_->GetMainObjectManager();
	for(int iStep = 0 ; iStep < listData_.size() ; iStep++)
	{
		for(int iData = 0 ; iData < listData_[iStep].size() ; iData++)
		{
			ref_count_ptr<StgEnemyBossSceneData>::unsync data = listData_[iStep][iData];
			_int64 idScript = data->GetScriptID();
			ref_count_ptr<ManagedScript> script = scriptManager->GetScript(idScript);
			if(script == NULL)
				throw gstd::wexception(StringUtility::Format(L"読み込まれていないスクリプト：%s", data->GetPath().c_str()).c_str());
			if(!script->IsLoad())
			{
				Trace wait(Trace::BossWait);
				while(!script->WaitForLoad(1000))
				{
					Logger::WriteTop(StringUtility::Format(L"読み込み完了待機(StgEnemyBossSceneObject)：[%d, %d] %s",
						iStep, iData, data->GetPath().c_str()));
				}
			}

			if(stageController_->GetSystemInformation()->IsError())continue;
			if(script->LoadAborted())throw wexception(L"Boss script loading cancelled or failed");

			// The worker has completed. Unused generation 4 and legacy attacks
			// never allocate a launch record or receive an additional event.
			if(script->GetCompileProfile()->version == 4 && script->GetEngine()->GetEngine()->uses_attack())
				data->owner_ = script;

			auto request = [&script](int event){
				Trace timing(Trace::BossRequest);
				return script->RequestEvent(event);
			};
			//ライフ読み込み
			std::vector<double> listLife;
			gstd::value vLife = request(StgStageScript::EV_REQUEST_LIFE);
			if(script->IsRealValue(vLife))
			{
				double life = vLife.as_real();
				listLife.push_back(life);
			}
			else if(script->IsRealArrayValue(vLife))
			{
				int count = vLife.length_as_array();
				for(int iLife = 0 ; iLife < count ; iLife++)
				{
					double life = vLife.index_as_array(iLife).as_real();
					listLife.push_back(life);
				}
			}

			if(listLife.size() == 0)
				throw gstd::wexception(StringUtility::Format(L"敵ライフを適切に返していません。(%s)", data->GetPath().c_str()).c_str());
			data->SetLifeList(listLife);

			//タイマー読み込み
			gstd::value vTimer = request(StgStageScript::EV_REQUEST_TIMER);
			if(script->IsRealValue(vTimer))
			{
				data->SetOriginalSpellTimer(StgEnemyBossSceneData::ToSpellFrames(vTimer.as_real() * STANDARD_FPS));
			}

			//スペル
			gstd::value vSpell = request(StgStageScript::EV_REQUEST_IS_SPELL);
			if(script->IsBooleanValue(vSpell))
			{
				data->SetSpellCard(vSpell.as_boolean());
			}

			{
				//スコア、ラストスペル、耐久スペルを読み込む
				gstd::value vScore = request(StgStageScript::EV_REQUEST_SPELL_SCORE);
				if(script->IsRealValue(vScore))
				{
					data->SetSpellScore(StgEnemyBossSceneData::ToSpellScore(vScore.as_real()));
				}

				gstd::value vLast = request(StgStageScript::EV_REQUEST_IS_LAST_SPELL);
				if(script->IsBooleanValue(vLast))
				{
					data->SetLastSpell(vLast.as_boolean());
				}

				gstd::value vDurable = request(StgStageScript::EV_REQUEST_IS_DURABLE_SPELL);
				if(script->IsBooleanValue(vDurable))
				{
					data->SetDurable(vDurable.as_boolean());
				}
			}

			//敵オブジェクト作成
			std::vector<ref_count_ptr<StgEnemyBossObject>::unsync > listEnemyObject;
			for(int iEnemy = 0 ; iEnemy < listLife.size() ; iEnemy++)
			{
				ref_count_ptr<StgEnemyBossObject>::unsync obj = new StgEnemyBossObject(stageController_);
				int idEnemy = objectManager->AddObject(obj, false);
				listEnemyObject.push_back(obj);
			}
			data->SetEnemyObjectList(listEnemyObject);
		}
	}

	//登録
	_NextStep();

}
void StgEnemyBossSceneObject::AddData(int step, ref_count_ptr<StgEnemyBossSceneData>::unsync data)
{
	if(!gstd::CanGrowScriptList(step) || data == NULL)return;
	if(listData_.size() <= step)
		listData_.resize(step + 1);
	if(listData_[step].size() >= INT_MAX)throw gstd::wexception(L"Too many boss entries");
	listData_[step].push_back(data);
}
void StgEnemyBossSceneObject::LoadAllScriptInThread()
{
	StgStageScriptManager* scriptManager = stageController_->GetScriptManagerP();
	for(int iStep = 0 ; iStep < listData_.size() ; iStep++)
	{
		for(int iData = 0 ; iData < listData_[iStep].size() ; iData++)
		{
			ref_count_ptr<StgEnemyBossSceneData>::unsync data = listData_[iStep][iData];
			std::wstring path = data->GetPath();

			_int64 idScript = scriptManager->LoadScriptInThread(path, StgStageScript::TYPE_SYSTEM);
			data->SetScriptID(idScript);
		}
	}
	bLoad_ = true;
}
int StgEnemyBossSceneObject::GetRemainStepCount()
{
	// AddData bounds the step count before growing listData_.
	if(dataStep_ < 0 || dataStep_ >= listData_.size())return 0;
	return static_cast<int>(listData_.size()) - dataStep_ - 1;
}
int StgEnemyBossSceneObject::GetActiveStepLifeCount()
{
	if(dataStep_ >= listData_.size())return 0;
	return static_cast<int>(listData_[dataStep_].size());
}
double StgEnemyBossSceneObject::GetActiveStepTotalMaxLife()
{
	if(dataStep_ >= listData_.size())return 0;

	double res = 0;
	for(int iData = 0 ; iData < listData_[dataStep_].size() ; iData++)
	{
		ref_count_ptr<StgEnemyBossSceneData>::unsync data = listData_[dataStep_][iData];
		std::vector<double>& listLife = data->GetLifeList();
		for(int iLife = 0 ; iLife < listLife.size() ; iLife++)
			res += listLife[iLife];
	}
	return res;
}
double StgEnemyBossSceneObject::GetActiveStepTotalLife()
{
	if(dataIndex_ < 0 || dataStep_ >= listData_.size())return 0;

	double res = 0;
	for(int iData = dataIndex_ ; iData < listData_[dataStep_].size() ; iData++)
	{
		res += GetActiveStepLife(iData);
	}
	return res;
}
double StgEnemyBossSceneObject::GetActiveStepLife(int index)
{
	if(dataStep_ >= listData_.size())return 0;
	if(index < 0 || index < dataIndex_ || index >= listData_[dataStep_].size())return 0;

	double res = 0;
	ref_count_ptr<StgEnemyBossSceneData>::unsync data = listData_[dataStep_][index];
	if(index == dataIndex_)
	{
		std::vector<ref_count_ptr<StgEnemyBossObject>::unsync >& listEnemyObject = data->GetEnemyObjectList();
		for(int iEnemy = 0 ; iEnemy < listEnemyObject.size() ; iEnemy++)
		{
			ref_count_ptr<StgEnemyBossObject>::unsync obj = listEnemyObject[iEnemy];
			res += obj->GetLife();
		}
	}
	else
	{
		std::vector<double>& listLife = data->GetLifeList();
		for(int iLife = 0 ; iLife < listLife.size() ; iLife++)
			res += listLife[iLife];
	}
	return res;
}
std::vector<double> StgEnemyBossSceneObject::GetActiveStepLifeRateList()
{
	std::vector<double> res;
	int count = GetActiveStepLifeCount();
	double total = GetActiveStepTotalMaxLife();
	if(total == 0)return std::vector<double>(count, 0);
	double rate = 0;
	for(int iData = 0 ; iData < count; iData++)
	{
		ref_count_ptr<StgEnemyBossSceneData>::unsync data = listData_[dataStep_][iData];

		double life = 0;
		std::vector<double>& listLife = data->GetLifeList();
		for(int iLife = 0 ; iLife < listLife.size() ; iLife++)
		{
			life += listLife[iLife];
		}
		rate += life / total;
		res.push_back(rate);
	}
	return res;
}
void StgEnemyBossSceneObject::AddPlayerShootDownCount()
{
	if(activeData_ == NULL)return;
	activeData_->AddPlayerShootDownCount();
}
void StgEnemyBossSceneObject::AddPlayerSpellCount()
{
	if(activeData_ == NULL)return;
	activeData_->AddPlayerSpellCount();
}

//StgEnemyBossSceneData
StgEnemyBossSceneData::StgEnemyBossSceneData()
{
	isScript_ = -1;
	countCreate_ = 0;
	bReadyNext_ = false;

	scoreSpell_ = 0;
	SetOriginalSpellTimer(-1);
	bSpell_ = false;
	bLastSpell_ = false;
	bDurable_ = false;
	countPlayerShootDown_ = 0;
	countPlayerSpell_ = 0;
}
int StgEnemyBossSceneData::GetEnemyBossIdInCreate()
{
	if(countCreate_ >= listEnemyObject_.size())
	{
		std::wstring log = StringUtility::Format(L"EnemyBossオブジェクトはこれ以上作成できません:%d", countCreate_);
		throw gstd::wexception(log.c_str());
	}
		
	ref_count_ptr<StgEnemyBossObject>::unsync obj = listEnemyObject_[countCreate_]; 
	countCreate_++;

	return obj->GetObjectID();
}
int StgEnemyBossSceneData::ToSpellFrames(long double frames)
{
	// Negative timers disable the countdown. Never cast NaN or an oversized value.
	if(!(frames >= 0))return -1;
	if(frames >= INT_MAX)return INT_MAX;
	return static_cast<int>(frames);
}
_int64 StgEnemyBossSceneData::ToSpellScore(long double score)
{
	return gstd::ClampInt64(score);
}
_int64 StgEnemyBossSceneData::GetCurrentSpellScore()
{
	// Untimed and survival spells have no time penalty. Zero means expired.
	if(bDurable_ || timerSpellOrg_ < 0 || timerSpell_ < 0)return scoreSpell_;
	if(timerSpellOrg_ == 0 || timerSpell_ == 0)return 0;
	if(timerSpell_ == timerSpellOrg_)return scoreSpell_;

	// Preserve the original double arithmetic, including extensions beyond the initial timer.
	const double rate = (double)timerSpell_ / timerSpellOrg_;
	return ToSpellScore(scoreSpell_ * rate);
}



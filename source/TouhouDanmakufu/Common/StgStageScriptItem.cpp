#include "StgStageScriptInternal.hpp"

using namespace stage_script_detail;

//STG共通関数：アイテム
gstd::value StgStageScript::Func_CreateItemA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int posX, posY;
	if(!gstd::TryInt32(argv[1].as_real(), posX) ||
		!gstd::TryInt32(argv[2].as_real(), posY) ||
		posY < INT_MIN + 128)
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return script->CreateRealValue(ID_INVALID);
	ref_count_ptr<StgItemObject>::unsync obj = itemManager->CreateItem(type);
	if(obj == NULL)return script->CreateRealValue(ID_INVALID);
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		itemManager->AddItem(obj);
		const _int64 score = gstd::ClampInt64(argv[3].as_real());
		POINT to = {posX, posY - 128};
		obj->SetPositionX(posX);
		obj->SetPositionY(posY);
		obj->SetScore(score);
		obj->SetToPosition(to);
	}
	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateItemA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int posX, posY, toX, toY;
	if(!gstd::TryInt32(argv[1].as_real(), posX) ||
		!gstd::TryInt32(argv[2].as_real(), posY) ||
		!gstd::TryInt32(argv[3].as_real(), toX) ||
		!gstd::TryInt32(argv[4].as_real(), toY))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return script->CreateRealValue(ID_INVALID);
	ref_count_ptr<StgItemObject>::unsync obj = itemManager->CreateItem(type);
	if(obj == NULL)return script->CreateRealValue(ID_INVALID);
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		itemManager->AddItem(obj);
		const _int64 score = gstd::ClampInt64(argv[5].as_real());
		POINT to = {toX, toY};
		obj->SetPositionX(posX);
		obj->SetPositionY(posY);
		obj->SetScore(score);
		obj->SetToPosition(to);
	}
	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateItemU1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int posX, posY;
	if(!gstd::TryInt32(argv[1].as_real(), posX) ||
		!gstd::TryInt32(argv[2].as_real(), posY) ||
		posY < INT_MIN + 128)
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int itemID;
	if(!gstd::TryInt32(argv[0].as_real(), itemID))return script->CreateRealValue(ID_INVALID);
	StgItemManager* itemManager = stageController->GetItemManager();

	int type = StgItemObject::ITEM_USER;
	ref_count_ptr<StgItemObject_User>::unsync obj =
		ref_count_ptr<StgItemObject_User>::unsync::DownCast(itemManager->CreateItem(type));
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		itemManager->AddItem(obj);
		const _int64 score = gstd::ClampInt64(argv[3].as_real());
		POINT to = {posX, posY - 128};

		obj->SetPositionX(posX);
		obj->SetPositionY(posY);
		obj->SetScore(score);
		obj->SetToPosition(to);
		obj->SetImageID(itemID);
		obj->SetMoveType(StgMovePattern_Item::MOVE_TOPOSITION_A);
	}
	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateItemU2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int posX, posY, toX, toY;
	if(!gstd::TryInt32(argv[1].as_real(), posX) ||
		!gstd::TryInt32(argv[2].as_real(), posY) ||
		!gstd::TryInt32(argv[3].as_real(), toX) ||
		!gstd::TryInt32(argv[4].as_real(), toY))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	int itemID;
	if(!gstd::TryInt32(argv[0].as_real(), itemID))return script->CreateRealValue(ID_INVALID);
	StgItemManager* itemManager = stageController->GetItemManager();

	int type = StgItemObject::ITEM_USER;
	ref_count_ptr<StgItemObject_User>::unsync obj =
		ref_count_ptr<StgItemObject_User>::unsync::DownCast(itemManager->CreateItem(type));
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		itemManager->AddItem(obj);
		const _int64 score = gstd::ClampInt64(argv[5].as_real());
		POINT to = {toX, toY};
		obj->SetPositionX(posX);
		obj->SetPositionY(posY);
		obj->SetScore(score);
		obj->SetToPosition(to);
		obj->SetImageID(itemID);
		obj->SetMoveType(StgMovePattern_Item::MOVE_TOPOSITION_A);
	}
	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CreateItemScore(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int posX, posY;
	if(!gstd::TryInt32(argv[1].as_real(), posX) ||
		!gstd::TryInt32(argv[2].as_real(), posY))
		return value(machine->get_engine()->get_real_type(), (long double)ID_INVALID);
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	const _int64 score = gstd::ClampInt64(argv[0].as_real());

	ref_count_ptr<StgItemObject_Score>::unsync obj = new StgItemObject_Score(stageController);
	int id = script->AddObject(obj);
	if(id != ID_INVALID)
	{
		itemManager->AddItem(obj);
		obj->SetX(posX);
		obj->SetY(posY);
		obj->SetScore(score);
	}

	return value(machine->get_engine()->get_real_type(),(long double)id);
}
gstd::value StgStageScript::Func_CollectAllItems(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();
	itemManager->CollectItemsAll();

	return value();
}
gstd::value StgStageScript::Func_CollectItemsByType(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return value();
	itemManager->CollectItemsByType(type);
	return value();
}
gstd::value StgStageScript::Func_CollectItemsInCircle(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	int cx, cy, cr;
	if(!gstd::TryInt32(argv[0].as_real(), cx) ||
		!gstd::TryInt32(argv[1].as_real(), cy) ||
		!gstd::TryInt32(argv[2].as_real(), cr))return value();
	DxCircle circle(cx, cy ,cr);
	itemManager->CollectItemsInCircle(circle);
	return value();
}
gstd::value StgStageScript::Func_CancelCollectItems(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	itemManager->CancelCollectItems();
	return value();
}
gstd::value StgStageScript::Func_StartItemScript(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgStageScriptManager* scriptManager = stageController->GetScriptManagerP();

	if(scriptManager->GetItemScriptID() != StgControlScriptManager::ID_INVALID)
		script->RaiseError(L"already started item script");

	const _int64 id = LoadAndStartStageScript(scriptManager, argv[0], StgStageScript::TYPE_ITEM);
	scriptManager->SetItemScriptID(id);
	return value();
}
gstd::value StgStageScript::Func_SetDefaultBonusItemEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	bool bEnable = argv[0].as_boolean();
	itemManager->SetDefaultBonusItemEnable(bEnable);
	return value();
}
gstd::value StgStageScript::Func_LoadItemData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	std::wstring path = argv[0].as_string();
	path = PathProperty::GetUnique(path);

	bool res = itemManager->LoadItemData(path);
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgStageScript::Func_ReloadItemData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;
	StgItemManager* itemManager = stageController->GetItemManager();

	std::wstring path = argv[0].as_string();
	path = PathProperty::GetUnique(path);

	bool res = itemManager->LoadItemData(path, true);
	return value(machine->get_engine()->get_boolean_type(), res);
}

//STG共通関数：アイテムオブジェクト操作
gstd::value StgStageScript::Func_ObjItem_Create(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	script->CheckRunInMainThread();
	StgStageController* stageController = script->stageController_;

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return script->CreateRealValue(ID_INVALID);
	ref_count_ptr<StgItemObject>::unsync obj;
	if(type == StgItemObject::ITEM_USER)
	{
		obj = new StgItemObject_User(stageController);
	}

	int id = ID_INVALID;
	if(obj != NULL)
	{
		obj->SetObjectManager(script->objManager_.GetPointer());
		id = script->AddObject(obj, false);
	}
	return value(machine->get_engine()->get_real_type(), (long double)id);
}
gstd::value StgStageScript::Func_ObjItem_Regist(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgStageScript* script = (StgStageScript*)machine->data;
	StgStageController* stageController = script->stageController_;

	int id = gstd::ScriptIndex(argv[0].as_real());

	ref_count_ptr<StgItemObject>::unsync objItem =
		ref_count_ptr<StgItemObject>::unsync::DownCast(stageController->GetMainRenderObject(id));
	if(objItem != NULL)
	{
		StgItemManager* itemManager = stageController->GetItemManager();
		itemManager->AddItem(objItem);
		objItem->Activate();

		script->ActivateObject(objItem->GetObjectID(), true);
	}

	return value();
}
gstd::value StgStageScript::Func_ObjItem_SetItemID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgItemObject_User>(machine, argv[0]);
	if(obj == NULL)return value();

	int grf;
	if(!gstd::TryInt32(argv[1].as_real(), grf))return value();
	obj->SetImageID(grf);

	return value();
}
gstd::value StgStageScript::Func_ObjItem_SetRenderScoreEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgItemObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bEnable = (bool)argv[1].as_boolean();
	obj->SetChangeItemScore(bEnable);

	return value();
}
gstd::value StgStageScript::Func_ObjItem_SetAutoCollectEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgItemObject>(machine, argv[0]);
	if(obj == NULL)return value();

	bool bEnable = (bool)argv[1].as_boolean();
	obj->SetPermitMoveToPlayer(bEnable);

	return value();
}
gstd::value StgStageScript::Func_ObjItem_SetDefinedMovePatternA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	auto* obj = ReadStageObjectArgument<StgItemObject>(machine, argv[0]);
	if(obj == NULL)return value();

	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))return value();
	ref_count_ptr<StgMovePattern_Item>::unsync move = new StgMovePattern_Item(obj);
	move->SetItemMoveType(type);
	obj->SetPattern(move);

	return value();
}
gstd::value StgStageScript::Func_ObjItem_GetInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	int id = gstd::ScriptIndex(argv[0].as_real());
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"ObjItem_GetInfo: invalid selector");

	StgItemObject* obj = dynamic_cast<StgItemObject*>(script->GetObjectPointer(id));
	if(obj == NULL)
	{
		switch(type)
		{
			case INFO_ITEM_SCORE:
				return value(machine->get_engine()->get_real_type(), (long double)0);
		}
		return value();
	}

	switch(type)
	{
		case INFO_ITEM_SCORE:
			return value(machine->get_engine()->get_real_type(), (long double)obj->GetScore());
	}

	return value();
}

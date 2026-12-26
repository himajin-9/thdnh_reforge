#pragma once

#include "StgStageScript.hpp"
#include "../../GcLib/gstd/IntegerConversion.hpp"
#include "StgSystem.hpp"
#include "StgPlayer.hpp"
#include "StgShot.hpp"
#include "StgItem.hpp"

namespace stage_script_detail {

template<class T>
inline T* ReadStageObjectArgument(gstd::script_machine* machine, const gstd::value& arg)
{
	auto* script = static_cast<StgStageScript*>(machine->data);
	return dynamic_cast<T*>(script->GetObjectPointer(gstd::ScriptIndex(arg.as_real())));
}

inline _int64 LoadAndStartStageScript(StgStageScriptManager* manager, const gstd::value& path, int type)
{
	const _int64 id = manager->LoadScript(PathProperty::GetUnique(path.as_string()), type);
	manager->StartScript(id);
	return id;
}

template<class Owner = StgShotObject>
inline void RegisterShotCircle(StgIntersectionManager* manager, int type, int x, int y, int radius,
	typename ref_count_weak_ptr<Owner>::unsync owner = NULL)
{
	DxCircle circle(x, y, radius);
	auto target = ref_count_ptr<StgIntersectionTarget_Circle>::unsync::DownCast(
		manager->GetPoolObject(StgIntersectionTarget::SHAPE_CIRCLE));
	target->SetTargetType(type);
	target->SetCircle(circle);
	if(owner != NULL)target->SetObject(owner);
	manager->AddTarget(target);
}

template<class Owner = StgShotObject>
inline void RegisterShotLine(StgIntersectionManager* manager, int type, int x1, int y1, int x2, int y2, int width,
	typename ref_count_weak_ptr<Owner>::unsync owner = NULL)
{
	DxWidthLine line(x1, y1, x2, y2, width);
	auto target = ref_count_ptr<StgIntersectionTarget_Line>::unsync::DownCast(
		manager->GetPoolObject(StgIntersectionTarget::SHAPE_LINE));
	target->SetTargetType(type);
	if(owner != NULL)target->SetObject(owner);
	target->SetLine(line);
	manager->AddTarget(target);
}

} // namespace stage_script_detail

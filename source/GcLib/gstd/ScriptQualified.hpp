#pragma once

#include <string>

namespace script_detail {

// Qualified-only public names can be diagnosed even outside their script
// context. This list never grants access to a callback or a lexical name.
inline bool is_qualified_api(const std::string& name)
{
	return name == "Random::Real" || name == "Random::Int" ||
		name == "Move::SetVelocity" || name == "Render::SetTransform" ||
		name == "System::GetPlayMode" || name == "System::SetPlayMode" ||
		name == "Attack::EnableEndEvent" || name == "Attack::End" ||
		name == "Attack::GetEndReason" || name == "Attack::GetEndDestination" ||
		name == "Attack::IsLastAttack" || name == "Attack::HasNextAttack" ||
		name == "Attack::WaitForEffect" ||
		name == "Task::SetSpawnGroup" || name == "Task::StopGroup" ||
		name == "Task::GetGroupCount" || name == "Task::EnableGroup";
}

} // namespace script_detail

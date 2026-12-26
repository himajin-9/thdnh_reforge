#pragma once
#include "DxScript.hpp"
#include "../gstd/IntegerConversion.hpp"

namespace directx {
namespace script_arguments {
using gstd::script_machine;
using gstd::value;

struct ScriptRgb
{
	int r, g, b;
	// Keep signed components here. Each destination handles its own color packing.
	ScriptRgb(const value& red, const value& green, const value& blue)
		: r(gstd::ClampInt32(red.as_real())), g(gstd::ClampInt32(green.as_real())),
		  b(gstd::ClampInt32(blue.as_real())) {}
};

inline DxScriptObjectBase* ReadObjectArgument(DxScript* script, const value& arg)
{
	return script->GetObjectPointer(gstd::ScriptIndex(arg.as_real()));
}
inline DxScriptRenderObject* ReadRenderObjectArgument(script_machine* machine, const value& arg)
{
	auto* script = static_cast<DxScript*>(machine->data);
	return dynamic_cast<DxScriptRenderObject*>(ReadObjectArgument(script, arg));
}
} // namespace script_arguments
} // namespace directx

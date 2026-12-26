#pragma once
#include <dinput.h>

// DirectInput uses the integer 5 as a property ID in a REFGUID parameter.
// It is never dereferenced. Clang's alignment check otherwise traps before
// SetProperty can receive this documented SDK sentinel.
template<class Device>
#if defined(__clang__)
__attribute__((no_sanitize("alignment")))
#endif
static HRESULT SetPadDeadZone(Device* device, DIPROPDWORD& value)
{
	return device->SetProperty(DIPROP_DEADZONE, &value.diph);
}

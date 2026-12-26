#include "DxScriptArguments.hpp"
#include "DirectGraphics.hpp"

using namespace gstd;
using namespace directx;
using namespace directx::script_arguments;

gstd::value DxScript::Func_GetScreenWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	int res = graphics->GetScreenWidth();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value DxScript::Func_GetScreenHeight(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	int res = graphics->GetScreenHeight();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value DxScript::Func_SetFogEnable(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	bool bEnable = argv[0].as_boolean();
	script->GetObjectManager()->SetFogParam(bEnable, 0, 0, 0);
	return value();
}
gstd::value DxScript::Func_SetFogParam(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	double start = argv[0].as_real();
	double end = argv[1].as_real();
	const ScriptRgb rgb(argv[2], argv[3], argv[4]);
	D3DCOLOR color = D3DCOLOR_ARGB(255, rgb.r, rgb.g, rgb.b);
	script->GetObjectManager()->SetFogParam(true, color, start, end);

	return value();
}
gstd::value DxScript::Func_CreateRenderTarget(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	bool res = true;
	std::wstring name = argv[0].as_string();

	if(script->mapTexture_.find(name) == script->mapTexture_.end())
	{
		ref_count_ptr<Texture> texture = new Texture();
		res = texture->CreateRenderTarget(name);
		if(res)
		{
			Lock lock(script->criticalSection_);
			script->mapTexture_[name] = texture;
		}
	}
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::ref_count_ptr<Texture> DxScript::_FindRenderTarget(const std::wstring& name)
{
	auto texture = _GetTexture(name);
	if(texture == NULL)texture = TextureManager::GetBase()->GetTexture(name);
	return texture;
}

gstd::value DxScript::Func_SetRenderTarget(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	auto texture = script->_FindRenderTarget(argv[0].as_string());
	if(texture == NULL)return value();

	DirectGraphics* graphics = DirectGraphics::GetBase();
	ref_count_ptr<Texture> current = graphics->GetRenderTarget();
	if(!graphics->SetRenderTarget(texture))return value();
	graphics->ClearRenderTarget();
	graphics->SetRenderTarget(current);

	return value();
}
gstd::value DxScript::Func_GetTransitionRenderTargetName(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	std::wstring res = TextureManager::TARGET_TRANSITION;
	return value(machine->get_engine()->get_string_type(), res);
}
void DxScript::_SaveRenderTarget(ref_count_ptr<Texture> texture, const std::wstring& path, const RECT* crop)
{
	if(texture == NULL)return;
	File directory(PathProperty::GetFileDirectory(path));
	directory.CreateDirectory();

	IDirect3DSurface9* surface = texture->GetD3DSurface();
	if(!surface)return;
	RECT screen;
	if(!crop)
	{
		auto* graphics = DirectGraphics::GetBase();
		screen = {0, 0, graphics->GetScreenWidth(), graphics->GetScreenHeight()};
		crop = &screen;
	}
	D3DXSaveSurfaceToFile(path.c_str(), D3DXIFF_BMP, surface, NULL, crop);
}

gstd::value DxScript::Func_SaveRenderedTextureA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	std::wstring nameTexture = argv[0].as_string();
	std::wstring path = argv[1].as_string();
	path = PathProperty::GetUnique(path);

	_SaveRenderTarget(script->_FindRenderTarget(nameTexture), path, NULL);
	return value();
}
gstd::value DxScript::Func_SaveRenderedTextureA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;

	std::wstring nameTexture = argv[0].as_string();
	std::wstring path = argv[1].as_string();
	path = PathProperty::GetUnique(path);

	int rcLeft, rcTop, rcRight, rcBottom;
	if(!gstd::TryInt32(argv[2].as_real(), rcLeft) ||
		!gstd::TryInt32(argv[3].as_real(), rcTop) ||
		!gstd::TryInt32(argv[4].as_real(), rcRight) ||
		!gstd::TryInt32(argv[5].as_real(), rcBottom))return value();

	RECT rect = {rcLeft, rcTop, rcRight, rcBottom};
	_SaveRenderTarget(script->_FindRenderTarget(nameTexture), path, &rect);
	return value();
}
gstd::value DxScript::Func_IsPixelShaderSupported(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	ref_count_ptr<Shader> shader = NULL;

	int major, minor;
	if(!gstd::TryInt32(argv[0].as_real() + 0.5, major) ||
		!gstd::TryInt32(argv[1].as_real() + 0.5, minor) ||
		major < 0 || major > 255 || minor < 0 || minor > 255)
		return value(machine->get_engine()->get_boolean_type(), false);

	DirectGraphics* graphics = DirectGraphics::GetBase();
	bool res = graphics->IsPixelShaderSupported(major, minor);

	return value(machine->get_engine()->get_boolean_type(), res);
}

static void ApplyIndexedShaderRange(DxScript* script, const ref_count_ptr<Shader>& shader,
	const value& first, const value& last)
{
	// Preserve both rounding steps: script indices first, then normalized slots in SetShader.
	auto manager = script->GetObjectManager();
	int size = manager->GetRenderBucketCapacity();
	int min, max;
	if(size <= 1 || !gstd::TryInt32(first.as_real() + 0.5, min) ||
		!gstd::TryInt32(last.as_real() + 0.5, max))return;

	manager->SetShader(shader, (double)min / (size - 1), (double)max / (size - 1));
}

gstd::value DxScript::Func_SetShader(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	auto* obj = ReadRenderObjectArgument(machine, argv[0]);
	if(obj == NULL)return value();

	ref_count_ptr<Shader> shader = obj->GetShader();

	double min = (double)argv[1].as_real();
	double max = (double)argv[2].as_real();
	gstd::ref_count_ptr<DxScriptObjectManager> objectManager = script->GetObjectManager();
	objectManager->SetShader(shader, min, max);

	return value();
}
gstd::value DxScript::Func_SetShaderI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	auto* obj = ReadRenderObjectArgument(machine, argv[0]);
	if(obj == NULL)return value();

	ref_count_ptr<Shader> shader = obj->GetShader();

	ApplyIndexedShaderRange(script, shader, argv[1], argv[2]);
	return value();
}
gstd::value DxScript::Func_ResetShader(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	ref_count_ptr<Shader> shader = NULL;

	double min = (double)argv[0].as_real();
	double max = (double)argv[1].as_real();
	gstd::ref_count_ptr<DxScriptObjectManager> objectManager = script->GetObjectManager();
	objectManager->SetShader(shader, min, max);

	return value();
}
gstd::value DxScript::Func_ResetShaderI(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DxScript* script = (DxScript*)machine->data;
	ApplyIndexedShaderRange(script, NULL, argv[0], argv[1]);
	return value();
}

//Dx関数：カメラ3D
value DxScript::Func_SetCameraFocusX(script_machine* machine, int argc, value const * argv)
{
	float x = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetFocusX(x);
	return value();
}
value DxScript::Func_SetCameraFocusY(script_machine* machine, int argc, value const * argv)
{
	float y = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetFocusY(y);
	return value();
}
value DxScript::Func_SetCameraFocusZ(script_machine* machine, int argc, value const * argv)
{
	float z = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetFocusZ(z);
	return value();
}
value DxScript::Func_SetCameraFocusXYZ(script_machine* machine, int argc, value const * argv)
{
	float x = argv[0].as_real();
	float y = argv[1].as_real();
	float z = argv[2].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetFocusX(x);
	graphics->GetCamera()->SetFocusY(y);
	graphics->GetCamera()->SetFocusZ(z);
	return value();
}
value DxScript::Func_SetCameraRadius(script_machine* machine, int argc, value const * argv)
{
	float r = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetRadius(r);
	return value();
}
value DxScript::Func_SetCameraAzimuthAngle(script_machine* machine, int argc, value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetAzimuthAngle(angle);
	return value();
}
value DxScript::Func_SetCameraElevationAngle(script_machine* machine, int argc, value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetElevationAngle(angle);
	return value();
}
value DxScript::Func_SetCameraYaw(script_machine* machine, int argc, value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetYaw(angle);
	return value();
}
value DxScript::Func_SetCameraPitch(script_machine* machine, int argc, value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetPitch(angle);
	return value();
}
value DxScript::Func_SetCameraRoll(script_machine* machine, int argc, value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera()->SetRoll(angle);
	return value();
}
value DxScript::Func_GetCameraX(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetCameraPosition().x;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraY(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetCameraPosition().y;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraZ(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetCameraPosition().z;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraFocusX(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetFocusPosition().x;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraFocusY(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetFocusPosition().y;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraFocusZ(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetFocusPosition().z;
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraRadius(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetRadius();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraAzimuthAngle(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetAzimuthAngle();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraElevationAngle(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetElevationAngle();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraYaw(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetYaw();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraPitch(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetPitch();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_GetCameraRoll(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera()->GetRoll();
	return value(machine->get_engine()->get_real_type(), res);
}
value DxScript::Func_SetCameraPerspectiveClip(script_machine* machine, int argc, value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	double clipNear = argv[0].as_real();
	double clipFar = argv[1].as_real();
	int width = graphics->GetScreenWidth();
	int height = graphics->GetScreenHeight();

	graphics->GetCamera()->SetProjectionMatrix(width, height, clipNear, clipFar);
	return value();
}

//Dx関数：カメラ2D
gstd::value DxScript::Func_Set2DCameraFocusX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float x = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetFocusX(x);
	return gstd::value();
}
gstd::value DxScript::Func_Set2DCameraFocusY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float y = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetFocusY(y);
	return gstd::value();
}
gstd::value DxScript::Func_Set2DCameraAngleZ(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float angle = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetAngleZ(angle);
	return gstd::value();
}
gstd::value DxScript::Func_Set2DCameraRatio(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float ratio = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetRatio(ratio);
	return gstd::value();
}
gstd::value DxScript::Func_Set2DCameraRatioX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float ratio = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetRatioX(ratio);
	return gstd::value();
}
gstd::value DxScript::Func_Set2DCameraRatioY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	float ratio = argv[0].as_real();
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->SetRatioY(ratio);
	return gstd::value();
}
gstd::value DxScript::Func_Reset2DCamera(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->GetCamera2D()->Reset();
	return gstd::value();
}
gstd::value DxScript::Func_Get2DCameraX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetFocusX();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value DxScript::Func_Get2DCameraY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetFocusY();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value DxScript::Func_Get2DCameraAngleZ(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetAngleZ();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value DxScript::Func_Get2DCameraRatio(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetRatio();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value DxScript::Func_Get2DCameraRatioX(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetRatioX();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value DxScript::Func_Get2DCameraRatioY(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	long double res = graphics->GetCamera2D()->GetRatioY();
	return value(machine->get_engine()->get_real_type(), res);
}

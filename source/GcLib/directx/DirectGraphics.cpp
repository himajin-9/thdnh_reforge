#include "../gstd/PlayProfile.hpp"
#include "../gstd/IntegerConversion.hpp"
#include"DirectGraphics.hpp"
#include "../gstd/StartupLog.hpp"
#include "PixelWindow.hpp"

#include"Texture.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//DirectGraphicsConfig
**********************************************************/
DirectGraphicsConfig::DirectGraphicsConfig()
{
	bShowWindow_ = true;
	widthScreen_ = 800;
	heightScreen_ = 600;
	bWindowed_ = true;
	bUseRef_ = false;
	colorMode_ = COLOR_MODE_32BIT;
	bUseTripleBuffer_ = true;
	bUseWaitTimer_ = false;
	bPseudoFullScreen_ = true;
}
DirectGraphicsConfig::~DirectGraphicsConfig()
{

}

/**********************************************************
//DirectGraphics
**********************************************************/
/**********************************************************
//DirectGraphics
**********************************************************/
DirectGraphics* DirectGraphics::thisBase_=NULL;

DirectGraphics::DirectGraphics()
{
	pDirect3D_ = NULL;
	pDevice_ = NULL;
	pBackSurf_ = NULL;
	pZBuffer_ = NULL;
	camera_ = new DxCamera();
	camera2D_ = new DxCamera2D();
}
DirectGraphics::~DirectGraphics()
{
	Logger::WriteTop(L"DirectGraphics：終了開始");

	if(pZBuffer_ != NULL)pZBuffer_->Release();
	if(pBackSurf_ != NULL)pBackSurf_->Release();
	if(pDevice_ != NULL)pDevice_->Release();
	if(pDirect3D_ != NULL)pDirect3D_->Release();
	thisBase_=NULL;
	Logger::WriteTop(L"DirectGraphics：終了完了");
}
bool DirectGraphics::Initialize(HWND hWnd)
{
	return this->Initialize(hWnd, config_);
}
bool DirectGraphics::Initialize(HWND hWnd, DirectGraphicsConfig& config)
{
	if(thisBase_ != NULL)return false;

	Logger::WriteTop(L"DirectGraphics：初期化");
	// Windows 11 D3D9On12 is opt-in. Resolve it dynamically for older runtimes.
	if(!config.IsReferenceEnable() &&
		GetFileAttributesW((PathProperty::GetModuleDirectory() + L"dx12.txt").c_str()) != INVALID_FILE_ATTRIBUTES)
	{
		StartupLog::Write("request D3D9On12\r\n");
		// Layout of D3D9ON12_ARGS in d3d9on12.h (absent from older SDKs).
		struct Args {
			BOOL enable;
			IUnknown* device;
			IUnknown* queues[2];
			UINT count;
			UINT nodeMask;
		};
		static_assert(sizeof(Args) == (sizeof(void*) == 8 ? 40 : 24), "D3D9On12 ABI");
		typedef IDirect3D9* (WINAPI *CreateOn12)(UINT, Args*, UINT);
		HMODULE module = GetModuleHandleW(L"d3d9.dll");
		auto create = module ? reinterpret_cast<CreateOn12>(GetProcAddress(module, "Direct3DCreate9On12")) : nullptr;
		Args args = {};
		args.enable = TRUE;
		if(create)pDirect3D_ = create(D3D_SDK_VERSION, &args, 1);
	}
	if(!pDirect3D_)
	{
		StartupLog::Write("Direct3DCreate9\r\n");
		pDirect3D_ = Direct3DCreate9(D3D_SDK_VERSION);
	}
	if(pDirect3D_==NULL)throw gstd::wexception(L"Direct3DCreate9失敗");

	config_ = config;
	wndStyleFull_ = WS_POPUP;
	wndStyleWin_ = WS_OVERLAPPEDWINDOW-WS_SIZEBOX;
	hAttachedWindow_ = hWnd;

	//FullScreenModeの設定
	ZeroMemory(&d3dppFull_,sizeof(D3DPRESENT_PARAMETERS));
	d3dppFull_.hDeviceWindow = hWnd;
	d3dppFull_.BackBufferWidth=config_.GetScreenWidth();
	d3dppFull_.BackBufferHeight=config_.GetScreenHeight();
	d3dppFull_.Windowed=FALSE;
	d3dppFull_.SwapEffect=D3DSWAPEFFECT_DISCARD;
	if(config_.GetColorMode()==DirectGraphicsConfig::COLOR_MODE_16BIT)d3dppFull_.BackBufferFormat=D3DFMT_R5G6B5;
	else d3dppFull_.BackBufferFormat=D3DFMT_X8R8G8B8;
	if(config_.IsTripleBufferEnable())d3dppFull_.BackBufferCount=1;
	else d3dppFull_.BackBufferCount=2;
	if(config_.IsWaitTimerEnable()==false)d3dppFull_.FullScreen_RefreshRateInHz=60;
	d3dppFull_.EnableAutoDepthStencil=TRUE;
	d3dppFull_.AutoDepthStencilFormat=D3DFMT_D16;
	d3dppFull_.MultiSampleType=D3DMULTISAMPLE_NONE;

	//WindowModeの設定
	D3DDISPLAYMODE dmode;
	HRESULT hrAdapt = pDirect3D_->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &dmode);
	ZeroMemory(&d3dppWin_,sizeof(D3DPRESENT_PARAMETERS));
	d3dppWin_.BackBufferWidth=config_.GetScreenWidth();
	d3dppWin_.BackBufferHeight=config_.GetScreenHeight();
	d3dppWin_.Windowed = TRUE;
	d3dppWin_.SwapEffect = D3DSWAPEFFECT_DISCARD;
	d3dppWin_.BackBufferFormat = D3DFMT_UNKNOWN;
	d3dppWin_.hDeviceWindow = hWnd;
	d3dppWin_.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

	if(config_.IsTripleBufferEnable())d3dppWin_.BackBufferCount=1;
	else d3dppWin_.BackBufferCount=2;
	d3dppWin_.EnableAutoDepthStencil=TRUE;
	d3dppWin_.AutoDepthStencilFormat=D3DFMT_D16;
	d3dppWin_.MultiSampleType=D3DMULTISAMPLE_NONE;

	if(!config_.IsWindowed())
	{//FullScreenMode
		::SetWindowLong(hWnd, GWL_STYLE, wndStyleFull_);
		::ShowWindow(hWnd, SW_SHOW);
	}

	int countAdapt = pDirect3D_->GetAdapterCount();

	D3DPRESENT_PARAMETERS d3dpp = config_.IsWindowed() ? d3dppWin_ : d3dppFull_;
	modeScreen_ = config_.IsWindowed() ? SCREENMODE_WINDOW : SCREENMODE_FULLSCREEN;
	HRESULT hrDevice = -1;
	if(config_.IsReferenceEnable())
	{
		hrDevice = pDirect3D_->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_REF, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING| D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE, &d3dpp, &pDevice_ );
	}
	else
	{
		D3DCAPS9 caps = {};
		pDirect3D_->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &caps);
		if(caps.VertexShaderVersion >= D3DVS_VERSION(2,0))
		{
			hrDevice = pDirect3D_->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE, &d3dpp, &pDevice_ );
			if(!FAILED(hrDevice))Logger::WriteTop(L"DirectGraphics：デバイス初期化完了->D3DCREATE_HARDWARE_VERTEXPROCESSING");
			if(FAILED(hrDevice))
			{
				hrDevice = pDirect3D_->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING| D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE, &d3dpp, &pDevice_ );
				if(!FAILED(hrDevice))Logger::WriteTop(L"DirectGraphics：デバイス初期化完了->D3DCREATE_SOFTWARE_VERTEXPROCESSING");
			}
		}
		else
		{
			hrDevice = pDirect3D_->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING| D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE, &d3dpp, &pDevice_ );
			if(!FAILED(hrDevice))Logger::WriteTop(L"DirectGraphics：デバイス初期化完了->D3DCREATE_SOFTWARE_VERTEXPROCESSING");
		}

		if(FAILED(hrDevice))
		{
			Logger::WriteTop(L"DirectGraphics：HEL動作します。おそらく正常動作しません。");
			hrDevice = pDirect3D_->CreateDevice( D3DADAPTER_DEFAULT, D3DDEVTYPE_REF, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING| D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE, &d3dpp, &pDevice_ );
		}

	}

	if(FAILED(hrDevice))
	{
		throw gstd::wexception(L"IDirect3DDevice9::CreateDevice失敗");
	}

	// Check the actual device, since Windows can choose the native D3D9 driver.
	const IID on12 = {0xe7fda234, 0xb589, 0x4049, {0x94, 0x0d, 0x88, 0x78, 0x97, 0x75, 0x31, 0xc8}};
	IUnknown* bridge = NULL;
	if(SUCCEEDED(pDevice_->QueryInterface(on12, reinterpret_cast<void**>(&bridge))))
	{
		if(PlayProfile::requested)PlayProfile::on12 = true;
		StartupLog::Write("D3D9On12 active\r\n");
		bridge->Release();
	}
	else StartupLog::Write("D3D9 active\r\n");

	if(FAILED(pDevice_->GetRenderTarget(0, &pBackSurf_)) || !pBackSurf_ ||
		FAILED(pDevice_->GetDepthStencilSurface(&pZBuffer_)) || !pZBuffer_)
		throw wexception(L"Cannot get initial D3D surfaces");

	thisBase_ = this;

	if(camera2D_ != NULL)
		camera2D_->Reset();
	_InitializeDeviceState();

	if(BeginScene())EndScene();

	Logger::WriteTop(L"DirectGraphics：初期化完了");
	return true;
}

void DirectGraphics::_ReleaseDxResource()
{
	if(textureTarget_ != NULL){
		pDevice_->SetRenderTarget(0, pBackSurf_);
		pDevice_->SetDepthStencilSurface(pZBuffer_);
		textureTarget_ = NULL;
	}
	if(pZBuffer_){pZBuffer_->Release();pZBuffer_ = NULL;}
	if(pBackSurf_){pBackSurf_->Release();pBackSurf_ = NULL;}
	for(auto listener : listListener_)listener->ReleaseDirectGraphics();
}
bool DirectGraphics::_RestoreDxResource()
{
	if(FAILED(pDevice_->GetRenderTarget(0, &pBackSurf_)) || !pBackSurf_ ||
		FAILED(pDevice_->GetDepthStencilSurface(&pZBuffer_)) || !pZBuffer_){
		if(pBackSurf_){pBackSurf_->Release();pBackSurf_ = NULL;}
		if(pZBuffer_){pZBuffer_->Release();pZBuffer_ = NULL;}
		return false;
	}
	auto next = listListener_.begin();
	try{
		for(; next != listListener_.end(); ++next)(*next)->RestoreDirectGraphics();
		_InitializeDeviceState();
		return true;
	}catch(...){
		// A failing listener unwinds its own partial allocation.
		while(next != listListener_.begin())(*--next)->ReleaseDirectGraphics();
		pBackSurf_->Release(); pBackSurf_ = NULL;
		pZBuffer_->Release(); pZBuffer_ = NULL;
		return false;
	}
}
bool DirectGraphics::_ResetDevice(int mode)
{
	if(deviceState_ == UNAVAILABLE || deviceState_ == RESETTING)return false;
	lastAttempt_ = GetTickCount();
	HRESULT level = pDevice_->TestCooperativeLevel();
	if(level == D3DERR_DEVICELOST){
		if(deviceState_ == READY)deviceState_ = LOST;
		return false;
	}
	if(FAILED(level) && level != D3DERR_DEVICENOTRESET){
		Logger::WriteTop(StringUtility::Format(L"TestCooperativeLevel failed: %08x", level));
		deviceState_ = UNAVAILABLE;
		return false;
	}
	bool release = deviceState_ != RELEASED;
	deviceState_ = RESETTING; // Reset can dispatch nested window messages.
	try{
		if(release)_ReleaseDxResource();
		D3DPRESENT_PARAMETERS params = mode == SCREENMODE_FULLSCREEN ? d3dppFull_ : d3dppWin_;
		HRESULT hr = pDevice_->Reset(&params);
		if(FAILED(hr)){
			if(release)Logger::WriteTop(StringUtility::Format(L"D3D Reset failed: %08x", hr));
			if(hr == D3DERR_DRIVERINTERNALERROR || hr == E_OUTOFMEMORY || hr == D3DERR_OUTOFVIDEOMEMORY){
				deviceState_ = UNAVAILABLE;
				return false;
			}
			deviceState_ = RELEASED;
			return false;
		}
		if(!_RestoreDxResource())throw wexception(L"D3D resources unavailable");
		deviceState_ = READY;
		return true;
	}catch(...){
		Logger::WriteTop(L"D3D resource recovery failed; rendering stopped");
		deviceState_ = UNAVAILABLE;
		return false;
	}
}
void DirectGraphics::_Restore()
{
	_ResetDevice(config_.IsPseudoFullScreen() ? SCREENMODE_WINDOW : modeScreen_);
}
bool DirectGraphics::PrepareFrame()
{
	if(deviceState_ == UNAVAILABLE)throw wexception(L"Direct3D device recovery failed");
	if(deviceState_ != READY && GetTickCount() - lastAttempt_ >= 100)_Restore();
	return deviceState_ == READY;
}
void DirectGraphics::_InitializeDeviceState()
{	
	D3DXMATRIX viewMat;
	D3DXMATRIX persMat;
	if(camera_ != NULL)
	{
		camera_->UpdateDeviceWorldViewMatrix();
	}
	else
	{
		D3DVECTOR viewFrom = D3DXVECTOR3(100,300,-500);
		D3DXMatrixLookAtLH(&viewMat,(D3DXVECTOR3*)&viewFrom,&D3DXVECTOR3(0,0,0),&D3DXVECTOR3(0,1,0));
	}
	D3DXMatrixPerspectiveFovLH(&persMat, D3DXToRadian(45.0), 
		(float)config_.GetScreenWidth()/(float)config_.GetScreenHeight(),10, 2000);

	pDevice_->SetTransform(D3DTS_VIEW,&viewMat);
	pDevice_->SetTransform(D3DTS_PROJECTION,&persMat);

	SetCullingMode(D3DCULL_NONE);
	pDevice_->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
	pDevice_->SetRenderState(D3DRS_AMBIENT, RGB(192, 192, 192));
	SetLightingEnable(true);

	D3DVECTOR dir;
	dir.x = -1;
	dir.y = -1;
	dir.z = -1;
	SetDirectionalLight(dir);

	SetBlendMode(MODE_BLEND_ALPHA);


//αテスト
	SetAlphaTest(true, 0, D3DCMP_GREATER);

//Zテスト
	SetZBufferEnable(false);
	SetZWriteEnalbe(false);

//Filter
	SetTextureFilter(MODE_TEXTURE_FILTER_LINEAR);

//ViewPort
	ResetViewPort();
}
void DirectGraphics::AddDirectGraphicsListener(DirectGraphicsListener* listener)
{
	std::list<DirectGraphicsListener*>::iterator itr;
	for(itr=listListener_.begin(); itr!=listListener_.end();itr++)
	{
		if((*itr) == listener)return;
	}	
	listListener_.push_back(listener);
}
void DirectGraphics::RemoveDirectGraphicsListener(DirectGraphicsListener* listener)
{
	std::list<DirectGraphicsListener*>::iterator itr;
	for(itr=listListener_.begin(); itr!=listListener_.end();itr++)
	{
		if((*itr) != listener)continue;
		listListener_.erase(itr);
		break;
	}	
}
bool DirectGraphics::BeginScene(bool bClear)
{
	if(deviceState_ != READY)return false;
	if(bClear)ClearRenderTarget();
	HRESULT hr = pDevice_->BeginScene();
	if(FAILED(hr)){
		deviceState_ = LOST;
		return false;
	}
	camera_->UpdateDeviceWorldViewMatrix();
	return true;
}
void DirectGraphics::EndScene()
{
	if(deviceState_ != READY)return;
	if(FAILED(pDevice_->EndScene()) || FAILED(pDevice_->Present(NULL,NULL,NULL,NULL)))
		deviceState_ = LOST;
}
void DirectGraphics::ClearRenderTarget()
{
	if(deviceState_ != READY)return;
	int width = GetScreenWidth();
	int height = GetScreenWidth();
	D3DRECT rcDest={0, 0, width, height};
	if(textureTarget_ == NULL)
	{
		pDevice_->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0,0,0), 1.0,0);
	}
	else
	{
		pDevice_->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, D3DCOLOR_ARGB(0,0,0,0), 1.0,0);
	}
}
void DirectGraphics::ClearRenderTarget(RECT rect)
{
	if(deviceState_ != READY)return;
	D3DRECT rcDest={rect.left, rect.top, rect.right, rect.bottom};
	if(textureTarget_ == NULL)
	{
		pDevice_->Clear(1, &rcDest, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0,0,0), 1.0,0);
	}
	else
	{
		pDevice_->Clear(1, &rcDest, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, D3DCOLOR_ARGB(0,0,0,0), 1.0,0);
	}
}
bool DirectGraphics::SetRenderTarget(gstd::ref_count_ptr<Texture> texture)
{
	if(deviceState_ != READY)return false;
	IDirect3DSurface9* color = texture == NULL ? pBackSurf_ : texture->GetD3DSurface();
	IDirect3DSurface9* depth = texture == NULL ? pZBuffer_ : texture->GetD3DZBuffer();
	if(!color || !depth)return false;
	if(FAILED(pDevice_->SetRenderTarget(0, color)) || FAILED(pDevice_->SetDepthStencilSurface(depth))){
		deviceState_ = LOST;
		return false;
	}
	textureTarget_ = texture;
	_InitializeDeviceState();
	return true;
}
void DirectGraphics::SetLightingEnable(bool bEnable)
{
	pDevice_->SetRenderState(D3DRS_LIGHTING, bEnable);
}
void DirectGraphics::SetSpecularEnable(bool bEnable)
{
	pDevice_->SetRenderState(D3DRS_SPECULARENABLE, bEnable);
}
void DirectGraphics::SetCullingMode(DWORD mode)
{
	pDevice_->SetRenderState(D3DRS_CULLMODE, mode);
}
void DirectGraphics::SetShadingMode(DWORD mode)
{
	pDevice_->SetRenderState(D3DRS_SHADEMODE, mode);
}
void DirectGraphics::SetZBufferEnable(bool bEnable)
{
	pDevice_->SetRenderState(D3DRS_ZENABLE, bEnable);
}
void DirectGraphics::SetZWriteEnalbe(bool bEnable)
{
	pDevice_->SetRenderState(D3DRS_ZWRITEENABLE, bEnable);
}
void DirectGraphics::SetAlphaTest(bool bEnable, DWORD ref, D3DCMPFUNC func)
{
	pDevice_->SetRenderState(D3DRS_ALPHATESTENABLE, bEnable);
	if(bEnable)
	{
		pDevice_->SetRenderState(D3DRS_ALPHAFUNC, func);
		pDevice_->SetRenderState(D3DRS_ALPHAREF, ref);
	}
}
void DirectGraphics::SetBlendMode(DWORD mode, int stage)
{
	switch(mode)
	{
		case MODE_BLEND_NONE://なし
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			break;
		case MODE_BLEND_ALPHA://αで半透明合成
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_MODULATE);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
			break;
		case MODE_BLEND_ADD_RGB://RGBで加算合成
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ONE);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
			break;
		case MODE_BLEND_ADD_ARGB://αで加算合成
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_MODULATE); //ARG1とARG2のα値を乗算してα値を取得します。
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG1,D3DTA_TEXTURE); //テクスチャのα値
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_DIFFUSE); //頂点のα値
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE); //ARG1とARG2のカラーの値を乗算します。
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG1,D3DTA_TEXTURE); //テクスチャのカラー
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG2,D3DTA_DIFFUSE); //頂点のカラー
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			pDevice_->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
			break;
		case MODE_BLEND_MULTIPLY://乗算合成

			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ZERO);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_SRCCOLOR);
//			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_DESTCOLOR);
//			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ZERO);
/*
			pDevice_->SetTextureStageState(stage,D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage,D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ZERO);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_SRCCOLOR);
*/
			break;
/*
		case MODE_BLEND_SUBTRACT://減算合成
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ONE);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
			break;
*/
		case MODE_BLEND_SUBTRACT://減算合成
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_MODULATE); //ARG1とARG2のα値を乗算してα値を取得します。
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG1,D3DTA_TEXTURE); //テクスチャのα値
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_DIFFUSE); //頂点のα値
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE); //ARG1とARG2のカラーの値を乗算します。
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG1,D3DTA_TEXTURE); //テクスチャのカラー
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG2,D3DTA_DIFFUSE); //頂点のカラー
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
			pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
			break;

		case MODE_BLEND_SHADOW://影描画用
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_CURRENT);
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ZERO);
			pDevice_->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCCOLOR);
			break;
		case MODE_BLEND_INV_DESTRGB://描画先色反転合成
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAOP,D3DTOP_MODULATE); //ARG1とARG2のα値を乗算してα値を取得します。
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG1,D3DTA_TEXTURE); //テクスチャのα値
			pDevice_->SetTextureStageState(stage, D3DTSS_ALPHAARG2,D3DTA_DIFFUSE); //頂点のα値
			pDevice_->SetTextureStageState(stage, D3DTSS_COLOROP,D3DTOP_MODULATE); //ARG1とARG2のカラーの値を乗算します。
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG1,D3DTA_TEXTURE); //テクスチャのカラー
			pDevice_->SetTextureStageState(stage, D3DTSS_COLORARG2,D3DTA_DIFFUSE); //頂点のカラー
			pDevice_->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
			pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
			pDevice_->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
			break;
	}
	// 減算半透明合成
	//pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
	//pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	//pDevice_->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// ハイライト(覆い焼き)
	//pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	//pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
	//pDevice_->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE); 
	
	// リバース(反転)
	//pDevice_->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	//pDevice_->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
	//pDevice_->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
}
void DirectGraphics::SetFillMode(DWORD mode)
{
	pDevice_->SetRenderState(D3DRS_FILLMODE, mode); 
}
void DirectGraphics::SetFogEnable(bool bEnable)
{
	pDevice_->SetRenderState(D3DRS_FOGENABLE, bEnable ? TRUE : FALSE);
}
bool DirectGraphics::IsFogEnable()
{
	DWORD fog = FALSE;
	pDevice_->GetRenderState(D3DRS_FOGENABLE, &fog);
	bool res = fog == TRUE;
	return res;
}
void DirectGraphics::SetVertexFog(bool bEnable, D3DCOLOR color, float start, float end)
{
	SetFogEnable(bEnable);
	pDevice_->SetRenderState(D3DRS_FOGCOLOR,color);
	pDevice_->SetRenderState(D3DRS_FOGVERTEXMODE,D3DFOG_LINEAR);
	pDevice_->SetRenderState(D3DRS_FOGSTART,*(DWORD*)(&start));
	pDevice_->SetRenderState(D3DRS_FOGEND,*(DWORD*)(&end));
}
void DirectGraphics::SetPixelFog(bool bEnable, D3DCOLOR color, float start, float end)
{
}
void DirectGraphics::SetTextureFilter(DWORD mode, int stage)
{
	switch(mode)
	{
		case MODE_TEXTURE_FILTER_NONE:
			pDevice_->SetSamplerState(stage, D3DSAMP_MINFILTER, D3DTEXF_NONE);
			pDevice_->SetSamplerState(stage, D3DSAMP_MAGFILTER, D3DTEXF_NONE);
			break;
		case MODE_TEXTURE_FILTER_POINT:
			pDevice_->SetSamplerState(stage, D3DSAMP_MINFILTER, D3DTEXF_POINT);
			pDevice_->SetSamplerState(stage, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
			break;
		case MODE_TEXTURE_FILTER_LINEAR:
			pDevice_->SetSamplerState(stage, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			pDevice_->SetSamplerState(stage, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			break;
	}
}
DWORD DirectGraphics::GetTextureFilter(int stage)
{
	int res = MODE_TEXTURE_FILTER_NONE;
	DWORD mode;
	pDevice_->GetSamplerState(stage, D3DSAMP_MINFILTER, &mode);
	switch(mode)
	{
		case D3DTEXF_NONE:res = MODE_TEXTURE_FILTER_NONE;break;
		case D3DTEXF_POINT:res = MODE_TEXTURE_FILTER_POINT;break;
		case D3DTEXF_LINEAR:res = MODE_TEXTURE_FILTER_LINEAR;break;
	}
	return res;
}
void DirectGraphics::SetDirectionalLight(D3DVECTOR& dir)
{
	D3DLIGHT9 light;
	ZeroMemory(&light, sizeof(D3DLIGHT9));
	light.Type = D3DLIGHT_DIRECTIONAL;
	light.Diffuse.r = 0.5f;
	light.Diffuse.g = 0.5f;
	light.Diffuse.b = 0.5f;
	light.Ambient.r = 0.5f;
	light.Ambient.g = 0.5f;
	light.Ambient.b = 0.5f;
	light.Direction = dir;
	pDevice_->SetLight(0, &light);
	pDevice_->LightEnable(0, TRUE);
}
void DirectGraphics::SetViewPort(int x, int y, int width, int height)
{
	D3DVIEWPORT9 viewPort;
	ZeroMemory(&viewPort,sizeof(D3DVIEWPORT9));
	viewPort.X = x;
	viewPort.Y = y;
	viewPort.Width = width;
	viewPort.Height = height;
	viewPort.MinZ = 0.0f;
	viewPort.MaxZ = 1.0f;
	pDevice_->SetViewport(&viewPort);
}
void DirectGraphics::ResetViewPort()
{
	SetViewPort(0, 0, GetScreenWidth(), GetScreenHeight());
}
int DirectGraphics::GetScreenWidth()
{
	return config_.GetScreenWidth();
}
int DirectGraphics::GetScreenHeight()
{
	return config_.GetScreenHeight();
}
double DirectGraphics::GetScreenWidthRatio()
{
	RECT rect = {};
	::GetClientRect(hAttachedWindow_, &rect);
	return (double)rect.right / config_.GetScreenWidth();
}
double DirectGraphics::GetScreenHeightRatio()
{
	RECT rect = {};
	::GetClientRect(hAttachedWindow_, &rect);
	return (double)rect.bottom / config_.GetScreenHeight();
}
POINT DirectGraphics::GetMousePosition()
{
	POINT res = {0, 0};
	GetCursorPos(&res);
	ScreenToClient(hAttachedWindow_, &res);

	RECT client = {};
	::GetClientRect(hAttachedWindow_, &client);
	res.x = PixelWindow::MouseCoordinate(res.x, client.right, config_.GetScreenWidth());
	res.y = PixelWindow::MouseCoordinate(res.y, client.bottom, config_.GetScreenHeight());
	return res;
}
void DirectGraphics::SaveBackSurfaceToFile(std::wstring path)
{
	RECT rect = {0, 0, config_.GetScreenWidth(), config_.GetScreenHeight()};
	LPDIRECT3DSURFACE9 pBackSurface = NULL;
	if(deviceState_ != READY || FAILED(pDevice_->GetRenderTarget(0, &pBackSurface)) || !pBackSurface)return;
	D3DXSaveSurfaceToFile(path.c_str(), D3DXIFF_BMP, 
							pBackSurface, NULL, &rect );
	pBackSurface->Release();
}
bool DirectGraphics::IsPixelShaderSupported(int major, int minor)
{
	D3DCAPS9 caps = {};
	pDevice_->GetDeviceCaps(&caps);
	bool res = caps.PixelShaderVersion >= D3DPS_VERSION(major, minor);
	return res;
}

/**********************************************************
//DirectGraphicsPrimaryWindow
**********************************************************/
DirectGraphicsPrimaryWindow::DirectGraphicsPrimaryWindow()
{

}
DirectGraphicsPrimaryWindow::~DirectGraphicsPrimaryWindow()
{

}
void DirectGraphicsPrimaryWindow::_PauseDrawing()
{
//	gstd::Application::GetBase()->SetActive(false);
	// ウインドウのメニューバーを描画する
	::DrawMenuBar(hWnd_);
	// ウインドウのフレームを描画する
	::RedrawWindow(hWnd_, NULL, NULL, RDW_FRAME);
}
void DirectGraphicsPrimaryWindow::_RestartDrawing()
{
	gstd::Application::GetBase()->SetActive(true);
}
bool DirectGraphicsPrimaryWindow::Initialize()
{
	this->Initialize(config_);
	return true;
}
bool DirectGraphicsPrimaryWindow::Initialize(DirectGraphicsConfig& config)
{
	config_ = config;
	HINSTANCE hInst = ::GetModuleHandle(NULL);
	{
		std::wstring nameClass = L"DirectGraphicsPrimaryWindow";
		WNDCLASSEX wcex;
		ZeroMemory(&wcex,sizeof(wcex));
		wcex.cbSize=sizeof(WNDCLASSEX); 
//		wcex.style=CS_HREDRAW|CS_VREDRAW;
		wcex.lpfnWndProc=(WNDPROC)WindowBase::_StaticWindowProcedure;
		wcex.hInstance=hInst;
		wcex.hIcon=NULL;
		wcex.hCursor=LoadCursor(NULL, IDC_ARROW);
		wcex.hbrBackground=(HBRUSH)(COLOR_WINDOW+2);
		wcex.lpszMenuName=NULL;
		wcex.lpszClassName=nameClass.c_str();
		wcex.hIconSm=NULL;
		::RegisterClassEx(&wcex);

		int wWidth = config.GetScreenWidth();
		int wHeight = config.GetScreenHeight();
		SIZE frame = PixelWindow::Frame(NULL);
		wWidth += frame.cx;
		wHeight += frame.cy;

		hWnd_=::CreateWindow(wcex.lpszClassName,
			L"",
			WS_OVERLAPPEDWINDOW-WS_SIZEBOX,
			0,0,wWidth,wHeight,NULL,NULL,hInst,NULL);
	}


	HWND hWndGraphics = NULL;
	if(config.IsPseudoFullScreen())
	{
		//擬似フルスクリーンの場合は、子ウィンドウにDirectGraphicsを配置する
		std::wstring nameClass = L"DirectGraphicsPrimaryWindow.Child";
		WNDCLASSEX wcex;
		ZeroMemory(&wcex,sizeof(wcex));
		wcex.cbSize=sizeof(WNDCLASSEX); 
		wcex.style=CS_HREDRAW|CS_VREDRAW;
		wcex.lpfnWndProc=(WNDPROC)WindowBase::_StaticWindowProcedure;
		wcex.hInstance=hInst;
		wcex.hCursor=LoadCursor(NULL, IDC_ARROW);
		wcex.hbrBackground=(HBRUSH)(COLOR_WINDOW+2);
		wcex.lpszClassName=nameClass.c_str();
		::RegisterClassEx(&wcex);

		int screenWidth = config_.GetScreenWidth();
		int screenHeight = config_.GetScreenHeight();
   		HWND hWnd = ::CreateWindow(wcex.lpszClassName,
			L"",
			WS_CHILD | WS_VISIBLE,
			0,0,screenWidth,screenHeight,hWnd_,NULL,hInst,NULL);
		wndGraphics_.Attach(hWnd);

		hWndGraphics = hWnd;
	}
	else
	{
		if(config.IsShowWindow())
			::ShowWindow(hWnd_, SW_SHOW);
		hWndGraphics = hWnd_;
	}
	::UpdateWindow(hWnd_);
	this->Attach(hWnd_);

//Windowを画面の中央に移動
	RECT drect,mrect;
	HWND hDesk=::GetDesktopWindow();
	::GetWindowRect(hDesk, &drect);
	::GetWindowRect(hWnd_, &mrect);
	int tWidth=mrect.right-mrect.left;
	int tHeight=mrect.bottom-mrect.top;
	int left=drect.right/2-tWidth/2;
	int top=drect.bottom/2-tHeight/2;
	::MoveWindow(hWnd_,left,top,tWidth,tHeight,TRUE);

	DirectGraphics::Initialize(hWndGraphics, config);

	return true;
}

LRESULT DirectGraphicsPrimaryWindow::_WindowProcedure(HWND hWnd,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_CLOSE:
		{
			::DestroyWindow(hWnd);
			return FALSE;
		}
		case WM_DESTROY:
		{
			::PostQuitMessage(0);
			return FALSE;
		}
		case WM_ACTIVATEAPP:
		{
			if((BOOL)wParam)
				_RestartDrawing();
			else
				_PauseDrawing();
			return FALSE;
		}
		case WM_ENTERMENULOOP:
		{
			//メニューが選択されたら動作を停止する
			_PauseDrawing();
			return FALSE;
		}
		case WM_EXITMENULOOP:
		{
			//メニューの選択が解除されたら動作を再開する
			_RestartDrawing();
			return FALSE;
		}
		case WM_SIZE:
		{
			if(wndGraphics_.GetWindowHandle() != NULL)
			{
				RECT rect;
				::GetClientRect(hWnd, &rect);
				SIZE fit = PixelWindow::Fit(rect.right, rect.bottom, config_.GetScreenWidth(), config_.GetScreenHeight());
				int width = fit.cx;
				int height = fit.cy;
				int wX = (rect.right - width) / 2;
				int wY = (rect.bottom - height) / 2;
				wndGraphics_.SetBounds(wX, wY, width, height);
			}

			return FALSE;
		}
		case WM_DPICHANGED:
		{
			if((::GetWindowLong(hWnd, GWL_STYLE) & WS_POPUP) == 0)
			{
				RECT client = {};
				::GetClientRect(hWnd, &client);
				RECT* suggested = reinterpret_cast<RECT*>(lParam);
				SIZE frame = PixelWindow::Frame(hWnd, LOWORD(wParam));
				::SetWindowPos(hWnd, NULL, suggested->left, suggested->top,
					client.right + frame.cx, client.bottom + frame.cy, SWP_NOACTIVATE | SWP_NOZORDER);
			}
			return FALSE;
		}
		case WM_GETMINMAXINFO:
		{
			MINMAXINFO* info = (MINMAXINFO*)lParam;
			SIZE frame = PixelWindow::Frame(hWnd);
			SIZE fit = PixelWindow::Fit(GetSystemMetrics(SM_CXFULLSCREEN), GetSystemMetrics(SM_CYFULLSCREEN),
				config_.GetScreenWidth(), config_.GetScreenHeight());
			info->ptMaxSize.x = fit.cx + frame.cx;
			info->ptMaxSize.y = fit.cy + frame.cy;
			return FALSE;
		}
		case WM_KEYDOWN:
		{
			switch(wParam)
			{
				case VK_F12:
					::PostMessage(hWnd,WM_CLOSE,0,0);
					break;
			}
			return FALSE;
		}
		case WM_SYSCHAR:
		{
			if(wParam==VK_RETURN)
				this->ChangeScreenMode();
			return FALSE;
		}
	}
	return _CallPreviousWindowProcedure(hWnd, uMsg, wParam, lParam);
}

void DirectGraphicsPrimaryWindow::ChangeScreenMode()
{
	if(deviceState_ != READY)return;
	if(!config_.IsPseudoFullScreen())
	{
		if(modeScreen_ == SCREENMODE_WINDOW)
		{
			int screenWidth = config_.GetScreenWidth();
			int screenHeight = config_.GetScreenHeight();
			int wWidth = ::GetSystemMetrics(SM_CXFULLSCREEN);
			int wHeight = ::GetSystemMetrics(SM_CYFULLSCREEN);
			bool bFullScreenEnable = screenWidth <= wWidth && screenHeight <= wHeight;
			if(!bFullScreenEnable)
			{
				std::wstring log = StringUtility::Format(
					L"this display cannot change full screen : display[%d-%d] screen[%d-%d]", wWidth, wHeight, screenWidth, screenHeight);
				Logger::WriteTop(log);
				return;
			}
		}

		Application::GetBase()->SetActive(true);

		int next = modeScreen_ == SCREENMODE_FULLSCREEN ? SCREENMODE_WINDOW : SCREENMODE_FULLSCREEN;
		if(!_ResetDevice(next))return;

		if(modeScreen_ == SCREENMODE_FULLSCREEN)
		{
			::SetWindowLong(hAttachedWindow_, GWL_STYLE, wndStyleWin_);
			::ShowWindow(hAttachedWindow_, SW_SHOW);

			//Windowを画面の中央に移動
			SIZE frame = PixelWindow::Frame(hAttachedWindow_);
			SetBounds(0, 0, config_.GetScreenWidth() + frame.cx, config_.GetScreenHeight() + frame.cy);
			MoveWindowCenter();

			::SetWindowPos(hAttachedWindow_,HWND_NOTOPMOST,
				0,0,0,0,
				SWP_NOSIZE|SWP_NOMOVE|SWP_NOREDRAW|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_NOSENDCHANGING );

			modeScreen_ = SCREENMODE_WINDOW;
			while(::ShowCursor(TRUE)<0){};//マウスカーソルを出現させる
		}
		else
		{
			::SetWindowLong(hAttachedWindow_, GWL_STYLE, wndStyleFull_);
			::ShowWindow(hAttachedWindow_, SW_SHOW);
			modeScreen_ = SCREENMODE_FULLSCREEN;
		}

	}
	else
	{
		if(modeScreen_ == SCREENMODE_FULLSCREEN)
		{
			::SetWindowLong(hWnd_, GWL_STYLE, wndStyleWin_);
			::ShowWindow(hWnd_, SW_SHOW);

			//Windowを画面の中央に移動
			SIZE frame = PixelWindow::Frame(hWnd_);
			int width = config_.GetScreenWidth();
			int height = config_.GetScreenHeight();
			SIZE fit = PixelWindow::Fit(min(width, GetSystemMetrics(SM_CXFULLSCREEN)),
				min(height, GetSystemMetrics(SM_CYFULLSCREEN)), width, height);
			SetBounds(0, 0, fit.cx + frame.cx, fit.cy + frame.cy);
			MoveWindowCenter();

			modeScreen_ = SCREENMODE_WINDOW;
		}
		else
		{
			RECT rect;
			GetWindowRect(GetDesktopWindow(), &rect);
			::SetWindowLong(hWnd_, GWL_STYLE, wndStyleFull_);
			::ShowWindow(hWnd_, SW_SHOW);
			::MoveWindow(hWnd_, 0, 0, rect.right, rect.bottom, TRUE);

			modeScreen_ = SCREENMODE_FULLSCREEN;
		}
	}

}

/**********************************************************
//DxCamera
**********************************************************/
DxCamera::DxCamera()
{
	Reset();
}
DxCamera::~DxCamera()
{

}
void DxCamera::Reset()
{
	radius_ = 500;
	angleAzimuth_ = 15;
	angleElevation_ = 45;
	pos_.x = 0;
	pos_.y = 0;
	pos_.z = 0;

	yaw_ = 0;
	pitch_ = 0;
	roll_ = 0;

	clipNear_ = 10;
	clipFar_ = 2000;
}

D3DXVECTOR3 DxCamera::GetCameraPosition()
{
	D3DXVECTOR3 res;
	res.x = pos_.x + (float)(radius_*cos(D3DXToRadian(angleElevation_))*cos(D3DXToRadian(angleAzimuth_)));
	res.y = pos_.y + (float)(radius_*sin(D3DXToRadian(angleElevation_)));
	res.z = pos_.z + (float)(radius_*cos(D3DXToRadian(angleElevation_))*sin(D3DXToRadian(angleAzimuth_)));
	return res;
}
D3DXMATRIX DxCamera::GetMatrixLookAtLH()
{
	D3DXMATRIX res;
	D3DXVECTOR3 posCamera = GetCameraPosition();

	D3DXVECTOR3 vCameraUp(0, 1, 0);
	{
		D3DXQUATERNION qRot(0, 0, 0, 1.0f);
		D3DXQuaternionRotationYawPitchRoll(&qRot, 
			Math::DegreeToRadian(yaw_), Math::DegreeToRadian(pitch_), Math::DegreeToRadian(roll_));
		D3DXMATRIX matRot;
		D3DXMatrixRotationQuaternion(&matRot, &qRot);
		D3DXVec3TransformCoord((D3DXVECTOR3*)&vCameraUp, (D3DXVECTOR3*)&vCameraUp, &matRot);
	}
	
	D3DXVECTOR3 posTo = pos_;
	{
		D3DXMATRIX matTrans1;
		D3DXMatrixTranslation(&matTrans1, -posCamera.x, -posCamera.y, -posCamera.z);
		D3DXMATRIX matTrans2;
		D3DXMatrixTranslation(&matTrans2, posCamera.x, posCamera.y, posCamera.z);

		float pitch = pitch_;

		D3DXQUATERNION qRot(0, 0, 0, 1.0f);
		D3DXQuaternionRotationYawPitchRoll(&qRot, 
			Math::DegreeToRadian(yaw_), Math::DegreeToRadian(pitch_), Math::DegreeToRadian(0));
		D3DXMATRIX matRot;
		D3DXMatrixRotationQuaternion(&matRot, &qRot);

		D3DXMATRIX mat;
		mat = matTrans1 * matRot * matTrans2;
		D3DXVec3TransformCoord((D3DXVECTOR3*)&posTo, (D3DXVECTOR3*)&posTo, &mat);
	}

	D3DXMatrixLookAtLH(&res, &posCamera, &posTo, &vCameraUp);
	return res;
}
void DxCamera::UpdateDeviceWorldViewMatrix()
{
	DirectGraphics* graph = DirectGraphics::GetBase();
	if(graph == NULL)return;
	IDirect3DDevice9* device = graph->GetDevice();

	D3DXMATRIX matView = GetMatrixLookAtLH();
	device->SetTransform(D3DTS_VIEW, &matView);
}
void DxCamera::SetProjectionMatrix(float width, float height, float posNear, float posFar)
{
	DirectGraphics* graph = DirectGraphics::GetBase();
	if(graph == NULL)return;
	IDirect3DDevice9* device = graph->GetDevice();

	D3DXMatrixPerspectiveFovLH(&matProjection_, D3DXToRadian(45.0), 
		width/height, posNear, posFar);

	if(clipNear_ < 1)clipNear_ = 1;
	if(clipFar_ < 1)clipFar_ = 1;
	clipNear_ = posNear;
	clipFar_ = posFar;

/*
	ref_count_ptr<DxCamera2D> camera2D = graph->GetCamera2D();
	D3DXVECTOR2 pos = camera2D->GetLeftTopPosition();
	double ratio = camera2D->GetRatio();
	D3DXMATRIX matScale;
	D3DXMatrixScaling(&matScale, ratio, ratio, 1.0);
	D3DXMATRIX matTrans;
	D3DXMatrixTranslation(&matTrans, pos.x / width, pos.y / height, 0);

	persMat = persMat * matScale;
	persMat = persMat * matTrans;
*/


}
void DxCamera::UpdateDeviceProjectionMatrix()
{
	DirectGraphics* graph = DirectGraphics::GetBase();
	if(graph == NULL)return;
	IDirect3DDevice9* device = graph->GetDevice();
	device->SetTransform(D3DTS_PROJECTION, &matProjection_);
}
D3DXVECTOR2 DxCamera::TransformCoordinateTo2D(D3DXVECTOR3 pos)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	IDirect3DDevice9* device = graphics->GetDevice();
	int width = graphics->GetConfigData().GetScreenWidth();
	int height = graphics->GetConfigData().GetScreenHeight();

	D3DXMATRIX matView;
	device->GetTransform(D3DTS_VIEW, &matView);
	D3DXMATRIX matPers;
	device->GetTransform(D3DTS_PROJECTION, &matPers);

	D3DXMATRIX mat = matView * matPers;
	D3DXVECTOR4 vect;
	vect.x = pos.x;
	vect.y = pos.y;
	vect.z = pos.z;
	vect.w = 1;

	float vx = vect.x;
	float vy = vect.y;
	float vz = vect.z;

	vect.x=(vx*mat._11)+(vy*mat._21)+(vz*mat._31)+mat._41;
	vect.y=(vx*mat._12)+(vy*mat._22)+(vz*mat._32)+mat._42;
	vect.z=(vx*mat._13)+(vy*mat._23)+(vz*mat._33)+mat._43;
	vect.w=(vx*mat._14)+(vy*mat._24)+(vz*mat._34)+mat._44;

	if(vect.w>0)
	{
		vect.x = width/2+(vect.x/vect.w)*width/2; 
		vect.y = height/2-(vect.y/vect.w)*height/2; // Ｙ方向は上が正となるため
	}

	D3DXVECTOR2 res(vect.x, vect.y);
	return res;
}

/**********************************************************
//DxCamera2D
**********************************************************/
DxCamera2D::DxCamera2D()
{
	pos_.x = 400;
	pos_.y = 300;
	ratioX_ = 1.0;
	ratioY_ = 1.0;
	angleZ_ = 0;
	bEnable_ = false;
}
DxCamera2D::~DxCamera2D()
{
}
void DxCamera2D::Reset()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	int width = graphics->GetScreenWidth();
	int height = graphics->GetScreenHeight();
	if(posReset_ == NULL)
	{
		pos_.x = width / 2;
		pos_.y = height / 2;
	}
	else
	{
		pos_.x = posReset_->x;
		pos_.y = posReset_->y;
	}
	ratioX_ = 1.0;
	ratioY_ = 1.0;
	SetRect(&rcClip_, 0, 0, width, height);

	angleZ_=0;
}
D3DXVECTOR2 DxCamera2D::GetLeftTopPosition()
{
	return GetLeftTopPosition(pos_, ratioX_, ratioY_, rcClip_);
}
D3DXVECTOR2 DxCamera2D::GetLeftTopPosition(D3DXVECTOR2 focus, double ratio)
{
	return GetLeftTopPosition(focus, ratio, ratio);
}
D3DXVECTOR2 DxCamera2D::GetLeftTopPosition(D3DXVECTOR2 focus, double ratioX, double ratioY)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	int width = graphics->GetScreenWidth();
	int height = graphics->GetScreenHeight();
	RECT rcClip;
	ZeroMemory(&rcClip, sizeof(RECT));
	rcClip.right = width;
	rcClip.bottom = height;
	return GetLeftTopPosition(focus, ratioX, ratioY, rcClip);
}
D3DXVECTOR2 DxCamera2D::GetLeftTopPosition(D3DXVECTOR2 focus, double ratioX, double ratioY, RECT rcClip)
{
	// Widen the subtraction before halving, preserving odd-pixel truncation.
	const int halfWidth = static_cast<int>((static_cast<long long>(rcClip.right) - rcClip.left) / 2);
	const int halfHeight = static_cast<int>((static_cast<long long>(rcClip.bottom) - rcClip.top) / 2);
	const int cx = rcClip.left + halfWidth;
	const int cy = rcClip.top + halfHeight;
	const int dx = gstd::ClampInt32(focus.x - cx);
	const int dy = gstd::ClampInt32(focus.y - cy);

	D3DXVECTOR2 res;
	res.x = cx - dx * ratioX;
	res.y = cy - dy * ratioY;
	res.x -= halfWidth * ratioX;
	res.y -= halfHeight * ratioY;
	return res;
}

D3DXMATRIX DxCamera2D::GetMatrix()
{
	D3DXVECTOR2 pos = GetLeftTopPosition();
	D3DXMATRIX matScale;
	D3DXMatrixScaling(&matScale, ratioX_, ratioY_, 1.0);
	D3DXMATRIX matTrans;
	D3DXMatrixTranslation(&matTrans, pos.x, pos.y, 0);

	D3DXMATRIX matAngleZ;
	D3DXMatrixIdentity(&matAngleZ);
	if(angleZ_ != 0)
	{
		D3DXMATRIX matTransRot1;
		D3DXMatrixTranslation(&matTransRot1, -GetFocusX() + pos.x, -GetFocusY() + pos.y, 0);
		D3DXMATRIX matRot;
		D3DXMatrixRotationYawPitchRoll(&matRot, 0, 0, D3DXToRadian(angleZ_));
		D3DXMATRIX matTransRot2;
		D3DXMatrixTranslation(&matTransRot2, GetFocusX() - pos.x, GetFocusY() - pos.y, 0);
		matAngleZ = matTransRot1 * matRot * matTransRot2;
	}

	D3DXMATRIX mat;
	D3DXMatrixIdentity(&mat);
	mat = mat * matScale;
	mat = mat * matAngleZ;
	mat = mat * matTrans;
	return mat;
}

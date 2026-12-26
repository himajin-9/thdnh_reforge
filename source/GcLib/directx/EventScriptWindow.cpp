#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//EventWindowManager
**********************************************************/
EventWindowManager::EventWindowManager(EventEngine* engine)
{
	engine_ = engine;
	bVisibleText_ = true;
}
bool EventWindowManager::Initialize()
{
	//セーブボタン

	//ロードボタン

	//キャプチャレイヤ
	layerCapture_ = new EventMouseCaptureLayer();
	AddWindow(layerCapture_);

	//テキストウィンドウ
	wndText_ = new EventTextWindow();
	AddWindow(wndText_);

	//ログウィンドウ
	wndLog_ = new EventLogWindow();
	AddWindow(wndLog_);
	wndLog_->SetWindowEnable(false);
	wndLog_->SetWindowVisible(false);

	//名前ウィンドウ
	wndName_ = new EventNameWindow();

	return true;
}
void EventWindowManager::Work()
{
	layerCapture_->ClearEvent();
	DxWindowManager::Work();
}
void EventWindowManager::Render()
{
	DxWindowManager::Render();
}
void EventWindowManager::Read(gstd::RecordBuffer& record)
{
	//名前欄
	std::wstring name = record.GetRecordAsStringW("name");
	wndName_->SetText(name);
}
void EventWindowManager::Write(gstd::RecordBuffer& record)
{
	//名前欄
	std::wstring name = wndName_->GetText();
	record.SetRecordAsStringW("name", name);
}

//EventMouseCaptureLayer
void EventMouseCaptureLayer::AddedManager()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	RECT rect={0, 0, graphics->GetScreenWidth(), graphics->GetScreenHeight()};
	SetWindowRect(rect);
}
void EventMouseCaptureLayer::DispatchedEvent(gstd::ref_count_ptr<DxWindowEvent> event)
{
	gstd::ref_count_ptr<DxWindow> window = event->GetSourceWindow();
	if(window != NULL && window->GetID() == GetID())
	{
		if(event->HasEventType(DxWindowEvent::TYPE_MOUSE_LEFT_CLICK))
		{
			event_ = event;
		}
	}
}
void EventMouseCaptureLayer::ClearEvent()
{
	event_ = NULL;
}

//EventWindow
bool EventWindow::IsWindowVisible()
{
	bool res = DxWindow::IsWindowVisible();
	if(bApplyVisibleText_)
	{
		res &= _GetManager()->IsTextVisible();
	}
	return res;
}

//EventWindow
bool EventButton::IsWindowVisible()
{
	bool res = DxButton::IsWindowVisible();
	if(bApplyVisibleText_)
	{
		res &= _GetManager()->IsTextVisible();
	}
	return res;
}

//EventTextWindow
EventTextWindow::EventTextWindow()
{
	dxText_ = new DxText();
	dxText_->SetFontType(Font::MINCHOH);
	dxText_->SetFontColorTop(D3DCOLOR_ARGB(255,255,255,255));
	dxText_->SetFontColorBottom(D3DCOLOR_ARGB(255,255,255,255));
	dxText_->SetFontBorderType(directx::DxFont::BORDER_SHADOW);
	dxText_->SetFontBorderColor(D3DCOLOR_ARGB(255,32,32,32));
	dxText_->SetFontBorderWidth(2);
	dxText_->SetLinePitch(20);
	dxText_->SetFontSize(24);
	dxText_->SetFontBold(true);

	ZeroMemory(&rcMargin_, sizeof(RECT));
	rcMargin_.left = 16;
	rcMargin_.top = 16;
	rcMargin_.right = 16;
}
void EventTextWindow::AddedManager()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	RECT rect={0, 440, graphics->GetScreenWidth(), 600};
	SetWindowRect(rect);

	ref_count_ptr<Sprite2D> sprite = new Sprite2D();
	sprite->SetColorRGB(D3DCOLOR_ARGB(255, 64, 64, 64));
	sprite->SetAlpha(192);
	SetFrameSprite(sprite);
}
void EventTextWindow::Render()
{
	_RenderFrame();

	EventEngine* engine = _GetManager()->GetEngine();
	gstd::ref_count_ptr<EventText> textEvent = engine->GetEventText();
	RECT rect = GetWindowRect();
	dxText_->SetPosition(rect.left + rcMargin_.left, rect.top + rcMargin_.top);
	dxText_->SetMaxWidth(rect.right-rect.left - rcMargin_.left - rcMargin_.right);
	dxText_->SetMaxHeight(INT_MAX);
	dxText_->SetText(textEvent->GetText());
	gstd::ref_count_ptr<DxTextInfo> textInfo = dxText_->GetTextInfo();

	bool bVoice = textEvent->IsVoiceText();
	textInfo->SetAutoIndent(bVoice);

	int maxHeight = rect.bottom - rect.top - rcMargin_.top - rcMargin_.bottom;
	dxText_->SetMaxHeight(maxHeight );
	int countLine = textInfo->GetLineCount();
	int heightTotal = 0;
	int lineEnd = countLine;
	int lineStart = lineEnd;
	for(int iLine = countLine-1; iLine >= 0 ; iLine--)
	{
		gstd::ref_count_ptr<DxTextLine> lineText = textInfo->GetTextLine(iLine);
		heightTotal += lineText->GetHeight() + dxText_->GetLinePitch();
		if(heightTotal > maxHeight-8)
			break;
		lineStart--;
	}
	textInfo->SetValidStartLine(max(lineStart, 1));
	textInfo->SetValidEndLine(lineEnd);
	dxText_->Render(textInfo);
}
bool EventTextWindow::IsWait()
{
	EventEngine* engine = _GetManager()->GetEngine();
	gstd::ref_count_ptr<EventScriptCodeExecuter> executer = engine->GetActiveCodeExecuter();
	return dynamic_cast<EventScriptCodeExecuter_WaitClick*>(executer.GetPointer()) != NULL;
}
//EventNameWindow
EventNameWindow::EventNameWindow()
{
	text_ = new DxText();
	text_->SetFontType(Font::MINCHOH);
	text_->SetFontColorTop(D3DCOLOR_ARGB(255,255,255,255));
	text_->SetFontColorBottom(D3DCOLOR_ARGB(255,255,255,255));
	text_->SetFontBorderType(directx::DxFont::BORDER_SHADOW);
	text_->SetFontBorderColor(D3DCOLOR_ARGB(255,32,32,32));
	text_->SetFontBorderWidth(2);
	text_->SetLinePitch(20);
	text_->SetFontSize(28);
	text_->SetFontBold(true);
	SetAlpha(0);
}
void EventNameWindow::Work()
{
	DxWindow::Work();
	int alpha = GetAlpha();
	if(text_->GetText().size() == 0)
	{
		alpha = max(0, alpha - 8);
	}
	else alpha = 255;
	SetAlpha(alpha);
}
void EventNameWindow::Render()
{
	DxWindow::Render();
	if(text_->GetText().size() > 0)
		RenderText();
}
void EventNameWindow::RenderText()
{
	int sizeFont = text_->GetFontSize();
	RECT rect = GetAbsoluteWindowRect();
	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	text_->SetMaxWidth(width);
	text_->SetHorizontalAlignment(DxText::ALIGNMENT_CENTER);
	text_->SetPosition(rect.left, rect.top + (height - sizeFont) / 2 - 2);
	text_->Render();
}

//EventLogWindow
EventLogWindow::EventLogWindow() : posMin_(0)
{
	pos_ = 0;
	dxText_ = new DxText();
	dxText_->SetFontType(Font::MINCHOH);
	dxText_->SetFontColorTop(D3DCOLOR_ARGB(255,255,255,255));
	dxText_->SetFontColorBottom(D3DCOLOR_ARGB(255,255,255,255));
	dxText_->SetFontBorderType(directx::DxFont::BORDER_SHADOW);
	dxText_->SetFontBorderColor(D3DCOLOR_ARGB(255,32,32,32));
	dxText_->SetFontBorderWidth(2);
	dxText_->SetLinePitch(20);
	dxText_->SetFontSize(24);
	dxText_->SetFontBold(true);
}
void EventLogWindow::AddedManager()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	RECT rect={20, 20, graphics->GetScreenWidth() - 20, 580};
	SetWindowRect(rect);

	ref_count_ptr<Sprite2D> sprite = new Sprite2D();
	sprite->SetColorRGB(D3DCOLOR_ARGB(255, 64, 64, 64));
	sprite->SetAlpha(192);
	SetFrameSprite(sprite);
}
void EventLogWindow::Work()
{
	if(!IsWindowEnable())return;

	EventEngine* engine = _GetManager()->GetEngine();
	DirectInput* input = DirectInput::GetBase();
	gstd::ref_count_ptr<EventLogText> log = engine->GetEventLogText();
	int count = log->GetInfoCount();

	bool bChange = false;
	int mouseZ = input->GetMouseMoveZ();
	if(mouseZ > 0)
		pos_ = min(count - 1, pos_ + 1);
	else if(mouseZ < 0)
	{
		if(pos_ == posMin_ || count == 0)bChange = true;
		else pos_ = max(posMin_, pos_ - 1);
	}

	if(input->GetMouseState(DI_MOUSE_RIGHT) == KEY_PULL)bChange = true;

	if(bChange)
		engine->SetState(EventEngine::STATE_RUN);
}
void EventLogWindow::Render()
{
	_RenderFrame();

	EventEngine* engine = _GetManager()->GetEngine();
	gstd::ref_count_ptr<EventLogText> log = engine->GetEventLogText();
	if(log->GetInfoCount() == 0)return;

	int countInfo = log->GetInfoCount();
	RECT rect = GetWindowRect();
	int left = rect.left + 16;
	int top = rect.top + 16;
	int maxHeight = rect.bottom - rect.top - 32;

	std::list<int> listHeight;
	std::list<gstd::ref_count_ptr<DxTextInfo> > listInfo;
	int heightTotal = 0;
	for(int iInfo = pos_  ; iInfo >= 0 ; iInfo --)
	{
		gstd::ref_count_ptr<DxTextInfo> textInfo = log->GetTextInfo(iInfo);

		int height = 0;
		int countLine = textInfo->GetLineCount();
		for(int iLine = 0; iLine < countLine ; iLine++)
		{
			gstd::ref_count_ptr<DxTextLine> lineText = textInfo->GetTextLine(iLine);
			height += lineText->GetHeight() + dxText_->GetLinePitch();
		}

		listHeight.push_back(height);
		listInfo.push_back(textInfo);

		heightTotal += height;
		if(heightTotal > dxText_->GetMaxHeight())
			break;
	}

	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->SetViewPort(left, top, rect.right - rect.left, maxHeight);
	std::list<int>::iterator itrHeight = listHeight.begin();;
	std::list<gstd::ref_count_ptr<DxTextInfo> >::iterator itrInfo = listInfo.begin();
	for(; itrInfo != listInfo.end() ; itrInfo++, itrHeight++)
	{
		gstd::ref_count_ptr<DxTextInfo> textInfo = (*itrInfo);
		dxText_->SetPosition(left, top);
		dxText_->SetMaxHeight(maxHeight);
		dxText_->Render(textInfo);
		top += *itrHeight;
	}
	graphics->ResetViewPort();
}
void EventLogWindow::ResetPosition()
{
	//1ページ以下のときの位置を調べる
	EventEngine* engine = _GetManager()->GetEngine();
	gstd::ref_count_ptr<EventLogText> log = engine->GetEventLogText();

	RECT rect = GetWindowRect();
	int left = rect.left + 16;
	int top = rect.top + 16;
	dxText_->SetMaxWidth(rect.right-rect.left - 32);

	int countInfo = log->GetInfoCount();
	posMin_ = 0;
	int heightTotal = 0;
	for(int iInfo =  0 ; iInfo < countInfo ; iInfo ++)
	{
		gstd::ref_count_ptr<DxTextInfo> textInfo = log->GetTextInfo(iInfo);

		int height = 0;
		int countLine = textInfo->GetLineCount();
		for(int iLine = 0; iLine < countLine ; iLine++)
		{
			gstd::ref_count_ptr<DxTextLine> lineText = textInfo->GetTextLine(iLine);
			height += lineText->GetHeight() + dxText_->GetLinePitch();
		}

		heightTotal += height;
		if(heightTotal > dxText_->GetMaxHeight())
			break;
		posMin_++;
	}

	posMin_ = min(posMin_-1, countInfo - 1);
	pos_ = posMin_;
}
//EventText
bool EventText::IsVoiceText()
{
	bool res = false;
	if(text_.size() >= 2)
	{
		std::wstring str = text_.substr(0, 2);
		res = str.find(L"「") != std::wstring::npos;
	}
	return res;
}

//EventLogText
EventLogText::EventLogText(EventEngine* engine)
{
	max_ = 100;
	engine_ = engine;
}
EventLogText::~EventLogText()
{
}
void EventLogText::Add(std::string text, std::string name)
{
	text += EventScriptScanner::TAG_START + EventScriptScanner::TAG_NEW_LINE + EventScriptScanner::TAG_END +
		"--------------------------------";
	EventLogWindow* wnd = engine_->GetWindowManager()->GetLogWindow().GetPointer();
//	RECT rect = wnd->GetWindowRect();
	ref_count_ptr<DxText> renderer = wnd->GetRenderer();

	DxText dxText;
	dxText.Copy(*renderer.GetPointer());
/*
	dxText.SetFont(renderer->GetFont());
//	dxText.SetFontBorderType(directx::DxFont::BORDER_FULL);
//	dxText.SetFontBorderWidth(2);
	dxText.SetLinePitch(renderer->GetLinePitch());
	dxText.SetFontSize(renderer->GetFontSize());
	dxText.SetFontBold(false);
	dxText.SetPosition(renderer->GetPosition());
	dxText.SetMaxWidth(renderer->GetMaxWidth());
*/
	dxText.SetMaxHeight(INT_MAX);

	std::wstring wText = StringUtility::ConvertMultiToWide(text);
	dxText.SetText(wText);

	gstd::ref_count_ptr<DxTextInfo> info = dxText.GetTextInfo();
	listInfo_.insert(listInfo_.begin(), info);

	if(listInfo_.size() >= max_)
		listInfo_.pop_back();
}

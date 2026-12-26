#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//EventScriptSource
//コンパイルされたイベントスクリプトコード
**********************************************************/
EventScriptSource::EventScriptSource()
{
}
EventScriptSource::~EventScriptSource()
{
	code_.clear();
	event_.clear();
}
void EventScriptSource::AddCode(gstd::ref_count_ptr<EventScriptCode> code)
{
	code_.push_back(code);
}
gstd::ref_count_ptr<EventScriptBlock_Main> EventScriptSource::GetEventBlock(std::string name)
{
	if(event_.find(name) == event_.end())return NULL;
	return event_[name];
}


/**********************************************************
//EventScriptCompiler
**********************************************************/
EventScriptCompiler::EventScriptCompiler()
{

}
EventScriptCompiler::~EventScriptCompiler()
{
}
void EventScriptCompiler::_ParseBlock(ref_count_ptr<EventScriptCode> blockStartCode)
{
	while(scan_->HasNext())
	{
		EventScriptToken& tok = scan_->Next();
		int typeToken = tok.GetType();
		if(typeToken == EventScriptToken::TK_TEXT)
		{
			std::string element = tok.GetElement();
			element = StringUtility::ReplaceAll(element, "\r", "");
			element = StringUtility::ReplaceAll(element, "\n", "");
			element = StringUtility::ReplaceAll(element, "\t", "");
			if(element.size() == 0 || element=="")continue;
			ref_count_ptr<EventScriptCode_Text> code = new EventScriptCode_Text();
			code->SetLine(scan_->GetCurrentLine());
			code->SetText(element);
			source_->AddCode(code);
		}
		else if(typeToken == EventScriptScanner::TOKEN_TAG_START)
		{
			scan_->Next();
			ref_count_ptr<EventScriptCode> res = _ParseTag(blockStartCode);
			if(res != NULL)
			{
				source_->AddCode(res);
			}
		}

/*
		for(int iCode = 0 ; iCode < source_->code_.size() ; iCode++)
		{
			gstd::ref_count_ptr<EventScriptCode> code = source_->code_[iCode];
			std::string log = StringUtility::Format("code:type[%d] line[%d]", code->GetType(), code->GetLine());
			Logger::WriteTop(log);
		}
		Logger::WriteTop("");
*/
	}


}
ref_count_ptr<EventScriptCode> EventScriptCompiler::_ParseTag(ref_count_ptr<EventScriptCode> blockStartCode)
{
	ref_count_ptr<EventScriptCode> res = NULL;
	EventScriptToken& tok = scan_->GetToken();
	std::string element = tok.GetElement();
	if(element == "event_block_start")
	{
		int pos = source_->GetCodeCount();
		ref_count_ptr<EventScriptBlock_Main> block = new EventScriptBlock_Main();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "name")
			{
				std::string name = value.GetString();
				block->SetName(name);
			}
		}
		block->SetStartPosition(pos);
		std::vector<ref_count_ptr<EventScriptBlock> > blocks;
		blocks.push_back(block);
		block_.push_back(blocks);
	}
	else if(element == "event_block_end")
	{
		int pos = source_->GetCodeCount();
		std::vector<ref_count_ptr<EventScriptBlock> > blocks = *block_.rbegin();
		block_.pop_back();
		ref_count_ptr<EventScriptBlock_Main> block = ref_count_ptr<EventScriptBlock_Main>::DownCast(blocks[0]);

		block->SetEndPosition(pos-1);
		block->SetReturnPosition(EventScriptBlock::POS_NULL);

		std::string name = block->GetName();
		source_->event_[name] = block;
	}
	else if(element == EventScriptScanner::TAG_NEW_LINE)
	{
		res = new EventScriptCode_NextLine();
	}
	else if(element == EventScriptCode::TAG_WAIT_CLICK)
	{
		res = new EventScriptCode_WaitClick();
	}
	else if(element == EventScriptCode::TAG_WAIT_NEXT_PAGE)
	{
		res = new EventScriptCode_WaitNextPage();
	}
	else if(element == EventScriptCode::TAG_WAIT_TIME)
	{
		EventScriptCode_WaitTime* code = new EventScriptCode_WaitTime();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "frame")
			{
				code->SetTime(value.GetElement());
			}
			else if(key == "skip")
			{
				code->SetSkipEnable(value.GetBoolean());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_CLEAR_MESSAGE)
	{
		res = new EventScriptCode_ClearMessage();
	}
	else if(element == EventScriptCode::TAG_NAME)
	{
		EventScriptCode_Name* code = new EventScriptCode_Name();
		std::vector<char>::iterator pos = scan_->GetCurrentPointer();
		EventScriptToken tok = scan_->Next();
		int type = tok.GetType();
		if(type == EventScriptScanner::TOKEN_TAG_END)
		{
			//scan_->SetCurrentPointer(pos);
		}
		else if(type == EventScriptToken::TK_STRING || type == EventScriptToken::TK_ID)
		{
			std::string name = tok.GetElement();
			code->SetName(name);
		}
		else
		{
			std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
			std::map<std::string, EventScriptToken>::iterator itr;
			for(itr=mapElement.begin();itr!=mapElement.end();itr++)
			{
				std::string key = itr->first;
				EventScriptToken value = itr->second;
				if(key == "name")
				{
					code->SetName(value.GetElement());
				}
			}
		}

		res = code;
	}
	else if(element == EventScriptCode::TAG_TRANSITION)
	{
		EventScriptCode_Transition* code = new EventScriptCode_Transition();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "type")
			{
				int type = EventScriptCode_Transition::TRANS_NONE;
				std::string strTrans = value.GetElement();
				if(strTrans=="fade")type=EventScriptCode_Transition::TRANS_FADE;
				code->SetTransType(type);
			}
			else if(key == "frame")
			{
				code->SetFrame(value.GetElement());
			}
			else if(key == "path")
			{
				code->SetPath(value.GetElement());
				code->SetTransType(EventScriptCode_Transition::TRANS_SCRIPT);
			}
			else if(key == "method")
			{
				code->SetMethod(value.GetElement());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_VISIBLE_TEXT)
	{
		EventScriptCode_VisibleText* code = new EventScriptCode_VisibleText();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "visible")
			{
				code->SetVisible(value.GetBoolean());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_VAR)
	{
		EventScriptCode_Var* code = new EventScriptCode_Var();
		std::string name = scan_->Next().GetElement();
		scan_->CheckType(scan_->Next(), EventScriptToken::TK_EQUAL);
		std::string value = _GetNextTagElement();

		if(value[0] == '"' && value[value.size()-1] == '"')
			value = StringUtility::ReplaceAll(value, "\"", "\\\"", 1, CheckedCount(value.size()) - 1);
		scan_->CheckType(scan_->Next(), EventScriptScanner::TOKEN_TAG_END);
		code->SetName(name);
		code->SetValue(value);
		res = code;
	}
	else if(element == EventScriptCode::TAG_EVAL)
	{
		EventScriptCode_Eval* code = new EventScriptCode_Eval();
		std::string name = scan_->Next().GetElement();
		scan_->CheckType(scan_->Next(), EventScriptToken::TK_EQUAL);
		std::string value = _GetNextTagElement();
		scan_->CheckType(scan_->Next(), EventScriptScanner::TOKEN_TAG_END);
		code->SetName(name);
		code->SetValue(value);
		res = code;
	}
	else if(element == EventScriptCode::TAG_SYSVAL)
	{
		EventScriptCode_SysVal* code = new EventScriptCode_SysVal();
		std::string name = scan_->Next().GetElement();
		scan_->CheckType(scan_->Next(), EventScriptToken::TK_EQUAL);
		std::string value = _GetNextTagElement();
		scan_->CheckType(scan_->Next(), EventScriptScanner::TOKEN_TAG_END);
		code->SetName(name);
		code->SetValue(value);
		res = code;
	}
	else if(element == EventScriptCode::TAG_OUTPUT)
	{
		EventScriptCode_Output* code = new EventScriptCode_Output();
		scan_->CheckIdentifer(scan_->Next(), "msg");
		scan_->CheckType(scan_->Next(), EventScriptToken::TK_EQUAL);
		std::string value = _GetNextTagElement();
		scan_->CheckType(scan_->Next(), EventScriptScanner::TOKEN_TAG_END);
		code->SetValue(value);
		res = code;
	}
	else if(element == EventScriptCode::TAG_IMAGE)
	{
		EventScriptCode_Image* code = new EventScriptCode_Image();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "id")code->SetObjectIdentifier(value.GetElement());
			else if(key == "path")
			{
				if(value.GetType() == EventScriptToken::TK_STRING)
					code->SetPath(value.GetString());
				else
					code->SetPath(value.GetElement());
			}
			else if(key == "layer")
			{
				int layer = 0;
				std::string strLayer = value.GetElement();
				if(strLayer == "fore")layer = EventImage::LAYER_FOREGROUND;
				else if(strLayer == "back")layer = EventImage::LAYER_BACKGROUND;
				else layer = value.GetInteger();
				code->SetLayer(layer);
			}
			else if(key == "pri")code->SetPriority(value.GetElement());
			else if(key == "visible")code->SetVisible(value.GetElement());
			else if(key == "trans")code->SetTransition(value.GetElement());
			else if(key == "left_dest")code->SetLeftDestPoint(value.GetElement());
			else if(key == "top_dest")code->SetTopDestPoint(value.GetElement());
			else if(key == "wait")code->SetWaitEnd(value.GetElement());
			else if(key == "delete")
			{

			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_BGM || element == EventScriptCode::TAG_SE)
	{
		EventScriptCode_Sound* code = new EventScriptCode_Sound();
		if(element == EventScriptCode::TAG_BGM)code->SetSoundType(EventSound::TYPE_BGM);
		else code->SetSoundType(EventSound::TYPE_SE);

		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "path")
			{
				if(value.GetType() == EventScriptToken::TK_STRING)
					code->SetPath(value.GetString());
				else
					code->SetPath(value.GetElement());
			}
			else if(key == "delete")
			{

			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_IF || element == EventScriptCode::TAG_ELSEIF)
	{
		ref_count_ptr<EventScriptCode_If> code = new EventScriptCode_If();
		int pos = source_->GetCodeCount();
		code->SetStartPosition(pos + 1);
		std::string param = _GetNextTagElement();
		if(param.size() != 0)
		{
			code->SetParameter(param);
		}

		if(element == EventScriptCode::TAG_IF)
		{
			std::vector<ref_count_ptr<EventScriptBlock> > blocks;
			blocks.push_back(code);
			block_.push_back(blocks);
		}
		else if(element == EventScriptCode::TAG_ELSEIF)
		{
			std::vector<ref_count_ptr<EventScriptBlock> > &blocks = *block_.rbegin();
			ref_count_ptr<EventScriptCode_If> preIf = ref_count_ptr<EventScriptCode_If>::DownCast(*blocks.rbegin());
			preIf->SetNextElsePosition(pos);

			blocks.push_back(code);
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_ENDIF)
	{
		int pos = source_->GetCodeCount();
		std::vector<ref_count_ptr<EventScriptBlock> > &blocks = *block_.rbegin();
		for(int iIf = 0 ; iIf < blocks.size() ; iIf++)
		{
			ref_count_ptr<EventScriptCode_If> block = ref_count_ptr<EventScriptCode_If>::DownCast(blocks[iIf]);
			int posEnd = pos;
			if(iIf < blocks.size() - 1)
			{
				ref_count_ptr<EventScriptCode_If> next = ref_count_ptr<EventScriptCode_If>::DownCast(blocks[iIf + 1]);
				posEnd = next->GetStartPosition() - 2;
			}
			else
			{
				posEnd = pos - 1;
			}
			block->SetEndPosition(posEnd);
			block->SetReturnPosition(pos);
		}
		block_.pop_back();
	}
	else if(element == EventScriptCode::TAG_GOSUB || element == EventScriptCode::TAG_GOTO)
	{
		EventScriptCode_Jump* code = new EventScriptCode_Jump();
		code->SetGosub(element == EventScriptCode::TAG_GOSUB);

		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "path")
			{
				code->SetPath(value.GetElement());
			}
			else if(key == "name")
			{
				code->SetName(value.GetElement());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_SCRIPT)
	{
		EventScriptCode_Script* code = new EventScriptCode_Script();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "path")
			{
				code->SetPath(value.GetElement());
			}
			else if(key == "method")
			{
				code->SetMethod(value.GetElement());
			}
			else if(key == "wait")
			{
				if(value.GetType() == EventScriptToken::TK_STRING)
					code->SetWaitEnd(value.GetString());
				else
					code->SetWaitEnd(value.GetElement());
			}
			else if(key == "target")
			{
				if(value.GetType() == EventScriptToken::TK_STRING)
					code->SetTargetId(value.GetString());
				else
					code->SetTargetId(value.GetElement());
			}
			else if(key == "code")
			{
				code->SetCode(value.GetElement());
			}
			else if(key == "id")
			{
				code->SetId(value.GetString());
			}
			else if(key == "delete")
			{
				code->SetEndScript(true);
			}
			else if(key.find("arg") != std::string::npos)
			{
				if(key == "arg")code->SetArgument(0, value.GetElement());
				else
				{
					std::string str = StringUtility::ReplaceAll(key, "arg", "");
					int index = StringUtility::ToInteger(str);
					code->SetArgument(index, value.GetElement());
				}
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_SCRIPT_END)
	{
		EventScriptCode_Script* code = new EventScriptCode_Script();
		code->SetEndScript(true);
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "path")
			{
				code->SetPath(value.GetElement());
			}
			else if(key == "method")
			{
				code->SetMethod(value.GetElement());
			}
			else if(key == "id")
			{
				code->SetId(value.GetString());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_END)
	{
		EventScriptCode_End* code = new EventScriptCode_End();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "arg")
			{
				code->SetArgument(value.GetString());
			}
		}
		res = code;
	}
	else if(element == EventScriptCode::TAG_BATTLE)
	{
		EventScriptCode_Battle* code = new EventScriptCode_Battle();
		std::map<std::string, EventScriptToken> mapElement = _GetAllTagElement();
		std::map<std::string, EventScriptToken>::iterator itr;
		for(itr=mapElement.begin();itr!=mapElement.end();itr++)
		{
			std::string key = itr->first;
			EventScriptToken value = itr->second;
			if(key == "path")
			{
				if(value.GetType() == EventScriptToken::TK_STRING)
					code->SetPath(value.GetString());
				else
					code->SetPath(value.GetElement());
			}
		}
		res = code;
	}
	else
	{
		std::string text = EventScriptScanner::TAG_START + element + " ";
		ref_count_ptr<EventScriptCode_Text> code = new EventScriptCode_Text();
		text += _GetNextTagElement();
		scan_->CheckType(scan_->Next(), EventScriptScanner::TOKEN_TAG_END);
		text += EventScriptScanner::TAG_END;
		code->SetText(text);
		res = code;
	}

	if(res != NULL)
	{
		int line = scan_->GetCurrentLine();
		res->SetLine(line);
	}

	return res;
}
std::map<std::string, EventScriptToken> EventScriptCompiler::_GetAllTagElement()
{
	std::map<std::string, EventScriptToken> res;
	std::vector<char>::iterator pos = scan_->GetCurrentPointer();
	while(true)
	{
		pos = scan_->GetCurrentPointer();
		EventScriptToken& tok = scan_->Next();
		if(tok.GetType() == EventScriptScanner::TOKEN_TAG_END)break;
		std::string key = tok.GetElement();
		tok = scan_->Next();
		if(tok.GetType() != EventScriptToken::TK_EQUAL)
		{
			res[key] = EventScriptToken();
			if(tok.GetType() == EventScriptScanner::TOKEN_TAG_END)break;
			continue;
		}

		tok = scan_->Next();
		res[key] = tok;
	}
	scan_->SetCurrentPointer(pos);
	scan_->SetTagScanEnable(true);
	return res;
}
std::string EventScriptCompiler::_GetNextTagElement()
{
	return _GetNextTagElement(EventScriptScanner::TOKEN_TAG_END);
}
std::string EventScriptCompiler::_GetNextTagElement(int type)
{
	std::string res = "";
	std::vector<char>::iterator pos = scan_->GetCurrentPointer();
	while(true)
	{
		pos = scan_->GetCurrentPointer();
		EventScriptToken& tok = scan_->Next();
		if(tok.GetType() == type)break;
		if(tok.GetType() == EventScriptToken::TK_NEWLINE)continue;
		if(tok.GetType() == EventScriptScanner::TOKEN_TAG_END)break;
		res += tok.GetElement();
	}
	scan_->SetCurrentPointer(pos);
	scan_->SetTagScanEnable(true);
	return res;
}
gstd::ref_count_ptr<EventScriptSource> EventScriptCompiler::Compile()
{
	FileManager* fileManager = FileManager::GetBase();
	ref_count_ptr<FileReader> reader = fileManager->GetFileReader(path_);
	if(reader == NULL || !reader->Open())
	{
		Logger::WriteTop(ErrorUtility::GetFileNotFoundErrorMessage(path_));
		return {};
	}

	int size = reader->GetFileSize();
	std::vector<char> text;
	text.resize(size+1);
	reader->Read(&text[0], size);
	text[size] = '\0';

	scan_ = new EventScriptScanner(text);
	source_ = new EventScriptSource();

	try
	{
		_ParseBlock(NULL);
	}
	catch(gstd::wexception& e)
	{
		int line = scan_->GetCurrentLine();
		throw gstd::wexception(StringUtility::Format(L"%s line[%d]", e.what(), line).c_str());
	}

	return source_;
}

/**********************************************************
//EventScriptBlock
**********************************************************/
const std::string EventScriptBlock::BLOCK_GLOBAL = "global";

/**********************************************************
//EventScriptCode
**********************************************************/
const std::string EventScriptCode::TAG_WAIT_CLICK = "l";
const std::string EventScriptCode::TAG_WAIT_NEXT_PAGE = "p";
const std::string EventScriptCode::TAG_WAIT_TIME = "wait";
const std::string EventScriptCode::TAG_CLEAR_MESSAGE = "cm";
const std::string EventScriptCode::TAG_NAME = "nm";
const std::string EventScriptCode::TAG_TRANSITION = "trans";
const std::string EventScriptCode::TAG_VISIBLE_TEXT = "vw";
const std::string EventScriptCode::TAG_VAR = "var";
const std::string EventScriptCode::TAG_EVAL = "eval";
const std::string EventScriptCode::TAG_SYSVAL = "sysval";
const std::string EventScriptCode::TAG_OUTPUT = "output";
const std::string EventScriptCode::TAG_IMAGE = "image";
const std::string EventScriptCode::TAG_BGM = "bgm";
const std::string EventScriptCode::TAG_SE = "se";
const std::string EventScriptCode::TAG_IF = "if";
const std::string EventScriptCode::TAG_ELSEIF = "elseif";
const std::string EventScriptCode::TAG_ENDIF = "endif";
const std::string EventScriptCode::TAG_GOSUB = "gosub";
const std::string EventScriptCode::TAG_GOTO = "goto";
const std::string EventScriptCode::TAG_SCRIPT = "script";
const std::string EventScriptCode::TAG_SCRIPT_END = "script_end";
const std::string EventScriptCode::TAG_END = "end";
const std::string EventScriptCode::TAG_BATTLE = "battle";

const std::string EventScriptCode::STRING_INVALID = "__VALUE_INVALID__";

EventScriptCode::EventScriptCode()
{
	line_ = -1;
	type_ = TYPE_UNKNOWN;
}
EventScriptCode::~EventScriptCode()
{
}

//EventScriptCode_Text
EventScriptCode_Text::EventScriptCode_Text()
{
	type_ = TYPE_TEXT;
}

//EventScriptCode_NextLine
EventScriptCode_NextLine::EventScriptCode_NextLine()
{
	type_ = TYPE_NEXT_LINE;
}
std::string EventScriptCode_NextLine::GetCodeText()
{
	return EventScriptScanner::TAG_START + EventScriptScanner::TAG_NEW_LINE + EventScriptScanner::TAG_END;
}

//EventScriptCode_WaitClick
EventScriptCode_WaitClick::EventScriptCode_WaitClick()
{
	type_ = TYPE_WAIT_CLICK;
}

//EventScriptCode_WaitTime
EventScriptCode_WaitTime::EventScriptCode_WaitTime()
{
	type_ = TYPE_WAIT_TIME;
	time_ = "0";
	bSkipEnable_ = true;
}

//EventScriptCode_WaitNextPage
EventScriptCode_WaitNextPage::EventScriptCode_WaitNextPage()
{
	type_ = TYPE_WAIT_NEXT_PAGE;
}

//EventScriptCode_ClearMessage
EventScriptCode_ClearMessage::EventScriptCode_ClearMessage()
{
	type_ = TYPE_CLEAR_MESSAGE;
}

//EventScriptCode_Name
EventScriptCode_Name::EventScriptCode_Name()
{
	type_ = TYPE_NAME;
}

//EventScriptCode_Transition
EventScriptCode_Transition::EventScriptCode_Transition()
{
	type_ = TYPE_TRANSITION;
	typeTrans_ = TRANS_NONE;
	frame_ = "30";
}

//EventScriptCode_VisibleText
EventScriptCode_VisibleText::EventScriptCode_VisibleText()
{
	type_ = TYPE_VISIBLE_TEXT;
	bVisible_ = true;
}

//EventScriptCode_Var
EventScriptCode_Var::EventScriptCode_Var()
{
	type_ = TYPE_VAR;
}

//EventScriptCode_Eval
EventScriptCode_Eval::EventScriptCode_Eval()
{
	type_ = TYPE_EVAL;
}

//EventScriptCode_SysVal
EventScriptCode_SysVal::EventScriptCode_SysVal()
{
	type_ = TYPE_SYSVAL;
	bGlobal_ = false;
}

//EventScriptCode_Output
EventScriptCode_Output::EventScriptCode_Output()
{
	type_ = TYPE_OUTPUT;
}

//EventScriptCode_Image
EventScriptCode_Image::EventScriptCode_Image()
{
	type_ = TYPE_IMAGE;
	idObject_ = STRING_INVALID;
	layer_ = EventImage::LAYER_FOREGROUND;
	pri_ = STRING_INVALID;
	bVisible_ = "true";
	posDestLeft_ = STRING_INVALID;
	posDestTop_ = STRING_INVALID;
	bTransition_ = "true";
	bWaitEnd_ = "true";
}

//EventScriptCode_Sound
EventScriptCode_Sound::EventScriptCode_Sound() : typeSound_(EventSound::TYPE_SE)
{
	type_ = TYPE_SOUND;
}

//EventScriptCode_If
EventScriptCode_If::EventScriptCode_If()
{
	type_ = TYPE_IF;
	bInner_ = true;
	param_ = "true";
	posNextElse_ = -1;
}

//EventScriptCode_Jump
EventScriptCode_Jump::EventScriptCode_Jump()
{
	type_ = TYPE_JUMP;
	bGoSub_ = false;
}


//EventScriptCode_Script
EventScriptCode_Script::EventScriptCode_Script()
{
	type_ = TYPE_SCRIPT;
	bWaitEnd_ = "true";
	bEndScript_ = false;
	targetId_ = StringUtility::Format("%d", DxScript::ID_INVALID);
}

//EventScriptCode_End
EventScriptCode_End::EventScriptCode_End()
{
	type_ = TYPE_END;
}

//EventScriptCode_Battle
EventScriptCode_Battle::EventScriptCode_Battle()
{
	type_ = TYPE_BATTLE;
}

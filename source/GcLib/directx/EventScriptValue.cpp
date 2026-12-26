#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

//EventValue
gstd::TextParser::Result EventValue::ConvertToTextParserResult()
{
	TextParser::Result res;
	if(IsReal())
	{
		res.SetReal(GetReal());
	}
	else if(IsBoolean())
	{
		res.SetBoolean(GetBoolean());
	}
	else if(IsString())
	{
		std::wstring wstr = StringUtility::ConvertMultiToWide(GetString());
		res.SetString(wstr);
	}
	return res;
}
void EventValue::Copy(gstd::TextParser::Result& val)
{
	if(val.IsReal())
	{
		type_ = EventValue::TYPE_REAL;
		valueReal_ = val.GetReal();
	}
	else if(val.IsBoolean())
	{
		type_ = EventValue::TYPE_BOOLEAN;
		valueBoolean_ = val.GetBoolean();
	}
	else if(val.IsString())
	{
		type_ = EventValue::TYPE_STRING;
		std::string str = StringUtility::ConvertWideToMulti(val.GetString());
		valueString_ = str;
	}
}
void EventValue::Copy(EventValue& val)
{
	*this = val;
}
void EventValue::Read(gstd::RecordBuffer& record)
{
	type_ = record.GetRecordAsInteger("type");
	if(type_ == TYPE_STRING)
	{
		std::string str = record.GetRecordAsStringA("strValue");
		std::wstring home = PathProperty::GetModuleDirectory();
		std::string sHome = StringUtility::ConvertWideToMulti(home);
		str = StringUtility::ReplaceAll(str, ".\\", sHome);
		valueString_ = str;
	}
	else if(IsBoolean())
	{
		// Legacy records stored a bool in the first byte of a double-sized union.
		unsigned char bytes[sizeof(double)] = {};
		valueBoolean_ = record.GetRecord("value", bytes, sizeof(bytes)) && bytes[0] == 1;
	}
	else
		valueReal_ = record.GetRecordAsDouble("value");
}
void EventValue::Write(gstd::RecordBuffer& record)
{
	record.SetRecordAsInteger("type", type_);
	if(type_ == TYPE_STRING)
	{
		std::string str = valueString_;
		std::wstring home = PathProperty::GetModuleDirectory();
		std::string sHome = StringUtility::ConvertWideToMulti(home);
		str = StringUtility::ReplaceAll(str, sHome, ".\\");

		record.SetRecordAsStringA("strValue", str);
	}
	else if(IsBoolean())
	{
		// Keep the original tag and width without writing stale union bytes.
		unsigned char bytes[sizeof(double)] = {};
		bytes[0] = valueBoolean_ ? 1 : 0;
		record.SetRecord(RecordEntry::TYPE_DOUBLE, "value", bytes, sizeof(bytes));
	}
	else
		record.SetRecordAsDouble("value", GetReal());
}

//EventFrame
EventFrame::EventFrame() : posReturn_(EventScriptBlock::POS_NULL)
{
	posCode_ = 0;
	bEnd_ = false;
	bAutoGlobal_ = false;
}
EventFrame::~EventFrame()
{
}
void EventFrame::SetBlock(gstd::ref_count_ptr<EventScriptBlock> block)
{
	block_ = block;
	posCode_ = block->GetStartPosition();
	if(block->GetReturnPosition() > 0)
	{
		posReturn_ = block->GetReturnPosition();
	}
}
gstd::ref_count_ptr<EventScriptCode> EventFrame::NextCode()
{
	posCode_++;
	return GetCurrentCode();
}
gstd::ref_count_ptr<EventScriptCode> EventFrame::GetCurrentCode()
{
	return sourceActive_->GetCode(posCode_);
}
bool EventFrame::HasNextCode()
{
	bool res = false;
	if(block_ != NULL)
	{
		res = posCode_ < block_->GetEndPosition();
	}
	else
	{
		int count = sourceActive_->GetCodeCount();
		res = posCode_ < count - 1;
	}
	return res;
}
gstd::ref_count_ptr<EventValue> EventFrame::GetValue(std::string key)
{
	if(mapValue_.find(key) == mapValue_.end())return NULL;
	return mapValue_[key];
}
void EventFrame::AddValue(std::string key, gstd::ref_count_ptr<EventValue> val)
{
//	if(mapValue_.find(key) != mapValue_.end())return NULL;
	mapValue_[key] = val;
}
void EventFrame::SetValue(std::string key, gstd::ref_count_ptr<EventValue> val)
{
	mapValue_[key] = val;
}
bool EventFrame::IsInnerBlock()
{
	bool res = false;
	if(block_ != NULL)
	{
		res = block_->IsInner();
	}
	return res;
}
void EventFrame::ReadRecord(gstd::RecordBuffer& record, EventEngine* engine)
{
	//位置
	posCode_ = record.GetRecordAsInteger("posCode_");
	posReturn_ = record.GetRecordAsInteger("posReturn_");

	//ソース
	std::wstring pathSource = record.GetRecordAsStringW("pathSource");
	pathSource = PathProperty::GetModuleDirectory() + pathSource;
	sourceActive_ = engine->GetSource(pathSource);

	//ブロックの位置
	if(record.IsExists("BlockIndex"))
	{
		//if
		int pos = record.GetRecordAsInteger("BlockIndex");
		block_ = ref_count_ptr<EventScriptBlock>::DownCast(sourceActive_->GetCode(pos));
	}
	else if(record.IsExists("BlockName"))
	{
		std::string name = record.GetRecordAsStringA("BlockName");
		block_ = sourceActive_->GetEventBlock(name);
	}
	else throw gstd::wexception(L"ブロックがない?");

	//変数
	int countValue = record.GetRecordAsInteger("countValue");
	if(countValue < 0 || countValue > record.GetEntryCount())throw gstd::wexception(L"Invalid event record count");
	for(int iValue = 0 ; iValue < countValue ; iValue++)
	{
		std::string keyName = StringUtility::Format("valueName%d", iValue);
		std::string keyValue = StringUtility::Format("value%d", iValue);

		std::string name = record.GetRecordAsStringA(keyName);
		RecordBuffer rcValue;
		record.GetRecordAsRecordBuffer(keyValue, rcValue);
		EventValue* value = new EventValue();
		value->Read(rcValue);
		mapValue_[name] = value;
	}

}
void EventFrame::WriteRecord(gstd::RecordBuffer& record, EventEngine* engine)
{
	//位置
	record.SetRecordAsInteger("posCode_", posCode_);
	record.SetRecordAsInteger("posReturn_", posReturn_);

	//ソース
	std::wstring wPathSource = engine->GetSourcePath(sourceActive_);
	wPathSource = PathProperty::GetPathWithoutModuleDirectory(wPathSource);

	record.SetRecordAsStringW("pathSource", wPathSource);

	//ブロックの位置を記録
	if(gstd::ref_count_ptr<EventScriptCode_If>::DownCast(block_) != NULL)
	{
		//ifの場合はコードの位置
		int index = -1;
		int codeCount = sourceActive_->GetCodeCount();
		for(int iCode = 0 ; iCode < codeCount ; iCode++)
		{
			void* pCode = sourceActive_->GetCode(iCode).GetPointer();
			void* pBlock = block_.GetPointer();
			if(pCode == pBlock)
			{
				index = iCode;
				break;
			}
		}

		if(index < 0)throw gstd::wexception(L"ifブロックが不正で保存できません");

		record.SetRecordAsInteger("BlockIndex", index);
	}
	else if(gstd::ref_count_ptr<EventScriptBlock_Main>::DownCast(block_) != NULL)
	{
		//その他はブロック名称
		gstd::ref_count_ptr<EventScriptBlock_Main> mainBlock =
			gstd::ref_count_ptr<EventScriptBlock_Main>::DownCast(block_);
		std::string name = mainBlock->GetName();
		record.SetRecordAsStringA("BlockName", name);
	}
	else throw gstd::wexception(L"保存できないブロック?");

	//変数
	int iCountValue = 0;
	int countValue = CheckedCount(mapValue_.size());
	record.SetRecordAsInteger("countValue", countValue);
	std::map<std::string, gstd::ref_count_ptr<EventValue> >::iterator itrValue;
	for(itrValue = mapValue_.begin() ; itrValue != mapValue_.end() ; itrValue++)
	{
		std::string name = (*itrValue).first;
		gstd::ref_count_ptr<EventValue> value = (*itrValue).second;
		record.SetRecordAsStringA(StringUtility::Format("valueName%d", iCountValue), name);

		RecordBuffer rcValue;
		value->Write(rcValue);
		record.SetRecordAsRecordBuffer(StringUtility::Format("value%d", iCountValue), rcValue);

		iCountValue++;
	}
}

//EventValueParser
EventValueParser::EventValueParser(EventEngine* engine)
{
	engine_ = engine;
}
gstd::TextParser::Result EventValueParser::_ParseIdentifer(std::vector<char>::iterator pos)
{
	Result res;
	Token& tok = scan_->GetToken();
	std::wstring id = tok.GetElement();
	if(id == L"true")
	{
		res.SetBoolean(true);
	}
	else if(id == L"false")
	{
		res.SetBoolean(false);
	}
	else if(id == L"FormatReal")
	{
		try
		{
			std::vector<std::string> args = _GetFuctionArgument();
			EventValueParser parser(engine_);
			ref_count_ptr<EventValue> val1 = parser.GetEventValue(args[0]);
			ref_count_ptr<EventValue> val2 = parser.GetEventValue(args[1]);
			std::string str = StringUtility::Format((char*)val1->GetString().c_str(), val2->GetReal());

			std::wstring wstr = StringUtility::ConvertMultiToWide(str);
			res.SetString(wstr);
		}
		catch(...)
		{
			_RaiseError(L"FormatReal");
		}
	}
	else if(id == L"GetHomeDirectory")
	{
		std::vector<std::string> args = _GetFuctionArgument();
		std::wstring dirModule = PathProperty::GetModuleDirectory();
		res.SetString(dirModule);
	}
	else
	{
		std::string sId = StringUtility::ConvertWideToMulti(id);
		ref_count_ptr<EventValue> val = engine_->GetEventValue(sId);
		if(val != NULL)
		{
			res = val->ConvertToTextParserResult();
		}
	}
	return res;
}
std::vector<std::string> EventValueParser::_GetFuctionArgument()
{
	std::vector<std::string> res;
	std::string arg = "";
	scan_->CheckType(scan_->Next(), Token::TK_OPENP);
	while(true)
	{
		Token& tok = scan_->Next();
		if(tok.GetType() == Token::TK_CLOSEP)
		{
			if(arg.size() != 0)res.push_back(arg);
			break;
		}
		if(tok.GetType() == Token::TK_COMMA)
		{
			res.push_back(arg);
			arg = "";
		}
		else
		{
			std::wstring wstr = tok.GetElement();
			std::string str = StringUtility::ConvertWideToMulti(wstr);
			arg += str;
		}
	}
	return res;
}
gstd::ref_count_ptr<EventValue> EventValueParser::GetEventValue(std::string text)
{
	SetSource(text);
	gstd::ref_count_ptr<EventValue> res = new EventValue();
	if(text.size() == 0)return res;

	TextParser::Result value = GetResult();
	res->Copy(value);
	return res;
}

#include"File.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//PropertyFile
**********************************************************/
PropertyFile::PropertyFile()
{
}
PropertyFile::~PropertyFile()
{
}
bool PropertyFile::Load(std::wstring path)
{
	mapEntry_.clear();

	std::vector<char> text;
	FileManager* fileManager = FileManager::GetBase();
	if(fileManager != NULL)
	{
		ref_count_ptr<FileReader> reader = fileManager->GetFileReader(path);

		if(reader == NULL || !reader->Open())
		{
			Logger::WriteTop(ErrorUtility::GetFileNotFoundErrorMessage(path));
			return false;
		}

		int size = reader->GetFileSize();
		if(size < 0 || size == INT_MAX)return false;
		text.resize(size+1);
		if(reader->Read(&text[0], size) != size)return false;
		text[size] = '\0';
	}
	else
	{
		File file(path);
		if(!file.Open())return false;

		int size = file.GetSize();
		if(size < 0 || size == INT_MAX)return false;
		text.resize(size+1);
		if(file.Read(&text[0], size) != size)return false;
		text[size] = '\0';
	}

	bool res = false;
	gstd::Scanner scanner(text);
	try
	{
		while(scanner.HasNext())
		{
			gstd::Token& tok = scanner.Next();
			if(tok.GetType() != Token::TK_ID)continue;
			std::wstring key = tok.GetElement();
			while(true)
			{
				tok = scanner.Next();
				if(tok.GetType() == Token::TK_EQUAL)break;
				key += tok.GetElement();
			}

			std::wstring value;
			try
			{
				int posS = scanner.GetCurrentPointer();
				int posE = posS;
				while(true)
				{
					bool bEndLine = false;
					if(!scanner.HasNext())
					{
						bEndLine = true;
					}
					else
					{
						tok = scanner.Next();
						bEndLine = tok.GetType() == Token::TK_NEWLINE;
					}

					if(bEndLine)
					{
						posE = scanner.GetCurrentPointer();
						value = scanner.GetString(posS, posE);
						value = StringUtility::Trim(value);
						break;
					}
				}
			}
			catch(...){}

			mapEntry_[key] = value;
		}

		res = true;
	}
	catch(gstd::wexception& e)
	{
		mapEntry_.clear();
		Logger::WriteTop(
			ErrorUtility::GetParseErrorMessage(path, scanner.GetCurrentLine(), e.what()));
		res = false;
	}

	return res;
}
bool PropertyFile::HasProperty(std::wstring key)
{
	return mapEntry_.find(key) != mapEntry_.end();
}
std::wstring PropertyFile::GetString(std::wstring key, std::wstring def)
{
	if(!HasProperty(key))return def;
	return mapEntry_[key];
}
int PropertyFile::GetInteger(std::wstring key, int def)
{
	if(!HasProperty(key))return def;
	std::wstring strValue = mapEntry_[key];
	return StringUtility::ToInteger(strValue);
}
double PropertyFile::GetReal(std::wstring key, double def)
{
	if(!HasProperty(key))return def;
	std::wstring strValue = mapEntry_[key];
	return StringUtility::ToDouble(strValue);
}

/**********************************************************
//SystemValueManager
**********************************************************/
const std::string SystemValueManager::RECORD_SYSTEM = "__RECORD_SYSTEM__";
const std::string SystemValueManager::RECORD_SYSTEM_GLOBAL = "__RECORD_SYSTEM_GLOBAL__";
SystemValueManager* SystemValueManager::thisBase_ = NULL;
SystemValueManager::SystemValueManager()
{
}
SystemValueManager::~SystemValueManager()
{
}
bool SystemValueManager::Initialize()
{
	if(thisBase_ != NULL)return false;

	mapRecord_[RECORD_SYSTEM] = new RecordBuffer();
	mapRecord_[RECORD_SYSTEM_GLOBAL] = new RecordBuffer();

	thisBase_ = this;
	return true;
}
void SystemValueManager::ClearRecordBuffer(std::string key)
{
	if(!IsExists(key))return;
	mapRecord_[key]->Clear();
}
bool SystemValueManager::IsExists(std::string key)
{
	return mapRecord_.find(key) != mapRecord_.end();
}
bool SystemValueManager::IsExists(std::string keyRecord, std::string keyValue)
{
	if(!IsExists(keyRecord))return false;
	gstd::ref_count_ptr<RecordBuffer> record = GetRecordBuffer(keyRecord);
	return record->IsExists(keyValue);
}
gstd::ref_count_ptr<RecordBuffer> SystemValueManager::GetRecordBuffer(std::string key)
{
	return IsExists(key) ? mapRecord_[key] : NULL;
}

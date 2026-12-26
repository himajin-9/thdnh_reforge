#include"File.hpp"
#include"PendingRecordFile.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//RecordEntry
**********************************************************/
RecordEntry::RecordEntry()
{
	type_ = TYPE_UNKNOWN;
}
RecordEntry::~RecordEntry()
{

}
int RecordEntry::_GetEntryRecordSize()
{
	if(key_.size() > MaxKeyBytes || buffer_.GetSize() < 0 || buffer_.GetSize() > MaxRecordBytes)
		throw wexception(L"Record field too large");
	return 9 + static_cast<int>(key_.size()) + buffer_.GetSize();
}
void RecordEntry::_WriteEntryRecord(Writer &writer)
{
	// Lengths were checked before writing the record header.
	int keyBytes = static_cast<int>(key_.size());
	int bytes = buffer_.GetSize();
	if(writer.Write(type_) != sizeof(type_) || writer.Write(keyBytes) != sizeof(keyBytes) ||
		(keyBytes && writer.Write(&key_[0], keyBytes) != static_cast<DWORD>(keyBytes)) ||
		writer.Write(bytes) != sizeof(bytes) ||
		(bytes && writer.Write(buffer_.GetPointer(), bytes) != static_cast<DWORD>(bytes)))
		throw wexception(L"Short record write");
}
void RecordEntry::_ReadEntryRecord(Reader &reader)
{
	type_ = reader.ReadCharacter();
	key_ = reader.ReadString(reader.CheckLength(reader.ReadInteger(), MaxKeyBytes));
	if(type_ != TYPE_UNKNOWN && (type_ < TYPE_BOOLEAN || type_ > TYPE_STRING_W))
		throw wexception(L"Unknown record type");
	int bytes = reader.CheckLength(reader.ReadInteger(), MaxRecordBytes);
	if((type_ == TYPE_STRING_W && bytes % sizeof(wchar_t)) ||
		(type_ == TYPE_BOOLEAN && bytes != 1) ||
		((type_ == TYPE_INTEGER || type_ == TYPE_FLOAT) && bytes != 4) ||
		(type_ == TYPE_DOUBLE && bytes != 8))
		throw wexception(L"Invalid record field width");
	buffer_.SetSize(bytes);
	reader.ReadExact(buffer_.GetPointer(), bytes);
	if(type_ == TYPE_BOOLEAN && (unsigned char)*buffer_.GetPointer() > 1)
		throw wexception(L"Invalid record boolean");
}

/**********************************************************
//RecordBuffer
**********************************************************/
RecordBuffer::RecordBuffer()
{

}
RecordBuffer::~RecordBuffer()
{
	this->Clear();
}
void RecordBuffer::Clear()
{
	mapEntry_.clear();
}
ref_count_ptr<RecordEntry> RecordBuffer::GetEntry(std::string key)
{
	auto it = mapEntry_.find(key);
	if(it == mapEntry_.end())return NULL;
	return it->second;
}
RecordEntry* RecordBuffer::_FindEntry(const std::string& key)
{
	auto it = mapEntry_.find(key);
	return it == mapEntry_.end() ? nullptr : it->second.GetPointer();
}
bool RecordBuffer::IsExists(std::string key)
{
	return mapEntry_.find(key) != mapEntry_.end();
}
std::vector<std::string> RecordBuffer::GetKeyList()
{
	std::vector<std::string> res;
	std::map<std::string, ref_count_ptr<RecordEntry> >::iterator itr;
	for(itr=mapEntry_.begin() ; itr!=mapEntry_.end() ; itr++)
	{
		std::string key = itr->first;
		res.push_back(key);
	}
	return res;
}

void RecordBuffer::Write(Writer& writer)
{
	_CheckWriteSize(0);
	_WriteEntries(writer);
}
void RecordBuffer::_CheckWriteSize(size_t headerBytes)
{
	if(mapEntry_.size() > MaxEntries || headerBytes > INT_MAX - sizeof(int))
		throw wexception(L"Invalid record count or header size");
	size_t remaining = (std::min)(static_cast<size_t>(RecordEntry::MaxRecordBytes), INT_MAX - sizeof(int) - headerBytes);
	for(auto& pair : mapEntry_)
	{
		const size_t bytes = pair.second->_GetEntryRecordSize();
		if(bytes > remaining)throw wexception(L"Record too large");
		remaining -= bytes;
	}
}
void RecordBuffer::_WriteEntries(Writer& writer)
{
	int countEntry = GetEntryCount();
	if(writer.Write(countEntry) != sizeof(countEntry))throw wexception(L"Short record count write");

	std::map<std::string, ref_count_ptr<RecordEntry> >::iterator itr;
	for(itr=mapEntry_.begin() ; itr!=mapEntry_.end() ; itr++)
	{
		ref_count_ptr<RecordEntry> entry = itr->second;
		entry->_WriteEntryRecord(writer);
	}
}
void RecordBuffer::Read(Reader& reader)
{
	int count = reader.ReadInteger();
	int available = reader.Remaining();
	if(count < 0 || count > MaxEntries || available < 0 || count > available / 9 || available > RecordEntry::MaxRecordBytes)
		throw wexception(L"Invalid record count or size");
	decltype(mapEntry_) entries;
	for(int i = 0; i < count; ++i){
		ref_count_ptr<RecordEntry> entry = new RecordEntry();
		entry->_ReadEntryRecord(reader);
		if(!entries.emplace(entry->GetKey(), entry).second)throw wexception(L"Duplicate record key");
	}
	mapEntry_.swap(entries);
}
bool RecordBuffer::WriteToFile(std::wstring path, std::string header)
{
	try{
		_CheckWriteSize(header.size());
		PendingRecordFile file(path);
		const DWORD length = static_cast<DWORD>(header.size());
		if(length && file.Write(&header[0], length) != length)throw wexception(L"Short record signature write");
		_WriteEntries(file);
		file.Commit();
		return true;
	}catch(wexception& e){
		Logger::WriteTop(path + L": " + e.GetMessage());
		return false;
	}
}
bool RecordBuffer::ReadFromFile(std::wstring path, std::string header)
{
	File file(path);
	if(!file.Open())return false;

	try{
		if(header.size() > INT_MAX || file.ReadString(static_cast<int>(header.size())) != header)throw wexception(L"Invalid record signature");
		RecordBuffer temp;
		temp.Read(file);
		if(file.Remaining())throw wexception(L"Trailing record bytes");
		mapEntry_.swap(temp.mapEntry_);
		return true;
	}catch(wexception& e){Logger::WriteTop(path + L": " + e.GetMessage());}
	catch(...){Logger::WriteTop(path + L": record allocation failure");}
	return false;
}
int RecordBuffer::GetEntryType(std::string key)
{
	auto* entry = _FindEntry(key);
	return entry ? entry->GetType() : RecordEntry::TYPE_NOENTRY;
}
int RecordBuffer::GetEntrySize(std::string key)
{
	auto* entry = _FindEntry(key);
	if(!entry)return 0;
	ByteBuffer& buffer = entry->GetBufferRef();
	return buffer.GetSize();
}
bool RecordBuffer::GetRecord(std::string key, LPVOID buf, DWORD size)
{
	auto* entry = _FindEntry(key);
	if(!entry)return false;
	ByteBuffer& buffer = entry->GetBufferRef();
	if(size != (DWORD)buffer.GetSize() || (size && !buf))return false;
	if(size)memcpy(buf, buffer.GetPointer(), size);
	return true;
}
bool RecordBuffer::GetRecordAsBoolean(std::string key)
{
	unsigned char res = 0;
	return GetRecord(key, res) && res == 1;
}
int RecordBuffer::GetRecordAsInteger(std::string key)
{
	int res = 0;
	GetRecord(key, res);
	return res;
}
float RecordBuffer::GetRecordAsFloat(std::string key)
{
	float res = 0;
	GetRecord(key, res);
	return res;
}
double RecordBuffer::GetRecordAsDouble(std::string key)
{
	double res = 0;
	GetRecord(key, res);
	return res;
}
std::string RecordBuffer::GetRecordAsStringA(std::string key)
{
	auto* entry = _FindEntry(key);
	if(!entry)return "";

	std::string res;
	int type = entry->GetType();
	ByteBuffer& buffer = entry->GetBufferRef();
	buffer.Seek(0);
	if(type == RecordEntry::TYPE_STRING_A)
	{
		res.resize(buffer.GetSize());
		buffer.Read(&res[0], buffer.GetSize());
	}
	else if(type == RecordEntry::TYPE_STRING_W)
	{
		std::wstring wstr;
		if(buffer.GetSize() % sizeof(wchar_t))throw wexception(L"Odd UTF-16 size");
		wstr.resize(buffer.GetSize() / sizeof(wchar_t));
		buffer.Read(&wstr[0], buffer.GetSize());
		res = StringUtility::ConvertWideToMulti(wstr);
	}

	return res;
}
std::wstring RecordBuffer::GetRecordAsStringW(std::string key)
{
	auto* entry = _FindEntry(key);
	if(!entry)return L"";

	std::wstring res;
	int type = entry->GetType();
	ByteBuffer& buffer = entry->GetBufferRef();
	buffer.Seek(0);
	if(type == RecordEntry::TYPE_STRING_A)
	{
		std::string str;
		str.resize(buffer.GetSize());
		buffer.Read(&str[0], buffer.GetSize());

		res = StringUtility::ConvertMultiToWide(str);
	}
	else if(type == RecordEntry::TYPE_STRING_W)
	{
		if(buffer.GetSize() % sizeof(wchar_t))throw wexception(L"Odd UTF-16 size");
		res.resize(buffer.GetSize() / sizeof(wchar_t));
		buffer.Read(&res[0], buffer.GetSize());
	}

	return res;
}
bool RecordBuffer::GetRecordAsRecordBuffer(std::string key, RecordBuffer& record)
{
	auto* entry = _FindEntry(key);
	if(!entry)return false;
	ByteBuffer& buffer = entry->GetBufferRef();
	buffer.Seek(0);
	try{
		RecordBuffer temp;
		temp.Read(buffer);
		if(buffer.Remaining())return false;
		record.mapEntry_.swap(temp.mapEntry_);
		return true;
	}catch(...){return false;}
}
void RecordBuffer::SetRecord(int type, std::string key, LPVOID buf, DWORD size)
{
	if(size > RecordEntry::MaxRecordBytes || (size && !buf))throw wexception(L"Invalid record payload");
	ref_count_ptr<RecordEntry> entry = new RecordEntry();
	entry->SetType((char)type);
	entry->SetKey(key);
	ByteBuffer& buffer = entry->GetBufferRef();
	buffer.SetSize(size);
	buffer.Write(buf, size);
	mapEntry_[key] = entry;
}
void RecordBuffer::SetRecordAsRecordBuffer(std::string key, RecordBuffer& record)
{
	ref_count_ptr<RecordEntry> entry = new RecordEntry();
	entry->SetType((char)RecordEntry::TYPE_RECORD);
	entry->SetKey(key);
	ByteBuffer& buffer = entry->GetBufferRef();
	record.Write(buffer);
	mapEntry_[key] = entry;
}

void RecordBuffer::Read(RecordBuffer& record)
{
}
void RecordBuffer::Write(RecordBuffer& record)
{
}

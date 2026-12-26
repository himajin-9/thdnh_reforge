#include "ArchiveCodec.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//ArchiveFileEntry
**********************************************************/
ArchiveFileEntry::ArchiveFileEntry()
{
	typeCompress_ = CT_NON;
	sizeData_ = 0;
	sizeCompressed_ = 0;
	offset_ = 0;
}
ArchiveFileEntry::~ArchiveFileEntry()
{

}
int ArchiveFileEntry::_GetEntryRecordSize()
{
	if(dir_.size() > 32767 || name_.empty() || name_.size() > 32767 ||
		dir_.find(L'\0') != std::wstring::npos || name_.find(L'\0') != std::wstring::npos)
		throw wexception(L"Invalid archive path length or name");
	return 24 + 2 * static_cast<int>(dir_.size() + name_.size());
}
void ArchiveFileEntry::_WriteEntryRecord(ByteBuffer &buf)
{
	// Both lengths are checked by _GetEntryRecordSize before serialization.
	buf.WriteInteger(static_cast<int>(dir_.size()));
	if(!dir_.empty())buf.Write(&dir_[0], StringUtility::GetByteSize(dir_));
	buf.WriteInteger(static_cast<int>(name_.size()));
	buf.Write(&name_[0], StringUtility::GetByteSize(name_));
	buf.Write(&typeCompress_, sizeof(CompressType));
	buf.WriteInteger(sizeData_);
	buf.WriteInteger(sizeCompressed_);
	buf.WriteInteger(offset_);
}
void ArchiveFileEntry::_ReadEntryRecord(ByteBuffer &buf)
{
	auto readPath = [&](std::wstring& str){
		int n = buf.ReadInteger();
		if(n < 0 || n > 32767 || n > buf.Remaining()/2)throw wexception(L"Invalid archive path length");
		str.resize(n);
		buf.ReadExact(&str[0], n * sizeof(wchar_t));
		if(str.find(L'\0') != std::wstring::npos)throw wexception(L"Invalid archive path");
	};
	readPath(dir_);
	readPath(name_);
	int kind = buf.ReadInteger();
	if(kind != CT_NON && kind != CT_COMPRESS)throw wexception(L"Invalid compression type");
	typeCompress_ = (CompressType)kind;
	sizeData_ = buf.ReadInteger();
	sizeCompressed_ = buf.ReadInteger();
	offset_ = buf.ReadInteger();
}

/**********************************************************
//ArchiveFile
**********************************************************/
ArchiveFile::ArchiveFile(std::wstring path)
{
	file_ = new File(path);
}
ArchiveFile::~ArchiveFile()
{
	Close();
}

bool ArchiveFile::Open()
{
	if(!file_->Open()){Logger::WriteTop(file_->GetPath() + L": cannot open archive");return false;}
	decltype(mapEntry_) entries;

	bool res = true;
	try
	{
		std::string header;
		header.resize(HEADER_ARCHIVEFILE.size());
		file_->ReadExact(&header[0], static_cast<DWORD>(header.size()));
		if(header != HEADER_ARCHIVEFILE)throw wexception(L"Invalid archive signature");

		int countEntry = file_->ReadInteger();
		bool bCompress = file_->ReadBoolean();
		int sizeArchiveHeader = file_->ReadInteger();

		if(countEntry < 0 || countEntry > 1000000 || (!bCompress && sizeArchiveHeader != 0))
			throw wexception(L"Invalid archive header");
		ref_count_ptr<Reader> reader = NULL;
		if(!bCompress)reader = file_;
		else
		{
			ByteBuffer bufIn;
			ref_count_ptr<ByteBuffer> bufOut = new ByteBuffer();
			bufIn.SetSize(file_->CheckLength(sizeArchiveHeader, 64*1024*1024));
			file_->ReadExact(bufIn.GetPointer(), sizeArchiveHeader);
			if(!archive_detail::InflateArchive(bufIn, *bufOut, 64*1024*1024)){
				Logger::WriteTop(StringUtility::Format(L"Archive table: entries=%d stored=%d bytes", countEntry, sizeArchiveHeader));
				throw wexception(L"Unsupported or damaged compressed archive table (expected zlib, max 64 MiB)");
			}

			reader = bufOut;
		}

		if(countEntry > reader->Remaining()/28)throw wexception(L"Truncated archive table");
		int firstData = file_->GetSize();
		int tableBytes = 0;
		for(int iEntry = 0 ; iEntry < countEntry ; iEntry++)
		{
			ref_count_ptr<ArchiveFileEntry> entry = new ArchiveFileEntry();
			int sizeEntry = reader->ReadInteger();
			ByteBuffer buf;
			buf.SetSize(reader->CheckLength(sizeEntry, 24 + 4*32767));
			tableBytes += sizeEntry + 4;
			if(tableBytes > 64*1024*1024)throw wexception(L"Archive table exceeds 64 MiB");
			reader->ReadExact(buf.GetPointer(), sizeEntry);
			entry->_ReadEntryRecord(buf);
			int offset = entry->GetOffset(), bytes = entry->GetDataSize();
			int packed = entry->GetCompressedDataSize();
			bool compressed = entry->GetCompressType() == ArchiveFileEntry::CT_COMPRESS;
			int stored = compressed ? packed : bytes;
			if(buf.Remaining() || entry->GetName().empty() || offset < 0 || bytes < 0 ||
				packed < 0 || stored > file_->GetSize() - offset ||
				(compressed && packed != bytes && packed < 8))
				throw wexception(L"Invalid archive entry size or offset");
			firstData = (std::min)(firstData, offset);
			entry->_SetArchivePath(file_->GetPath());

			//std::string key = entry->GetDirectory() + entry->GetName();
			//mapEntry_[key] = entry;
			std::wstring key = entry->GetName();
			entries.emplace(key, entry);
		}
		if(firstData < file_->GetFilePointer() || (bCompress && reader->Remaining()))
			throw wexception(L"Archive table overlaps data or has trailing bytes");
		mapEntry_.swap(entries);
	}
	catch(wexception& e)
	{
		Logger::WriteTop(file_->GetPath() + L": " + e.GetMessage());
		res = false;
	}
	catch(...)
	{
		Logger::WriteTop(file_->GetPath() + L": archive allocation failure");
		res = false;
	}
	file_->Close();
	return res;
}
void ArchiveFile::Close()
{
	file_->Close();
}
std::set<std::wstring> ArchiveFile::GetKeyList()
{
	std::set<std::wstring> res;
	std::multimap<std::wstring, ref_count_ptr<ArchiveFileEntry> >::iterator itr = mapEntry_.begin();
	for(; itr != mapEntry_.end() ; itr++)
	{
		ref_count_ptr<ArchiveFileEntry> entry = itr->second;
		//std::wstring key = entry->GetDirectory() + entry->GetName();
		std::wstring key = entry->GetName();
		res.insert(key);
	}
	return res;
}
std::vector<ref_count_ptr<ArchiveFileEntry> > ArchiveFile::GetEntryList(std::wstring name)
{
	std::vector<ref_count_ptr<ArchiveFileEntry> > res;
	if(!IsExists(name))return res;

	std::pair<std::multimap<std::wstring, ref_count_ptr<ArchiveFileEntry> >::iterator,
		std::multimap<std::wstring, ref_count_ptr<ArchiveFileEntry> >::iterator> itrPair =
		mapEntry_.equal_range(name);
	for( ; itrPair.first != itrPair.second ; itrPair.first++ )
	{
		ref_count_ptr<ArchiveFileEntry> entry = (itrPair.first)->second;
		res.push_back(entry);
	}

	return res;
}
bool ArchiveFile::IsExists(std::wstring name)
{
	return mapEntry_.find(name) != mapEntry_.end();
}

#include "PendingRecordFile.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//FileArchiver
**********************************************************/
FileArchiver::FileArchiver()
{

}
FileArchiver::~FileArchiver()
{

}
bool FileArchiver::CreateArchiveFile(std::wstring path)
{
	if(listEntry_.size() > 1000000)throw wexception(L"Too many archive entries");
	const int count = static_cast<int>(listEntry_.size());
	const DWORD signatureSize = static_cast<DWORD>(HEADER_ARCHIVEFILE.size());
	auto baseName = [](const std::wstring& source){
		const size_t split = source.find_last_of(L"/\\:");
		return split == std::wstring::npos ? source : source.substr(split + 1);
	};
	int tableSize = 0;
	long long total = signatureSize + 9;
	for(auto& entry : listEntry_)
	{
		if(entry == NULL)throw wexception(L"Missing archive entry");
		ArchiveFileEntry stored = *entry.GetPointer();
		const std::wstring source = entry->GetName();
		stored.SetName(baseName(source));
		const int bytes = 4 + stored._GetEntryRecordSize();
		tableSize += bytes;
		if(tableSize > 64 * 1024 * 1024)throw wexception(L"Archive table exceeds 64 MiB");
		if(source.find(L'\0') != std::wstring::npos || _wcsicmp(source.c_str(), path.c_str()) == 0 ||
			(stored.GetCompressType() != ArchiveFileEntry::CT_NON && stored.GetCompressType() != ArchiveFileEntry::CT_COMPRESS))
			throw wexception(L"Invalid archive input: " + source);
		WIN32_FILE_ATTRIBUTE_DATA info = {};
		if(!GetFileAttributesExW(source.c_str(), GetFileExInfoStandard, &info) ||
			(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || info.nFileSizeHigh || info.nFileSizeLow > INT_MAX)
			throw wexception(L"Invalid archive input size: " + source);
		const DWORD size = info.nFileSizeLow;
		total += static_cast<long long>(bytes) + size;
		if(total > INT_MAX)throw wexception(L"Archive exceeds signed offset limit");
	}
	PendingRecordFile fileArchive(path, true);
	auto write = [&](const void* data, DWORD size){
		if(size && fileArchive.Write(const_cast<void*>(data), size) != size)
			throw wexception(L"Short archive write");
	};
	auto writeTableHeader = [&](bool compressed, int size){
		write(&compressed, sizeof(compressed));
		write(&size, sizeof(size));
	};
	auto writeTable = [&](){
		for(auto& entry : listEntry_)
		{
			ArchiveFileEntry stored = *entry.GetPointer();
			stored.SetName(baseName(stored.GetName()));
			int size = stored._GetEntryRecordSize();
			ByteBuffer buf;
			stored._WriteEntryRecord(buf);
			write(&size, sizeof(size));
			write(buf.GetPointer(), size);
		}
	};

	write(HEADER_ARCHIVEFILE.data(), signatureSize);
	write(&count, sizeof(count));
	const int posArchiveEntryHeaderStart = signatureSize + sizeof(count);
	writeTableHeader(false, 0);
	const int posEntryStart = posArchiveEntryHeaderStart + 5;
	fileArchive.Seek(posEntryStart + tableSize);

	for(auto& entry : listEntry_)
	{
		std::wstring path = entry->GetName();
		File file(path);
		if(!file.Open())
			throw gstd::wexception(StringUtility::Format(L"ファイルオープン失敗[%s]", path.c_str()).c_str());

		const int size = file.GetSize();
		const int offset = fileArchive.Position();
		if(offset < 0 || size < 0 || size > INT_MAX - offset)
			throw wexception(L"Invalid archive data size: " + path);
		entry->_SetDataSize(size);
		entry->_SetOffset(offset);
		ByteBuffer buf;
		buf.SetSize(size);
		if(size)file.ReadExact(buf.GetPointer(), size);

		ArchiveFileEntry::CompressType typeCompress = entry->GetCompressType();
		if(typeCompress == ArchiveFileEntry::CT_NON)
		{
			if(size)write(buf.GetPointer(), size);
		}
		else if(typeCompress == ArchiveFileEntry::CT_COMPRESS)
		{
			ByteBuffer bufComp;
			Compressor inflater;
			if(size && !inflater.Compress(buf, bufComp))throw wexception(L"Archive compression failed");

			if(bufComp.GetSize() > INT_MAX - offset)throw wexception(L"Archive offset overflow");
			entry->_SetCompressedDataSize(bufComp.GetSize());
			if(bufComp.GetSize())write(bufComp.GetPointer(), bufComp.GetSize());
		}
	}

	//とりあえず非圧縮で書き込む
	fileArchive.Seek(posEntryStart);
	writeTable();
	if(!tableSize){
		fileArchive.Commit();
		return true;
	}

	fileArchive.Seek(posEntryStart);
	const int sizeEntry = tableSize;
	ByteBuffer bufEntryIn;
	ByteBuffer bufEntryOut;
	bufEntryIn.SetSize(sizeEntry);
	fileArchive.ReadExact(bufEntryIn.GetPointer(), sizeEntry);

	Compressor compEntry;
	if(!compEntry.Compress(bufEntryIn, bufEntryOut))throw wexception(L"Header compression failed");
	if(bufEntryOut.GetSize() < sizeEntry)
	{
		//エントリ圧縮
		fileArchive.Seek(posArchiveEntryHeaderStart);
		writeTableHeader(true, bufEntryOut.GetSize());
		write(bufEntryOut.GetPointer(), bufEntryOut.GetSize());

		int sizeGap = sizeEntry - bufEntryOut.GetSize();
		ByteBuffer bufGap;
		bufGap.SetSize(sizeGap);
		write(bufGap.GetPointer(), sizeGap);
	}

	fileArchive.Commit();
	return true;
}

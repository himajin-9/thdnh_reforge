#include "FileSearch.hpp"
#include"File.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//ByteBuffer
**********************************************************/
ByteBuffer::ByteBuffer()
{
	data_ = NULL;
	Clear();
}
ByteBuffer::ByteBuffer(ByteBuffer& buffer)
	: reserve_(0), size_(0), offset_(0), data_(nullptr)
{
	Copy(buffer);
}
ByteBuffer::~ByteBuffer()
{
	delete[] data_;
}
int ByteBuffer::_GetReservedSize()
{
	return reserve_;
}
void ByteBuffer::_Resize(int size)
{
	if(size < 0)throw wexception(L"Negative buffer size");
	char* oldData = data_;
	int oldSize = size_;

	data_ = new char[size];

	//元のデータをコピー
	int sizeCopy = (std::min)(size, oldSize);
	if(sizeCopy)memcpy(data_, oldData, sizeCopy);
	if(size > sizeCopy)ZeroMemory(data_ + sizeCopy, size - sizeCopy);
	offset_ = (std::min)(offset_, size);
	reserve_ = size;
	size_ = size;

	//古いデータを削除
	delete[] oldData;
}
void ByteBuffer::Copy(ByteBuffer& src)
{
	if(this == &src)return;
	// A full copy replaces even the spare bytes. Keep the old buffer on allocation failure.
	if(!data_ || src.reserve_ != reserve_)
	{
		char* replacement = new char[src.reserve_];
		delete[] data_;
		data_ = replacement;
	}
	offset_ = src.offset_;
	reserve_ = src.reserve_;
	size_ = src.size_;

	if(reserve_)memcpy(data_, src.data_, reserve_);
}
void ByteBuffer::Clear()
{
	char* empty = new char[0];
	delete[] data_;
	data_ = empty;
	offset_ = 0;
	reserve_ = 0;
	size_ = 0;
}
void ByteBuffer::Seek(int pos)
{
	if(pos < 0 || pos > size_)throw wexception(L"Invalid buffer position");
	offset_ = pos;
}
void ByteBuffer::SetSize(int size)
{
	_Resize(size);
}
DWORD ByteBuffer::Write(LPVOID buf,DWORD size)
{
	if(!size)return 0;
	if(!buf || size > (DWORD)(INT_MAX - offset_))throw wexception(L"Invalid buffer write");
	uintptr_t delta = (uintptr_t)buf - (uintptr_t)data_;
	if(delta < (uintptr_t)reserve_ && size > reserve_ - delta)throw wexception(L"Invalid copy size");
	int end = offset_ + (int)size;
	if(end > reserve_)
	{
		// The write extends past all live data. Keep the old storage alive
		// until both the prefix and the (possibly internal) input are copied.
		const int capacity = end > INT_MAX / 2 ? end : end * 2;
		char* replacement = new char[capacity];
		if(offset_)memcpy(replacement, data_, offset_);
		memcpy(replacement + offset_, buf, size);
		if(capacity > end)ZeroMemory(replacement + end, capacity - end);
		delete[] data_;
		data_ = replacement;
		reserve_ = capacity;
	}
	else memmove(data_ + offset_, buf, size);
	offset_ += size;
	size_ = (std::max)(size_, offset_);
	return size;
}
DWORD ByteBuffer::Read(LPVOID buf,DWORD size)
{
	if(!size)return 0;
	if(!buf || size > (DWORD)Remaining())throw wexception(L"Short buffer read");
	memmove(buf, data_ + offset_, size);
	offset_ += size;
	return size;
}
char* ByteBuffer::GetPointer(int offset)
{
	if(offset < 0 || offset > size_)
	{
		throw gstd::wexception(L"ByteBuffer:インデックスエラー");
	}
	return &data_[offset];
}

/**********************************************************
//File
**********************************************************/
File::File()
{
	hFile_=NULL;
	path_ = L"";
}
File::File(std::wstring path)
{
	hFile_ = NULL;
	path_ = path;
}
File::~File()
{
	Close();
}
bool File::CreateDirectory()
{
	std::wstring dir = PathProperty::GetFileDirectory(path_);
	if(File::IsExists(dir))return true;

	std::vector<std::wstring> str = StringUtility::Split(dir, L"\\/");
	std::wstring tPath = L"";
	for(int iDir=0; iDir < str.size(); iDir++)
	{
		tPath += str[iDir] + L"\\";
		WIN32_FIND_DATA fData;
		FileSearch search(tPath.c_str(), fData);
		if(!search.valid())
		{
			SECURITY_ATTRIBUTES attr;
            attr.nLength = sizeof(SECURITY_ATTRIBUTES);
            attr.lpSecurityDescriptor = NULL;
            attr.bInheritHandle = FALSE;
			::CreateDirectory(tPath.c_str(), &attr);
		}
	}
	return true;
}
void File::Delete()
{
	Close();
	::DeleteFile(path_.c_str());
}
bool File::IsExists()
{
	if(hFile_ != NULL)return true;

	bool res = IsExists(path_);
	return res;
}
bool File::IsExists(std::wstring path)
{
	bool res = PathFileExists(path.c_str()) == TRUE;
	return res;
}
bool File::IsDirectory()
{
	WIN32_FIND_DATA fData;
	FileSearch search(path_.c_str(), fData);
	return search.valid() && (fData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}
int File::GetSize()
{
	LARGE_INTEGER size = {};
	if(hFile_){
		if(!GetFileSizeEx(hFile_, &size))return -1;
	}else{
		WIN32_FILE_ATTRIBUTE_DATA data = {};
		if(!GetFileAttributesExW(path_.c_str(), GetFileExInfoStandard, &data))return 0;
		size.HighPart = data.nFileSizeHigh;
		size.LowPart = data.nFileSizeLow;
	}
	return size.QuadPart > INT_MAX ? -1 : (int)size.QuadPart;
}

bool File::Open()
{
	return this->Open(AccessType::READ);
}
bool File::Open(AccessType typeAccess)
{
	if(hFile_!=NULL)this->Close();

	DWORD access = typeAccess == AccessType::READ ? GENERIC_READ : GENERIC_READ|GENERIC_WRITE;
	hFile_=::CreateFile(path_.c_str(),access,
							FILE_SHARE_READ,NULL,OPEN_EXISTING,
							FILE_ATTRIBUTE_NORMAL,NULL);
	if(hFile_==INVALID_HANDLE_VALUE)
	{
		hFile_=NULL;
		return false;
	}
	return true;
}
bool File::Create()
{
	if(hFile_!=NULL)this->Close();
	hFile_=CreateFile(path_.c_str(),GENERIC_READ|GENERIC_WRITE,
							FILE_SHARE_READ,NULL,CREATE_ALWAYS,
							FILE_ATTRIBUTE_NORMAL,NULL);
	if(hFile_==INVALID_HANDLE_VALUE)
	{
		hFile_=NULL;
		return false;
	}
	return true;
}
void File::Close()
{
	if(hFile_!=NULL)CloseHandle(hFile_);
	hFile_=NULL;
}

DWORD File::Read(LPVOID buf,DWORD size)
{
	DWORD res=0;
	::ReadFile(hFile_, buf, size, &res, NULL);
	return res;
}
DWORD File::Write(LPVOID buf,DWORD size)
{
	DWORD res=0;
	::WriteFile(hFile_, buf, size, &res, NULL);
	return res;
}
bool File::IsEqualsPath(std::wstring path1, std::wstring path2)
{
	path1 = PathProperty::GetUnique(path1);
	path2 = PathProperty::GetUnique(path2);
	bool res = (wcscmp(path1.c_str(), path2.c_str()) == 0);
	return res;
}
std::vector<std::wstring> File::GetFilePathList(std::wstring dir)
{
	std::vector<std::wstring> res;

	WIN32_FIND_DATA data;
	std::wstring findDir = dir + L"*.*";
	gstd::FileSearch search(findDir.c_str(), data);
	if(!search.valid())return res;
	do
	{
		std::wstring name = data.cFileName;
		if((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
			(name != L".." && name != L"."))
		{
			//ディレクトリ
			std::wstring tDir = dir + name;
			tDir += L"\\";

			continue;
		}
		if(wcscmp(data.cFileName, L"..")==0 || wcscmp(data.cFileName, L".")==0)
			continue;

		//ファイル
		std::wstring path = dir + name;

		res.push_back(path);

	}while(search.next(data));

	return res;
}
std::vector<std::wstring> File::GetDirectoryPathList(std::wstring dir)
{
	std::vector<std::wstring> res;

	WIN32_FIND_DATA data;
	std::wstring findDir = dir + L"*.*";
	gstd::FileSearch search(findDir.c_str(), data);
	if(!search.valid())return res;
	do
	{
		std::wstring name = data.cFileName;
		if((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
			(name != L".." && name != L"."))
		{
			//ディレクトリ
			std::wstring tDir = dir + name;
			tDir += L"\\";
			res.push_back(tDir);
			continue;
		}
		if(wcscmp(data.cFileName, L"..")==0 || wcscmp(data.cFileName, L".")==0)
			continue;

		//ファイル

	}while(search.next(data));

	return res;
}

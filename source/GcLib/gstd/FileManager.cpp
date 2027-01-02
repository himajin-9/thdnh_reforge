#include"File.hpp"
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//FileManager
**********************************************************/
FileManager* FileManager::thisBase_ = NULL;
FileManager::FileManager()
{
}
FileManager::~FileManager()
{
	EndLoadThread();
	if(thisBase_ == this)thisBase_ = NULL;
}
bool FileManager::Initialize()
{
	if(thisBase_ != NULL)return false;
	thisBase_ = this;
	threadLoad_ = new LoadThread();
	threadLoad_->Start();
	return true;
}
ref_count_ptr<FileManager::LoadThread> FileManager::_LoadWorker()
{
	Lock guard(lock_);
	return threadLoad_;
}
void FileManager::EndLoadThread()
{
	auto worker = _LoadWorker();
	if(worker == NULL)return;
	worker->Stop();
	if(worker->Join() != WAIT_OBJECT_0)throw wexception(L"Cannot join loader");
	Lock guard(lock_);
	threadLoad_ = NULL;
}
bool FileManager::AddArchiveFile(std::wstring path)
{
	Lock guard(lock_);
	if(mapArchiveFile_.find(path) != mapArchiveFile_.end())return true;

	ref_count_ptr<ArchiveFile> file = new ArchiveFile(path);
	if(!file->Open())return false;

	std::set<std::wstring> listKeyIn = file->GetKeyList();
	std::set<std::wstring> listKeyCurrent;
	std::map<std::wstring, ref_count_ptr<ArchiveFile> >::iterator itrFile;
	for(itrFile=mapArchiveFile_.begin() ; itrFile!=mapArchiveFile_.end() ; itrFile++)
	{
		ref_count_ptr<ArchiveFile> tFile = itrFile->second;
		std::set<std::wstring> tList = tFile->GetKeyList();
		std::set<std::wstring>::iterator itrList = tList.begin();
		for(; itrList != tList.end() ; itrList++)
		{
			listKeyCurrent.insert(*itrList);
		}
	}

	std::set<std::wstring>::iterator itrKey = listKeyIn.begin();
	for(; itrKey != listKeyIn.end() ; itrKey++)
	{
		std::wstring key = *itrKey;
		if(listKeyCurrent.find(key) == listKeyCurrent.end())continue;

		std::wstring log = StringUtility::Format(L"archive file entry already exists[%s]", key.c_str());
		Logger::WriteTop(log);
		throw wexception(log.c_str());
	}

	mapArchiveFile_[path] = file;
	return true;
}
bool FileManager::RemoveArchiveFile(std::wstring path)
{
	Lock guard(lock_);
	mapArchiveFile_.erase(path);
	return true;
}
ref_count_ptr<FileReader> FileManager::GetFileReader(std::wstring path)
{
	std::wstring orgPath = path;
	path = PathProperty::GetUnique(path);

	ref_count_ptr<FileReader> res = NULL;
	ref_count_ptr<File> fileRaw = new File(path);
	if(fileRaw->IsExists())
	{
		res = new ManagedFileReader(fileRaw, NULL);
	}
	else
	{
		Lock guard(lock_);
		std::vector<ref_count_ptr<ArchiveFileEntry> > listEntry;

		std::map<ArchiveFileEntry*, std::wstring> mapArchivePath;
		std::wstring key = PathProperty::GetFileName(path);
		std::map<std::wstring, ref_count_ptr<ArchiveFile> >::iterator itr;
		for(itr=mapArchiveFile_.begin() ; itr!=mapArchiveFile_.end() ; itr++)
		{
			std::wstring pathArchive = itr->first;
			ref_count_ptr<ArchiveFile> fileArchive = itr->second;
			if(!fileArchive->IsExists(key))continue;

			ref_count_ptr<File> file = new File(pathArchive);
			std::vector<ref_count_ptr<ArchiveFileEntry> > list = fileArchive->GetEntryList(key);
			listEntry.insert(listEntry.end(), list.begin(), list.end());
			for(int iEntry = 0 ; iEntry < list.size() ; iEntry++)
			{
				ref_count_ptr<ArchiveFileEntry> entry = list[iEntry];
				ArchiveFileEntry* addr = entry.GetPointer();
				mapArchivePath[addr] = pathArchive;
			}
		}

		if(listEntry.size() == 1)
		{
			ref_count_ptr<ArchiveFileEntry> entry = listEntry[0];
			ArchiveFileEntry* addr = entry.GetPointer();
			std::wstring pathArchive = mapArchivePath[addr];
			ref_count_ptr<File> file = new File(pathArchive);
			res = new ManagedFileReader(file, entry);
		}
		else
		{
			std::wstring module = PathProperty::GetModuleDirectory();
			module = PathProperty::GetUnique(module);

			std::wstring target = PathProperty::GetFileDirectory(path);
			for(int iEntry = 0 ; iEntry < listEntry.size() ; iEntry++)
			{
				ref_count_ptr<ArchiveFileEntry> entry = listEntry[iEntry];
				std::wstring dir = entry->GetDirectory();
				std::wstring root = PathProperty::GetFileDirectory(entry->GetArchivePath());
				if(target != PathProperty::GetUnique(root + dir) && target != PathProperty::GetUnique(module + dir))continue;

				ArchiveFileEntry* addr = entry.GetPointer();
				std::wstring pathArchive = mapArchivePath[addr];
				ref_count_ptr<File> file = new File(pathArchive);
				res = new ManagedFileReader(file, entry);
				break;
			}
		}

	}
	if(res != NULL)res->_SetOriginalPath(orgPath);
	return res;
}

ref_count_ptr<ByteBuffer> FileManager::_GetByteBuffer(ref_count_ptr<ArchiveFileEntry> entry)
{
	ref_count_ptr<ByteBuffer> res = NULL;
	try
	{
		Lock lock(lock_);
		std::wstring key = entry->GetArchivePath() + L"|" + entry->GetDirectory() + entry->GetName();
		if(mapByteBuffer_.find(key) != mapByteBuffer_.end())
		{
			res = mapByteBuffer_[key];
		}
		else
		{
			res = ArchiveFile::CreateEntryBuffer(entry);
			if(res != NULL)mapByteBuffer_[key] = res;
		}
	}
	catch(...) { }

	return res;
}
void FileManager::_ReleaseByteBuffer(ref_count_ptr<ArchiveFileEntry> entry)
{
	{
		Lock lock(lock_);
		std::wstring key = entry->GetArchivePath() + L"|" + entry->GetDirectory() + entry->GetName();
		if(mapByteBuffer_.find(key) == mapByteBuffer_.end())return;
		ref_count_ptr<ByteBuffer> buffer = mapByteBuffer_[key];
		if(buffer.GetReferenceCount() == 2)
		{
			mapByteBuffer_.erase(key);
		}
	}
}
void FileManager::AddLoadThreadEvent(ref_count_ptr<LoadThreadEvent> event)
{
	auto worker = _LoadWorker();
	if(worker != NULL)worker->AddEvent(event);
	else if(event->GetSource() != NULL)event->GetSource()->CancelLoad(LoadObject::CANCELLED);
}
void FileManager::AddLoadThreadListener(LoadThreadListener* listener)
{
	auto worker = _LoadWorker();
	if(worker != NULL)worker->AddListener(listener);
}
void FileManager::RemoveLoadThreadListener(LoadThreadListener* listener)
{
	auto worker = _LoadWorker();
	if(worker != NULL)worker->RemoveListener(listener);
}
static thread_local FileManager::LoadThread* currentLoader = nullptr;
void FileManager::WaitForThreadLoadComplete()
{
	auto worker = _LoadWorker();
	if(worker != NULL && currentLoader != worker.GetPointer())worker->WaitIdle();
}

FileManager::LoadThread::LoadThread() : idle_(true)
{
	idle_.SetSignal();
}
FileManager::LoadThread::~LoadThread()
{
	Stop();
	Join();
}
void FileManager::LoadThread::_Run()
{
	currentLoader = this;
	while(GetStatus() == RUN){
		if(signal_.Wait(INFINITE) != WAIT_OBJECT_0){Stop();break;}
		while(GetStatus() == RUN){
			// Removal and dispatch use listener -> queue, never the reverse.
			Lock listenerGuard(lockListener_);
			ref_count_ptr<LoadThreadEvent> event;
			{
				Lock guard(lockEvent_);
				if(listEvent_.empty())break;
				active_ = true;
				event = listEvent_.front();
				listEvent_.pop_front();
			}
			// Keep the listener registered through the entire callback and
			// release its source before allowing the listener to be destroyed.
			{
				auto target = event->GetListener();
				try{
					if(std::find(listListener_.begin(), listListener_.end(), target) != listListener_.end())
						target->CallFromLoadThread(event);
					else if(event->GetSource() != NULL)event->GetSource()->CancelLoad(LoadObject::CANCELLED);
				}catch(...){
					if(event->GetSource() != NULL)event->GetSource()->CancelLoad(LoadObject::LOAD_FAILED);
					Logger::WriteTop(event->GetPath() + L": loader callback failed");
				}
				event = NULL;
			}
			{
				Lock guard(lockEvent_);
				active_ = false;
				if(_IsIdleLocked())idle_.SetSignal();
			}
		}
	}
	currentLoader = nullptr;
	Lock guard(lockEvent_);
	if(_IsIdleLocked())idle_.SetSignal();
}
bool FileManager::LoadThread::_IsIdleLocked() const
{
	return listEvent_.empty() && !active_ && cancelling_ == 0;
}
void FileManager::LoadThread::_CancelDetached(std::list<ref_count_ptr<LoadThreadEvent>>& events)
{
	if(events.empty())return;
	// Notify and release sources without holding the queue lock.
	for(auto& event : events)
		if(event->GetSource() != NULL)event->GetSource()->CancelLoad(LoadObject::CANCELLED);
	events.clear();
	Lock guard(lockEvent_);
	--cancelling_;
	if(_IsIdleLocked())idle_.SetSignal();
}
void FileManager::LoadThread::Stop()
{
	std::list<ref_count_ptr<LoadThreadEvent>> cancelled;
	{
		Lock guard(lockEvent_);
		Thread::Stop();
		if(closing_)return;
		closing_ = true;
		cancelled.swap(listEvent_);
		if(!cancelled.empty())++cancelling_;
		signal_.SetSignal();
	}
	_CancelDetached(cancelled);
}
bool FileManager::LoadThread::IsThreadLoadComplete()
{
	Lock guard(lockEvent_);
	return _IsIdleLocked();
}
bool FileManager::LoadThread::IsThreadLoadExists(std::wstring path)
{
	bool res = false;
	{
		Lock lock(lockEvent_);
		//res = listPath_.find(path) != listPath_.end();
	}
	return res;
}
void FileManager::LoadThread::AddEvent(ref_count_ptr<FileManager::LoadThreadEvent> event)
{
	{
		Lock guard(lockEvent_);
		if(!closing_ && GetStatus() == RUN){
			listEvent_.push_back(event);
			idle_.SetSignal(false);
			signal_.SetSignal();
			return;
		}
	}
	if(event->GetSource() != NULL)event->GetSource()->CancelLoad(LoadObject::CANCELLED);
}
void FileManager::LoadThread::AddListener(FileManager::LoadThreadListener* listener)
{
	{
		Lock lock(lockListener_);
		std::list<FileManager::LoadThreadListener*>::iterator itr;
		for(itr = listListener_.begin(); itr != listListener_.end() ; itr++)
		{
			if(*itr == listener)return;
		}

		listListener_.push_back(listener);
	}
}
void FileManager::LoadThread::RemoveListener(FileManager::LoadThreadListener* listener)
{
	Lock guard(lockListener_);
	listListener_.remove(listener);
	std::list<ref_count_ptr<LoadThreadEvent>> cancelled;
	{
		Lock queue(lockEvent_);
		for(auto it = listEvent_.begin(); it != listEvent_.end();){
			auto item = it++;
			if((*item)->GetListener() == listener)
				cancelled.splice(cancelled.end(), listEvent_, item);
		}
		if(!cancelled.empty())++cancelling_;
	}
	_CancelDetached(cancelled);
}

/**********************************************************
//ManagedFileReader
**********************************************************/
ManagedFileReader::ManagedFileReader(ref_count_ptr<File> file, ref_count_ptr<ArchiveFileEntry> entry)
{
	offset_ = 0;
	file_ = file;
	entry_ = entry;

	if(entry_ == NULL)
	{
		type_ = TYPE_NORMAL;
	}
	else if(entry_->GetCompressType() == ArchiveFileEntry::CT_NON && entry_ != NULL)
	{
		type_ = TYPE_ARCHIVED;
	}
	else if(entry_->GetCompressType() != ArchiveFileEntry::CT_NON && entry_ != NULL)
	{
		type_ = TYPE_ARCHIVED_COMPRESSED;
	}
}
ManagedFileReader::~ManagedFileReader()
{
	Close();
}
bool ManagedFileReader::_Open(bool snapshot)
{
	bool res = false;
	offset_ = 0;
	snapshotSize_ = -1;
	if(type_ == TYPE_NORMAL)
	{
		if(!file_->Open())return false;
		// File::Open permits FILE_SHARE_READ only. Keep the checked size
		// for this handle while reading the snapshot, including ReadExact.
		int size = file_->GetSize();
		if(snapshot)snapshotSize_ = size;
		res = size >= 0;
	}
	else if(type_ == TYPE_ARCHIVED)
	{
		res = file_->Open() && file_->GetSize() >= 0;
		if(res)
		{
			res = Seek(0);
		}
	}
	else if(type_ == TYPE_ARCHIVED_COMPRESSED)
	{
		buffer_ = FileManager::GetBase()->_GetByteBuffer(entry_);
		res = buffer_ != NULL;
	}
	return res;
}
void ManagedFileReader::Close()
{
	snapshotSize_ = -1;
	if(file_ != NULL)file_->Close();
	if(buffer_ != NULL)
	{
		buffer_ = NULL;
		FileManager::GetBase()->_ReleaseByteBuffer(entry_);
	}
}
int ManagedFileReader::GetFileSize()
{
	int res = 0;
	if(type_ == TYPE_NORMAL)res = snapshotSize_ >= 0 ? snapshotSize_ : file_->GetSize();
	else if(type_ == TYPE_ARCHIVED )res = entry_->GetDataSize();
	else if(type_ == TYPE_ARCHIVED_COMPRESSED && buffer_ != NULL)res = buffer_->GetSize();
	return res;
}
DWORD ManagedFileReader::Read(LPVOID buf,DWORD size)
{
	int end = GetFileSize();
	if(!buf || offset_ < 0 || end <= offset_)return 0;
	DWORD count = (std::min)(size, (DWORD)(end - offset_));
	if(type_ == TYPE_ARCHIVED_COMPRESSED)
		memcpy(buf, buffer_->GetPointer(offset_), count);
	else count = file_->Read(buf, count);
	offset_ += count;
	return count;
}
BOOL ManagedFileReader::SetFilePointerBegin()
{
	return Seek(0);
}
BOOL ManagedFileReader::SetFilePointerEnd()
{
	return Seek(GetFileSize());
}
BOOL ManagedFileReader::Seek(LONG offset)
{
	if(offset < 0 || offset > GetFileSize())return FALSE;
	if(type_ == TYPE_ARCHIVED_COMPRESSED){
		if(buffer_ == NULL)return FALSE;
	}else{
		int base = type_ == TYPE_ARCHIVED ? entry_->GetOffset() : 0;
		if(base < 0 || offset > INT_MAX - base || !file_->Seek(base + offset))return FALSE;
	}
	offset_ = offset;
	return TRUE;
}
LONG ManagedFileReader::GetFilePointer()
{
	LONG res = 0;
	if(type_ == TYPE_NORMAL)
	{
		res = file_->GetFilePointer();
	}
	else if(type_ == TYPE_ARCHIVED)
	{
		res = file_->GetFilePointer() - entry_->GetOffset();
	}
	else if(type_ == TYPE_ARCHIVED_COMPRESSED)
	{
		if(buffer_ != NULL)
		{
			res = offset_;
		}
	}
	return res;
}
bool ManagedFileReader::IsArchived()
{
	return type_ != TYPE_NORMAL;
}
bool ManagedFileReader::IsCompressed()
{
	return type_ == TYPE_ARCHIVED_COMPRESSED;
}

#include "ArchiveCodec.hpp"
#include <zlib.h>
#include"GstdUtility.hpp"
#include"Logger.hpp"

using namespace gstd;

// The public writer also marks unmodified data CT_COMPRESS. Only decode
// a compressed table or entries whose stored and expanded sizes differ.
bool archive_detail::InflateArchive(ByteBuffer& input, ByteBuffer& output, int limit)
{
	z_stream stream = {};
	stream.next_in = reinterpret_cast<Bytef*>(input.GetPointer());
	stream.avail_in = input.GetSize();
	if(inflateInit(&stream) != Z_OK)return false;
	struct EndInflate {
		z_stream* stream;
		~EndInflate(){inflateEnd(stream);}
	} cleanup = {&stream};
	unsigned char chunk[32768];
	int status;
	do {
		stream.next_out = chunk;
		stream.avail_out = sizeof(chunk);
		status = inflate(&stream, Z_NO_FLUSH);
		if(status != Z_OK && status != Z_STREAM_END)return false;
		int produced = sizeof(chunk) - stream.avail_out;
		if(produced > limit - output.GetOffset())return false;
		output.Write(chunk, produced);
	} while(status != Z_STREAM_END);
	output.Seek(0);
	return stream.avail_in == 0;
}

ref_count_ptr<ByteBuffer> ArchiveFile::CreateEntryBuffer(ref_count_ptr<ArchiveFileEntry> entry)
{
	ref_count_ptr<ByteBuffer> res;
	File file(entry->GetArchivePath());
	try
	{
		if(!file.Open() || !file.Seek(entry->GetOffset()))throw wexception(L"Cannot seek archive");
		const int limit = 512*1024*1024;
		int size = entry->GetDataSize();
		if(size < 0 || size > limit)throw wexception(L"Invalid expanded size");
		res = new ByteBuffer();
		if(entry->GetCompressType() == ArchiveFileEntry::CT_NON || entry->GetCompressedDataSize() == size){
			res->SetSize(file.CheckLength(size, limit));
			file.ReadExact(res->GetPointer(), size);
		}else{
			ByteBuffer input;
			input.SetSize(file.CheckLength(entry->GetCompressedDataSize(), limit));
			file.ReadExact(input.GetPointer(), input.GetSize());
			if(!archive_detail::InflateArchive(input, *res, size) || res->GetSize() != size)
				throw wexception(L"Invalid compressed entry");
		}
	}
	catch(...){
		Logger::WriteTop(entry->GetArchivePath() + L": archive entry read/decode failed: " + entry->GetName());
		return NULL;
	}
	return res;
}
/*
ref_count_ptr<ByteBuffer> ArchiveFile::GetBuffer(std::string name)
{
	if(!IsExists(name))return NULL;

	if(!file_->Open())return NULL;

	ref_count_ptr<ByteBuffer> res = new ByteBuffer();
	ref_count_ptr<ArchiveFileEntry> entry = mapEntry_[name];
	int offset = entry->GetOffset();
	int size = entry->GetDataSize();

	res->SetSize(size);
	file_->Seek(offset);
	file_->Read(res->GetPointer(), size);

	file_->Close();
	return res;
}
*/

/**********************************************************
//Compressor
**********************************************************/
Compressor::Compressor()
{

}
Compressor::~Compressor()
{


}
bool Compressor::Compress(ByteBuffer& bufIn, ByteBuffer& bufOut)
{
	//TODO 要独自の圧縮を実装
	//公開ソースでは、受け渡されたデータをそのまま返す
	bool res = true;

	int inputSize = bufIn.GetSize();
	bufOut.SetSize(inputSize);
	memcpy(bufOut.GetPointer(0), bufIn.GetPointer(0), inputSize);

	return res;
}

/**********************************************************
//DeCompressor
**********************************************************/
DeCompressor::DeCompressor()
{

}
DeCompressor::~DeCompressor()
{

}

bool DeCompressor::DeCompress(ByteBuffer& bufIn, ByteBuffer& bufOut)
{
	//TODO 要独自の圧縮を実装
	//公開ソースでは、受け渡されたデータをそのまま返す
	bool res = true;

	int inputSize = bufIn.GetSize();
	bufOut.SetSize(inputSize);
	memcpy(bufOut.GetPointer(0), bufIn.GetPointer(0), inputSize);
	return res;
}

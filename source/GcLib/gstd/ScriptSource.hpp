#pragma once
#include "File.hpp"
#include <climits>

namespace gstd {
namespace ScriptSource {
	// Scanner uses signed byte offsets and appends up to two terminator bytes.
	constexpr size_t MaxBytes = INT_MAX - 2;

	inline int CheckedSize(size_t bytes, size_t extra = 0)
	{
		if(bytes > MaxBytes || extra > MaxBytes - bytes)
			throw wexception(L"Script source exceeds the scanner byte limit");
		return static_cast<int>(bytes + extra);
	}

	// Version-aware readers defer validation until they can report the
	// physical location and distinguish a legacy I/O error from a 4 diagnostic.
	inline void Read(Reader& reader, int size, const std::wstring& path, std::vector<char>& result,
		bool validateWide = true)
	{
		try
		{
			reader.CheckLength(size, static_cast<int>(MaxBytes));
			std::vector<char> bytes(size);
			reader.ReadExact(bytes.data(), size);
			if(validateWide && (size & 1) && Encoding::IsUtf16Le(bytes.data(), size))
				throw wexception(L"Incomplete UTF-16LE code unit");
			result.swap(bytes);
		}
		catch(wexception& error)
		{
			throw wexception(error.GetMessage() + L" [" + path + L"]");
		}
	}

	inline void SetWide(std::vector<char>& result, const std::wstring& text, bool bom)
	{
		const size_t prefix = bom ? 2 : 0;
		if(text.size() > (MaxBytes - prefix) / sizeof(wchar_t))
			throw wexception(L"Converted script exceeds the scanner byte limit");
		const size_t bytes = text.size() * sizeof(wchar_t);
		result.resize(prefix + bytes);
		if(bom)memcpy(result.data(), Encoding::BOM_UTF16LE, prefix);
		if(bytes)memcpy(result.data() + prefix, text.data(), bytes);
	}
}
}

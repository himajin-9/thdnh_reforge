#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace gstd {
namespace ScriptVersion {

// These identifiers are for the compiler/tests. Editor log v1 keeps its own codes.
struct Diagnostic {
	const char* id = nullptr;
	int line = 0;
	std::wstring message;
	int column = 0; // one-based UTF-16 code units, zero if unknown
	int scalar = 0;
	int byte = -1;  // physical byte offset, including any BOM
};

struct Result {
	int effective = 3;
	int declared = 0;
	int line = 0;
	std::vector<Diagnostic> warnings;
	Diagnostic error;
	bool Accepted() const { return !error.id; }
};

// Only ASCII syntax is needed. Walk the original bytes without normalizing the
// file or treating the trail byte of a CP932 character as an escape.
class Reader {
	const unsigned char* bytes_;
	size_t size_;
	size_t pos_ = 0;
	int line_ = 1;
	bool wide_ = false;
	bool cp932_ = true;
	bool comment_ = false;

	int Peek() const {
		if (pos_ >= size_) return -1;
		if (!wide_) return bytes_[pos_];
		if (size_ - pos_ < 2) return -1;
		return bytes_[pos_] + 256 * bytes_[pos_ + 1];
	}
	void Next() {
		const int c = Peek();
		if (c < 0) return;
		pos_ += wide_ ? 2 : 1;
		if (!wide_ && cp932_ && ((0x81 <= c && c <= 0x9f) || (0xe0 <= c && c <= 0xfc)) && pos_ < size_) {
			const int trail = bytes_[pos_];
			if (0x40 <= trail && trail <= 0xfc && trail != 0x7f) ++pos_;
		}
		if (c == '\r' && Peek() == '\n') pos_ += wide_ ? 2 : 1;
		if (c == '\r' || c == '\n') ++line_;
	}
	bool Take(int c) {
		if (Peek() != c) return false;
		Next();
		return true;
	}
	void Spaces() {
		while (Take(' ') || Take('\t')) {}
	}
	bool AtEndOfLine() const { return Peek() < 0 || Peek() == '\r' || Peek() == '\n'; }
	void Trivia() {
		while (!AtEndOfLine()) {
			if (comment_) {
				if (Take('*')) {
					if (Take('/')) comment_ = false;
				} else Next();
			} else if (Take('/')) {
				if (Take('/')) {
					while (!AtEndOfLine()) Next();
				} else if (Take('*')) comment_ = true;
				else {
					pos_ -= wide_ ? 2 : 1;
					break;
				}
			} else if (!Take(' ') && !Take('\t')) break;
		}
	}
	void SkipToken() {
		const int c = Peek();
		Next();
		if (c != '"' && c != '\'') return;
		while (Peek() >= 0 && !Take(c)) {
			Take('\\');
			Next();
		}
	}
	bool Name(const char* name = "ScriptVersion") {
		Spaces();
		for (const char* p = name; *p; ++p) if (!Take(*p)) return false;
		const int c = Peek();
		return !(('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') ||
			('0' <= c && c <= '9') || c == '_');
	}
	bool Number(std::wstring& digits, size_t* afterBracket = nullptr) {
		Spaces();
		if (!Take('[')) return false;
		Spaces();
		bool zero = false;
		while (Take('0')) zero = true;
		while ('0' <= Peek() && Peek() <= '9') {
			digits += static_cast<wchar_t>(Peek());
			Next();
		}
		if (digits.empty() && zero) digits = L"0";
		Spaces();
		if (!Take(']')) return false;
		if (afterBracket) *afterBracket = pos_;
		Trivia();
		return AtEndOfLine() && !digits.empty() && digits != L"0";
	}
	void Declaration(Result& result) {
		std::wstring digits;
		if (!Number(digits)) {
			result.error = {"version.invalid", line_, L"Expected #ScriptVersion[positive decimal integer]."};
			return;
		}
		// Compare decimal digits before converting. Even a very long number must
		// never wrap to a supported version.
		if (digits.size() > 1 || digits[0] > L'4') {
			result.error = {"version.unsupported", line_,
				L"Unsupported #ScriptVersion[" + digits + L"]. Supported versions: 3 and 4 (1/2 use 3)."};
			return;
		}
		const int declared = digits[0] - L'0';
		if (result.declared) {
			const std::wstring previous = L" (first declaration at line " + std::to_wstring(result.line) + L").";
			if (result.declared != declared) {
				result.error = {"version.conflict", line_, L"Conflicting #ScriptVersion" + previous};
			} else {
				Diagnostic duplicate{"version.duplicate", line_, L"Duplicate #ScriptVersion[" + digits + L"]" + previous};
				if (declared == 4) result.error = duplicate;
				else result.warnings.push_back(duplicate);
			}
			return;
		}
		result.declared = declared;
		result.line = line_;
		result.effective = declared < 3 ? 3 : declared;
		if (declared < 3) result.warnings.push_back({"version.legacy", line_,
			L"Legacy #ScriptVersion[" + digits + L"] uses compatibility version 3."});
	}
public:
	Reader(const char* data, size_t size, bool utf8 = false)
		: bytes_(reinterpret_cast<const unsigned char*>(data)), size_(size), cp932_(!utf8) {
		wide_ = !utf8 && size_ >= 2 && bytes_[0] == 0xff && bytes_[1] == 0xfe;
		if (wide_) pos_ = 2;
		if (utf8 && size_ >= 3 && bytes_[0] == 0xef && bytes_[1] == 0xbb && bytes_[2] == 0xbf) pos_ = 3;
	}

	// The expanded compiler buffer is either CP932 or BOM-prefixed UTF-16LE.
	// Use the same physical breaks as the per-file version reader.
	static int LineAt(const std::vector<char>& bytes, size_t offset) {
		Reader cursor(bytes.data(), bytes.size());
		while (cursor.pos_ < offset && cursor.Peek() >= 0) cursor.Next();
		return cursor.line_;
	}

	static std::pair<size_t, size_t> LinePreview(const std::vector<char>& bytes, int line) {
		Reader cursor(bytes.data(), bytes.size());
		while (cursor.line_ < line && cursor.Peek() >= 0) cursor.Next();
		const size_t begin = cursor.pos_;
		while (!cursor.AtEndOfLine() && cursor.pos_ - begin < 256) {
			const int c = cursor.Peek();
			if (!c) break; // The expanded buffer includes a trailing terminator.
			cursor.Next();
			if (cursor.wide_ && c >= 0xd800 && c <= 0xdbff &&
				cursor.Peek() >= 0xdc00 && cursor.Peek() <= 0xdfff) cursor.Next();
		}
		return {begin, cursor.pos_};
	}

	// The parser is already past the BOM and at a leading '#'. Only a block
	// still open at EOL needs the parser's normal comment and line tracking.
	// The original file's Read() remains responsible for version decisions.
	static size_t MultilineHeaderLength(const char* start, size_t size, bool wide) {
		Reader cursor(start, size);
		cursor.wide_ = wide;
		if (!cursor.Take('#') || !cursor.Name()) return 0;
		std::wstring digits;
		size_t end = 0;
		return cursor.Number(digits, &end) && cursor.comment_ ? end : 0;
	}

	Result Read(int parent = 0, int* encodingLine = nullptr) {
		Result result;
		if (parent) result.effective = parent;
		while (Peek() >= 0 && result.Accepted()) {
			Trivia();
			if (Take('#')) {
				const size_t start = pos_;
				if (Name()) Declaration(result);
				else if (encodingLine) {
					pos_ = start;
					if (Name("ScriptEncoding")) *encodingLine = line_;
				}
			}
			while (!AtEndOfLine()) {
				Trivia();
				if (!AtEndOfLine()) SkipToken();
			}
			Next();
		}
		if (result.Accepted() && parent && result.effective != parent) {
			result.error = {"version.include", result.line,
				L"Expected include version " + std::to_wstring(parent) + L", declared " +
				std::to_wstring(result.declared) + L"."};
		}
		return result;
	}
};

template<class Bytes>
Result Inspect(const Bytes& source, int parent = 0) {
	return Reader(source.data(), source.size()).Read(parent);
}

}
}

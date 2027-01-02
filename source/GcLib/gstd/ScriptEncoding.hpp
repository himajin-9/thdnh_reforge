#pragma once

#include "ScriptSource.hpp"
#include "ScriptVersion.hpp"
#include <cstring>
#include <map>
#include <memory>

namespace gstd {
namespace ScriptEncoding {

// This is the physical encoding, not the representation passed to the VM.
enum class Format { Auto = 0, Cp932 = Encoding::SHIFT_JIS, Utf16LE = Encoding::UTF16LE, Utf8 = CP_UTF8 };
// Keys use the same resolved PathProperty::GetUnique names as the input cache.
using Overrides = std::map<std::wstring, Format>;

inline Format Choice(const Overrides& files, const std::wstring& path) {
	const auto it = files.find(path);
	return it == files.end() ? Format::Auto : it->second;
}

struct Position {
	int line = 0;
	int scalar = 0;
	int column = 0;
	int byte = -1;
};

// One byte per scalar, no copy of the original text. CRLF occupies one line
// boundary. A four-byte scalar uses two UTF-16 units in every supported input.
class Positions {
	struct Line { int first, byte; };
	std::vector<Line> lines_;
	std::vector<unsigned char> widths_;
public:
	explicit Positions(int bom) { lines_.push_back({0, bom}); }
	int Count() const { return static_cast<int>(lines_.size()); }
	void Append(int bytes) { widths_.push_back(static_cast<unsigned char>(bytes)); }
	void NewLine(int byte) { lines_.push_back({static_cast<int>(widths_.size()), byte}); }

	Position At(int line, int scalar) const {
		if (line < 1 || line > Count() || scalar < 1) return {};
		const Line& start = lines_[line - 1];
		const int end = line == Count() ? static_cast<int>(widths_.size()) : lines_[line].first;
		if (scalar - 1 > end - start.first) return {};
		Position pos{line, scalar, scalar, start.byte};
		for (int i = start.first; i < start.first + (scalar - 1); ++i) {
			pos.byte += widths_[i];
			if (widths_[i] == 4) ++pos.column;
		}
		return pos;
	}
};

struct Source {
	ScriptVersion::Result version;
	Format format = Format::Auto;
	std::vector<char> bytes;
	std::shared_ptr<const Positions> positions;
};

namespace detail {
using Bytes = std::vector<char>;
inline bool Starts(const Bytes& data, std::initializer_list<unsigned char> prefix, size_t offset = 0) {
	return data.size() >= offset + prefix.size() && !memcmp(data.data() + offset, prefix.begin(), prefix.size());
}

inline bool Contains(const Bytes& data, char c) {
	return !data.empty() && memchr(data.data(), c, data.size());
}

inline unsigned Unit(const Bytes& data, size_t i) {
	return static_cast<unsigned char>(data[i]) | (static_cast<unsigned char>(data[i + 1]) << 8);
}

struct Candidate {
	std::wstring text;
	Position pos;
	Position firstNonAscii;
	bool valid = false;
};

// Decode without substitution. Even in comments, embedded NUL must not turn a
// physical input into a shorter script. Keep the beginning of the bad sequence.
inline Candidate Decode(const Bytes& data, Format format, int bom) {
	Candidate result;
	result.pos = {1, 1, 1, bom};
	auto& pos = result.pos;
	bool cr = false;
	const int size = static_cast<int>(data.size());
	while (pos.byte < size) {
		const int i = pos.byte;
		const int left = size - i;
		const unsigned char first = static_cast<unsigned char>(data[i]);
		int width = 1, units = 1;
		wchar_t chars[2] = {first, 0};
		if (format == Format::Utf16LE) {
			if (left < 2) return result;
			width = 2;
			chars[0] = static_cast<wchar_t>(Unit(data, i));
			if (chars[0] >= 0xdc00 && chars[0] <= 0xdfff) return result;
			if (chars[0] >= 0xd800 && chars[0] <= 0xdbff) {
				if (left < 4) return result;
				chars[1] = static_cast<wchar_t>(Unit(data, i + 2));
				if (chars[1] < 0xdc00 || chars[1] > 0xdfff) return result;
				width = 4;
				units = 2;
			}
		} else if (first >= 0x80) {
			if (!result.firstNonAscii.line) result.firstNonAscii = pos;
			const bool utf8 = format == Format::Utf8;
			if (utf8) {
				if (first < 0xc2 || first > 0xf4) return result;
				width = first < 0xe0 ? 2 : first < 0xf0 ? 3 : 4;
			} else if (IsDBCSLeadByteEx(Encoding::CP_SHIFT_JIS, first)) width = 2;
			if (width > left) return result;
			units = MultiByteToWideChar(utf8 ? CP_UTF8 : Encoding::CP_SHIFT_JIS, MB_ERR_INVALID_CHARS,
				data.data() + i, width, chars, 2);
			if (units != (width == 4 ? 2 : 1)) return result;
		}
		if (!chars[0]) return result;
		if (result.text.size() + units > (ScriptSource::MaxBytes - 2) / 2)
			throw wexception(L"Converted script exceeds the scanner byte limit");
		result.text.append(chars, units);
		if (chars[0] == '\r' || chars[0] == '\n') {
			if (chars[0] != '\n' || !cr) ++pos.line;
			pos.scalar = pos.column = 1;
		} else {
			++pos.scalar;
			pos.column += units;
		}
		cr = chars[0] == '\r';
		pos.byte += width;
	}
	result.valid = true;
	return result;
}

// Line boundaries are metadata. Even a lone CR can be a literal value.
inline std::shared_ptr<const Positions> Map(const std::wstring& text, Format format, int bom, const Bytes& raw) {
	auto map = std::make_shared<Positions>(bom);
	int byte = bom;
	for (size_t i = 0; i < text.size(); ++i) {
		const wchar_t c = text[i];
		const bool pair = c >= 0xd800 && c <= 0xdbff;
		int width;
		if (format == Format::Utf16LE) width = pair ? 4 : 2;
		else if (format == Format::Utf8) width = pair ? 4 : c < 0x80 ? 1 : c < 0x800 ? 2 : 3;
		else width = c >= 0x80 && IsDBCSLeadByteEx(Encoding::CP_SHIFT_JIS, static_cast<BYTE>(raw[byte])) ? 2 : 1;
		byte += width;
		if (pair) ++i;
		if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') continue;
		if (c == '\n' || c == '\r') map->NewLine(byte);
		else map->Append(width);
	}
	return map;
}

inline Format Directive(const Bytes& bytes, int bom) {
	std::string line;
	const int step = bom == 2 ? 2 : 1;
	for (size_t i = bom; i + step <= bytes.size(); i += step) {
		const unsigned c = step == 2 ? Unit(bytes, i) : static_cast<unsigned char>(bytes[i]);
		if (c == '\r' || c == '\n') break;
		if (c > 127) return Format::Auto;
		line += static_cast<char>(c);
	}
	const auto first = line.find_first_not_of(" \t");
	if (first == std::string::npos) return Format::Auto;
	line = line.substr(first, line.find_last_not_of(" \t") - first + 1);
	if (line == "#ScriptEncoding[UTF-8]") return Format::Utf8;
	if (line == "#ScriptEncoding[CP932]") return Format::Cp932;
	return Format::Auto;
}

// Unsupported byte orders and BOM-less UTF-16 must not accidentally compile
// as a truncated legacy script. Probe only ASCII syntax, never run this view.
inline bool WideVersion4(const Bytes& bytes, size_t first, size_t stride, bool big) {
	std::string probe;
	for (size_t i = first; i + stride <= bytes.size(); i += stride) {
		unsigned c = 0;
		for (size_t j = 0; j < stride; ++j) c = (c << 8) |
			static_cast<unsigned char>(bytes[i + (big ? j : stride - 1 - j)]);
		probe += c < 128 ? static_cast<char>(c) : '\x7f';
	}
	return ScriptVersion::Inspect(probe).declared == 4;
}

inline Source Failure(const char* id, const wchar_t* message, Position pos = {}) {
	Source rejected;
	rejected.version.effective = 4;
	rejected.version.error = {id, pos.line, message, pos.column, pos.scalar, pos.byte};
	return rejected;
}
} // detail

inline Source Conflict(Position pos = {}) {
	return detail::Failure("encoding.conflict", L"Conflicting script encoding declarations or BOM.", pos);
}

// Probe the physical declaration before selecting the decoder. Outside the
// BOM, only a backslash (escape vs CP932 trail) can change string boundaries.
inline Source Prepare(std::vector<char> bytes, int parent = 0, Format manual = Format::Auto) {
	using namespace detail;
	ScriptSource::CheckedSize(bytes.size());
	const bool wide = Starts(bytes, {0xff, 0xfe});
	const bool utf8 = Starts(bytes, {0xef, 0xbb, 0xbf});
	const int bom = wide ? 2 : utf8 ? 3 : 0;
	const bool le32 = Starts(bytes, {0xff, 0xfe, 0, 0});
	const bool be32 = Starts(bytes, {0, 0, 0xfe, 0xff});
	const bool be16 = Starts(bytes, {0xfe, 0xff});
	const bool unsupported = le32 || be32 || be16;
	const bool repeated = bom && (Starts(bytes, {0xff, 0xfe}, bom) || Starts(bytes, {0xef, 0xbb, 0xbf}, bom));
	ScriptVersion::Result old;
	if (parent != 4) {
		old = ScriptVersion::Inspect(bytes, parent);
		bool optsIn = old.declared == 4;
		if (utf8 || (!parent && !wide && !optsIn && Contains(bytes, '\\'))) {
			auto probe = ScriptVersion::Reader(bytes.data(), bytes.size(), true).Read(parent);
			optsIn = optsIn || probe.declared == 4;
			if (utf8 && (probe.declared == 4 || !probe.Accepted())) old = std::move(probe);
		}
		if (!parent && !optsIn) {
			if (unsupported || repeated) {
				const int skip = unsupported ? (be16 ? 2 : 4) : bom;
				// The marker may even precede an otherwise plain ASCII header.
				optsIn = ScriptVersion::Reader(bytes.data() + skip, bytes.size() - skip,
					!Starts(bytes, {0xff, 0xfe}, skip)).Read().declared == 4;
				if (!optsIn && unsupported) optsIn = WideVersion4(bytes, skip, skip, !le32);
			} else if (!bom && Contains(bytes, '\0') &&
					(WideVersion4(bytes, 0, 2, false) || WideVersion4(bytes, 0, 2, true)))
				return Failure("encoding.bom", L"UTF-16LE scripts require a BOM.");
		}
		if (parent == 3 || !optsIn) {
			if (wide && bytes.size() % 2) throw wexception(L"Incomplete UTF-16LE code unit");
			return {std::move(old), wide ? Format::Utf16LE : Format::Cp932, std::move(bytes), nullptr};
		}
	}
	if (unsupported || repeated) return Failure("encoding.bom", L"Unsupported or repeated script byte order mark.");

	const auto header = Directive(bytes, bom);
	const auto mark = wide ? Format::Utf16LE : utf8 ? Format::Utf8 : Format::Auto;
	if ((manual != Format::Auto && header != Format::Auto && manual != header) ||
		(mark != Format::Auto && ((header != Format::Auto && header != mark) ||
			(manual != Format::Auto && manual != mark))) || (!wide && manual == Format::Utf16LE))
		return Conflict({1, 1, 1, bom});

	Format selected = mark != Format::Auto ? mark : header != Format::Auto ? header : manual;
	Candidate decoded;
	if (selected == Format::Auto) {
		auto a = Decode(bytes, Format::Utf8, 0);
		// For pure ASCII the two interpretations are identical.
		auto b = a.valid && !a.firstNonAscii.line ? Candidate{} : Decode(bytes, Format::Cp932, 0);
		if (a.valid && b.valid && a.text != b.text)
			return Failure("encoding.ambiguous",
				L"Ambiguous script encoding. Specify #ScriptEncoding[UTF-8] or #ScriptEncoding[CP932] on line 1.",
				a.firstNonAscii);
		if (!a.valid && !b.valid) {
			// No single decoding is known. Only report a common, verified position.
			Position pos;
			if (a.pos.line == b.pos.line) pos.line = a.pos.line;
			if (a.pos.byte == b.pos.byte && a.text == b.text) pos = a.pos;
			return Failure("encoding.invalid", L"Invalid script data for both UTF-8 and CP932.", pos);
		}
		selected = a.valid ? Format::Utf8 : Format::Cp932;
		decoded = a.valid ? std::move(a) : std::move(b);
	} else decoded = Decode(bytes, selected, bom);

	if (!decoded.valid)
		return Failure("encoding.invalid", selected == Format::Utf8 ? L"Invalid UTF-8 script data." :
			selected == Format::Cp932 ? L"Invalid CP932 script data." : L"Invalid UTF-16LE script data.", decoded.pos);
	Source result;
	result.format = selected;
	result.positions = Map(decoded.text, selected, bom, bytes);
	ScriptSource::SetWide(result.bytes, decoded.text, true);
	int encodingLine = 0;
	result.version = ScriptVersion::Reader(result.bytes.data(), result.bytes.size()).Read(parent, &encodingLine);
	if (!parent && result.version.declared != 4) {
		// Never install an unconverted input under a 4 profile, or reinterpret
		// a legacy script as UTF-8 when that view did not opt into 4.
		if (old.declared == 4)
			return Failure("encoding.version", L"Script encoding and #ScriptVersion disagree.", {old.line});
		return {std::move(old), wide ? Format::Utf16LE : Format::Cp932, std::move(bytes), nullptr};
	}
	if (encodingLine > 1 || (encodingLine == 1 && header == Format::Auto))
		return Failure("encoding.directive", L"Use a single #ScriptEncoding[UTF-8] or #ScriptEncoding[CP932] on line 1.",
			{encodingLine});
	return result;
}

} // ScriptEncoding
} // gstd

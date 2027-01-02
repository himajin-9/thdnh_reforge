#include "PlayProfile.hpp"
#include "EditorRun.hpp"
#include"ScriptClient.hpp"
#include "ScriptSource.hpp"
#include "StartupLog.hpp"
#include "IntegerConversion.hpp"
#include "ScriptRandom.hpp"
#include <array>
#include"File.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//ScriptEngineData
**********************************************************/
ScriptEngineData::ScriptEngineData()
{
	encoding_ = Encoding::UNKNOWN;
	mapLine_ = new ScriptFileLineMap();
}
ScriptEngineData::~ScriptEngineData()
{
}
void ScriptEngineData::SetSource(const std::vector<char>& source)
{
	encoding_ = Encoding::SHIFT_JIS;
	if(source.size() >= 2 && Encoding::IsUtf16Le(source.data(), 2))
	{
		encoding_ = Encoding::UTF16LE;
	}
	source_ = source;
}

/**********************************************************
//ScriptEngineCache
**********************************************************/
namespace {
	struct ScriptInput {
		std::wstring path, archive, directory, name;
		int offset = 0;
		std::vector<char> bytes;

		bool Read(const std::wstring& requested, bool physical)
		{
			path = requested;
			ref_count_ptr<FileReader> reader;
			if (physical) reader = new ManagedFileReader(new File(path), NULL);
			else reader = FileManager::GetBase()->GetFileReader(path);
			if (reader == NULL || !reader->OpenForSnapshot()) return false;
			auto entry = reader->GetArchiveEntry();
			if (entry != NULL) {
				archive = entry->GetArchivePath();
				directory = entry->GetDirectory();
				name = entry->GetName();
				offset = entry->GetOffset();
			}
			ScriptSource::Read(*reader.GetPointer(), reader->GetFileSize(), path, bytes, false);
			return true;
		}

		bool SameOrigin(const ScriptInput& other) const
		{
			return path == other.path && archive == other.archive && directory == other.directory &&
				name == other.name && offset == other.offset;
		}
	};
}

// A request owns all bytes it has read. A published entry additionally owns the
// expanded source and original-line map from precisely those inputs. Machines,
// error state and random generators never enter the cache.
struct gstd::ScriptCompilation {
	CompileProfilePtr profile;
	ScriptInput root;
	ScriptEncoding::Overrides encodings;
	std::shared_ptr<const ScriptEncoding::Positions> positions;
	std::vector<ScriptInput> includes;
	std::vector<char> expanded;
	ScriptFileLineMap lines;
	std::vector<ScriptDiagnostic> warnings;
	ref_count_ptr<script_engine> program;

	bool SameKey(const ScriptCompilation& other) const
	{
		return root.SameOrigin(other.root) && *profile == *other.profile && encodings == other.encodings;
	}

	// Reuse bytes already read when an input invalidates a hit, or the
	// expander must restart after widening the root to UTF-16LE.
	const ScriptInput* Include(const std::wstring& path)
	{
		for (const auto& input : includes)
			if (input.path == path) return &input;
		ScriptInput input;
		if (!input.Read(path, profile->editorIncludes)) return nullptr;
		includes.push_back(std::move(input));
		return &includes.back();
	}

	bool Validate(const ScriptCompilation& previous)
	{
		if (root.bytes != previous.root.bytes) return false;
		// Check in expansion order. Identical ancestor bytes and search rules
		// imply the same logical child path. Resolve each backing file again.
		for (const auto& old : previous.includes) {
			const auto* input = Include(old.path);
			if (!input || !input->SameOrigin(old) || input->bytes != old.bytes) return false;
		}
		return true;
	}
};

void ScriptEngineCache::Clear()
{
	Lock guard(lock_);
	++epoch_;
	cache_.clear();
}

ScriptEngineCache::Entry ScriptEngineCache::Find(const ScriptCompilation& request, unsigned long long& epoch)
{
	Lock guard(lock_);
	epoch = epoch_;
	auto range = cache_.equal_range(request.root.path);
	for (auto it = range.first; it != range.second; ++it)
		if (request.SameKey(*it->second)) return it->second;
	return nullptr;
}

void ScriptEngineCache::Publish(Entry result, const Entry& previous, unsigned long long epoch)
{
	Lock guard(lock_);
	// No I/O or parsing under this lock. A concurrent publication or Clear
	// supersedes our snapshot, even when this compiler finishes later.
	if (epoch != epoch_) return;
	auto range = cache_.equal_range(result->root.path);
	for (auto it = range.first; it != range.second; ++it) {
		if (!result->SameKey(*it->second)) continue;
		if (it->second == previous) it->second = result;
		return;
	}
	cache_.emplace(result->root.path, result);
}

/**********************************************************
//ScriptClientBase
**********************************************************/
script_type_manager ScriptClientBase::typeManagerDefault_;
function const commonFunction[] =  
{
	//共通関数：スクリプト引数結果
	{"GetScriptArgument", ScriptClientBase::Func_GetScriptArgument, 1},
	{"GetScriptArgumentCount", ScriptClientBase::Func_GetScriptArgumentCount, 0},
	{"SetScriptResult", ScriptClientBase::Func_SetScriptResult, 1},

	//共通関数：数学系
	{"min", ScriptClientBase::Func_Min, 2},
	{"max", ScriptClientBase::Func_Max, 2},
	{"log", ScriptClientBase::Func_Log, 1},
	{"log10", ScriptClientBase::Func_Log10, 1},
	{"cos", ScriptClientBase::Func_Cos, 1},
	{"sin", ScriptClientBase::Func_Sin, 1},
	{"tan", ScriptClientBase::Func_Tan, 1},
	{"acos", ScriptClientBase::Func_Acos, 1},
	{"asin", ScriptClientBase::Func_Asin, 1},
	{"atan", ScriptClientBase::Func_Atan, 1},
	{"atan2", ScriptClientBase::Func_Atan2, 2},
	{"rand", ScriptClientBase::Func_Rand, 2},

	//共通関数：文字列操作
	{"ToString", ScriptClientBase::Func_ToString, 1},
	{"IntToString", ScriptClientBase::Func_IntToString, 1},
	{"itoa", ScriptClientBase::Func_ItoA, 1},
	{"rtoa", ScriptClientBase::Func_RtoA, 1},
	{"rtos", ScriptClientBase::Func_RtoS, 2},
	{"vtos", ScriptClientBase::Func_VtoS, 2},
	{"atoi", ScriptClientBase::Func_AtoI, 1},
	{"ator", ScriptClientBase::Func_AtoR, 1},
	{"TrimString", ScriptClientBase::Func_TrimString, 1},
	{"SplitString", ScriptClientBase::Func_SplitString, 2},

	//共通関数：パス関連
	{"GetModuleDirectory", ScriptClientBase::Func_GetModuleDirectory, 0},
	{"GetMainScriptDirectory", ScriptClientBase::Func_GetMainScriptDirectory, 0},
	{"GetCurrentScriptDirectory", ScriptClientBase::Func_GetCurrentScriptDirectory, 0},
	{"GetFileDirectory", ScriptClientBase::Func_GetFileDirectory, 1},
	{"GetFilePathList", ScriptClientBase::Func_GetFilePathList, 1},
	{"GetDirectoryList", ScriptClientBase::Func_GetDirectoryList, 1},

	//共通関数：時刻関連
	{"GetCurrentDateTimeS", ScriptClientBase::Func_GetCurrentDateTimeS, 0},

	//共通関数：デバッグ関連
	{"WriteLog", ScriptClientBase::Func_WriteLog, 1},
	{"RaiseError", ScriptClientBase::Func_RaiseError, 1},

	//共通関数：共通データ
	{"SetDefaultCommonDataArea", ScriptClientBase::Func_SetDefaultCommonDataArea, 1},
	{"SetCommonData", ScriptClientBase::Func_SetCommonData, 2},
	{"GetCommonData", ScriptClientBase::Func_GetCommonData, 2},
	{"ClearCommonData", ScriptClientBase::Func_ClearCommonData, 0},
	{"DeleteCommonData", ScriptClientBase::Func_DeleteCommonData, 1},
	{"SetAreaCommonData", ScriptClientBase::Func_SetAreaCommonData, 3},
	{"GetAreaCommonData", ScriptClientBase::Func_GetAreaCommonData, 3},
	{"ClearAreaCommonData", ScriptClientBase::Func_ClearAreaCommonData, 1},
	{"DeleteAreaCommonData", ScriptClientBase::Func_DeleteAreaCommonData, 2},
	{"CreateCommonDataArea", ScriptClientBase::Func_CreateCommonDataArea, 1},
	{"CopyCommonDataArea", ScriptClientBase::Func_CopyCommonDataArea, 2},
	{"IsCommonDataAreaExists", ScriptClientBase::Func_IsCommonDataAreaExists, 1},
	{"GetCommonDataAreaKeyList", ScriptClientBase::Func_GetCommonDataAreaKeyList, 0},
	{"GetCommonDataValueKeyList", ScriptClientBase::Func_GetCommonDataValueKeyList, 1},

	//定数
	{"NULL",constant<0>::func, 0},
};

// New names have no corresponding unqualified or v1 registration.
// The generation dictionary verifies this table against its public signatures.
static constexpr std::array<function, 2> qualifiedCommon = {{
	{"Random::Real", ScriptClientBase::Func_Random<false>, 2},
	{"Random::Int", ScriptClientBase::Func_Random<true>, 2},
}};

static constexpr std::array<function, 4> qualifiedTask = {{
	{"Task::SetSpawnGroup", ScriptClientBase::Func_SetSpawnGroup, 1},
	{"Task::StopGroup", ScriptClientBase::Func_StopGroup, 1},
	{"Task::GetGroupCount", ScriptClientBase::Func_GetGroupCount, 1},
	{"Task::EnableGroup", ScriptClientBase::Func_EnableGroup, 1},
}};

ScriptClientBase::ScriptClientBase()
{
	bError_ = false;
	engine_ = new ScriptEngineData();
	machine_ = NULL;
	mainThreadID_ = -1;
	idScript_ = ID_SCRIPT_FREE;
	valueRes_ = value();

	commonDataManager_ = new ScriptCommonDataManager();
	mt_ = new MersenneTwister();
	mt_->Initialize(timeGetTime());
	_AddFunction(commonFunction, sizeof(commonFunction)/sizeof(function), BuiltinTable::Client);
	_AddFunction(qualifiedCommon.data(), static_cast<int>(qualifiedCommon.size()), BuiltinTable::QualifiedClient);
	_AddFunction(qualifiedTask.data(), static_cast<int>(qualifiedTask.size()), BuiltinTable::QualifiedTask);
}
ScriptClientBase::~ScriptClientBase()
{
	if(machine_ != NULL)delete machine_;
	machine_ = NULL;
	engine_ =NULL;
}

void ScriptClientBase::_AddFunction(char const * name, callback f, unsigned arguments)
{
	function tFunc;
	tFunc.name = name;
	tFunc.func = f;
	tFunc.arguments = arguments;
	func_.push_back(tFunc);
	tableEnds_.emplace_back(func_.size(), BuiltinTable::Other);
}
void ScriptClientBase::_AddFunction(const function* f, int count, BuiltinTable table)
{
	if(count == 0)return;
	if(!f || count < 0 || func_.size() > static_cast<size_t>(INT_MAX - count))
		throw wexception(L"Invalid script function count");
	func_.insert(func_.end(), f, f + count);
	tableEnds_.emplace_back(func_.size(), table);
}

namespace {
	int ScalarPrefix(const std::vector<char>& source, int offset)
	{
		int count = 0;
		for(int i = offset - 2; i >= 2; i -= 2) {
			const auto unit = ScriptEncoding::detail::Unit(source, i);
			if(unit == '\r' || unit == '\n') break;
			if(unit < 0xdc00 || unit > 0xdfff) ++count;
		}
		return count;
	}

	// Generation 4 expands to BOM-prefixed UTF-16LE. Scan only the failing
	// token's line, then use the physical source map (including include prefix).
	void MapIdentifier(EditorRun::Diagnostic& out, const ScriptFileLineMap::Entry& entry,
		const std::vector<char>& source, const ScriptSite& site)
	{
		if(!entry.positions_ || site.offset < 2 || site.offset % 2 || site.width <= 0 ||
			size_t(site.offset) > source.size() || size_t(site.width) > (source.size() - site.offset) / 2)
			return;
		const int scalar = 1 + ScalarPrefix(source, site.offset);
		const auto start = entry.OriginalPosition(site.line, scalar);
		const auto end = entry.OriginalPosition(site.line, scalar + site.width);
		if(!start.line || !end.line) return;
		out.scalar = start.scalar;
		out.utf16 = start.column;
		out.endScalar = end.scalar;
		out.endUtf16 = end.column;
	}

	int OriginalLine(const ScriptFileLineMap::Entry& entry, int line)
	{
		return line > 0 && line >= entry.lineStart_ && line <= entry.lineEnd_
			? entry.lineEndOriginal_ - (entry.lineEnd_ - line) : -1;
	}
}

void ScriptClientBase::_RaiseError(int line, std::wstring message, const char* kind, const char* types)
{
	bError_ = true;
	std::wstring errorPos = _GetErrorLineSource(line);

	gstd::ref_count_ptr<ScriptFileLineMap> mapLine = engine_->GetScriptFileLineMap();
	ScriptFileLineMap::Entry entry = mapLine->GetEntry(line);
	int lineOriginal = OriginalLine(entry, line);
	if(auto* run = EditorRun::Current()){
		const int status = !strcmp(kind, "script.compile") ? 4 : !strcmp(kind, "script.io") ? 3 : 5;
		if(run->Detailed()) {
			EditorRun::Diagnostic detail;
			if(status == 4 && engine_->GetEngine() != NULL) detail.failure = engine_->GetEngine()->get_failure();
			if(status == 5 && machine_ && line > 0) detail.failure = machine_->capture_failure();
			const auto site = detail.failure ? detail.failure->site : ScriptSite{};
			// An external termination is not a failure at the last executed call.
			const int origin = status == 5 && !detail.failure ? -1 : site.line > 0 ? site.line : line;
			const auto location = mapLine->GetEntry(origin);
			const int mapped = OriginalLine(location, origin);
			if(mapped > 0) MapIdentifier(detail, location, engine_->GetSource(), site);
			if(detail.failure) {
				for(int caller : detail.failure->callers) {
					const auto frame = mapLine->GetEntry(caller);
					const int row = OriginalLine(frame, caller);
					detail.callers.push_back({row > 0 ? frame.path_ : L"", row});
				}
			}
			run->Fail(status, message, mapped > 0 ? location.path_ : L"", mapped, line, -1, &detail);
		} else {
			const bool absolute = lineOriginal > 0 && !entry.path_.empty() && !PathIsRelativeW(entry.path_.c_str());
			run->Fail(status, message, absolute ? entry.path_ : L"", lineOriginal, line);
		}
	}
	StartupLog::Detail(kind, lineOriginal, types);

	std::wstring fileName = PathProperty::GetFileName(entry.path_);

	std::wstring str = StringUtility::Format(L"[%s] %s\r\n%s \r\n%s line(行)=%d\r\n\r\n↓\r\n%s\r\n～～～",
		StringUtility::ConvertMultiToWide(kind).c_str(), message.c_str(),
		entry.path_.c_str(),
		fileName.c_str(),
		lineOriginal, 
		errorPos.c_str());
	throw ScriptException(str);
}
void ScriptClientBase::_RaiseErrorFromEngine()
{
	int line = engine_->GetEngine()->get_error_line();
	_RaiseError(line, engine_->GetEngine()->get_error_message(), "script.compile");
}
void ScriptClientBase::_RaiseErrorFromMachine()
{
	int line = machine_->get_error_line();
	const std::string& api = machine_->get_error_api();
	const std::string& types = machine_->get_error_types();
	StartupLog::NativeCall failed(api.empty() ? nullptr : api.c_str(), line);
	std::wstring message = machine_->get_error_message();
	if(!api.empty())message += L"\r\n" + StringUtility::ConvertMultiToWide("api=" + api + types);
	_RaiseError(line, message, "script.runtime", types.c_str());
}
std::wstring ScriptClientBase::_GetErrorLineSource(int line)
{
	if(line <= 0)return L"";
	const auto& source = engine_->GetSource();
	const auto range = ScriptVersion::Reader::LinePreview(source, line);
	const size_t bytes = range.second - range.first;
	if(!bytes)return L"";
	const char* start = source.data() + range.first;
	if(engine_->GetEncoding() != Encoding::UTF16LE)
		return StringUtility::ConvertMultiToWide(std::string(start, bytes), Encoding::CP_SHIFT_JIS);
	std::wstring result(bytes / sizeof(wchar_t), L'\0');
	memcpy(&result[0], start, bytes);
	return result;
}
namespace {
	// The editor launches one process per run. Never toggle this during a session.
	bool editorIncludes = false;

	// Erasing a directive can join a CR from one file to an LF from
	// another. Keep the two physical breaks distinct in the expanded buffer.
	void ReplaceInclude(std::vector<char>& source, size_t begin, size_t end,
		std::vector<char> child, int encoding)
	{
		const size_t width = encoding == Encoding::UTF16LE ? 2 : 1;
		auto joins = [width](const std::vector<char>& left, size_t at,
			const std::vector<char>& right, size_t from) {
			return at >= width && from + width <= right.size() &&
				left[at - width] == '\r' && right[from] == '\n' &&
				(width == 1 || (!left[at - 1] && !right[from + 1]));
		};
		const bool before = child.empty() ? joins(source, begin, source, end)
			: joins(source, begin, child, 0);
		const bool after = !child.empty() && joins(child, child.size(), source, end);
		ScriptSource::CheckedSize(source.size() - (end - begin), child.size() + width * (before + after));
		const char lf[] = {'\n', 0};
		if(before)child.insert(child.begin(), lf, lf + width);
		if(after)child.insert(child.end(), lf, lf + width);
		auto pos = source.erase(source.begin() + begin, source.begin() + end);
		source.insert(pos, child.begin(), child.end());
	}

	std::wstring ResolveEditorInclude(std::wstring name, const std::wstring& origin)
	{
		name = PathProperty::ReplaceYenToSlash(name);
		if(name.empty() || name.find(L':') != std::wstring::npos ||
		   name.find(L"//") == 0 || name.find(L'\0') != std::wstring::npos)return L"";
		const bool local = name.find(L"./") == 0 || name.find(L"../") == 0;
		if(local && (origin.empty() || PathIsRelativeW(origin.c_str())))return L"";
		const auto base = local ? PathProperty::GetFileDirectory(origin) : PathProperty::GetModuleDirectory();
		if(name[0] == L'/')name.erase(0, 1);
		if(base.empty() || base.size() + name.size() >= MAX_PATH)return L"";
		return PathProperty::GetUnique(base + name);
	}
}

void ScriptClientBase::EnableEditorIncludes()
{
	editorIncludes = true;
}

std::vector<char> ScriptClientBase::_Include(std::vector<char>& source)
{
	PlayProfile::Scope timing(PlayProfile::Include);
	//TODO とりあえず実装
	std::wstring pathSource = engine_->GetPath();
	std::vector<char> res = source;
	const bool editorIncludes = profile_->editorIncludes;
	std::set<std::wstring> setReadPath;
	
	gstd::ref_count_ptr<ScriptFileLineMap> mapLine = new ScriptFileLineMap();
	engine_->SetScriptFileLineMap(mapLine);

	mapLine->AddEntry(pathSource, 1, request_->positions ? request_->positions->Count()
		: ScriptVersion::Reader::LineAt(source, source.size()), request_->positions);

	int encoding = Encoding::SHIFT_JIS;
	int resume = 0;
	bool bEnd = false;
	while(true)
	{
		if(bEnd)break;
		Scanner scanner(res);
		encoding = scanner.GetEncoding();
		if(resume)scanner.SetCurrentPointer(resume);
	
		bEnd = true;
		while(scanner.HasNext())
		{
			Token& tok = scanner.NextScriptToken();
			if( tok.GetType() == Token::TK_EOF )//Eofの識別子が来たらファイルの調査終了
			{
				break;
			}
			else if(tok.GetType() == Token::TK_NEWLINE)
			{
				// Revisit the directive's line after replacing it. Only a newline
				// token outside strings and comments is a safe restart point.
				resume = scanner.GetCurrentPointer();
			}
			else if( tok.GetType() == Token::TK_SHARP)
			{
				int posInclude = scanner.GetCurrentPointer() - 1;
				if(encoding == Encoding::UTF16LE)posInclude--;

				tok = scanner.Next();
				if(tok.GetElement() != L"include" )continue;
				const int line = ScriptVersion::Reader::LineAt(res, posInclude);

				bEnd = false;
				int posCurrent = scanner.GetCurrentPointer();
				std::wstring wPath = scanner.Next().GetString();
				if(scanner.HasNext())
				{
					int posBeforeNewLine = scanner.GetCurrentPointer();
					if(scanner.Next().GetType() != Token::TK_NEWLINE)
					{
						source = res;
						engine_->SetSource(source);

						std::wstring error;
						error += L"New line is not found after #include.\r\n";
						error += L"(#include後に改行がありません)";
						_RaiseError(line, error, editorIncludes ? "script.compile" : "script.call");
					}
					scanner.SetCurrentPointer(posBeforeNewLine);
				}
				int posAfterInclude = scanner.GetCurrentPointer();
				scanner.SetCurrentPointer(posCurrent);

				if(editorIncludes)
				{
					const auto entry = mapLine->GetEntry(line);
					// GetEntry can return the last entry for a line outside the map.
					const auto resolved = line > 0 && line >= entry.lineStart_ && line <= entry.lineEnd_
						? ResolveEditorInclude(wPath, entry.path_) : std::wstring();
					if(resolved.empty())
					{
						engine_->SetSource(res);
						_RaiseError(line, L"Unsupported editor #include path [" + wPath + L"].", "script.compile");
					}
					wPath = resolved;
				}
				else
				{
					// "../"から始まっていたら、前に"./"をつける。
					if(wPath.find(L"../") == 0 || wPath.find(L"..\\") == 0)
					{
						wPath = L"./" + wPath;
					}

					if(wPath.find(L".\\") != std::wstring::npos || wPath.find(L"./") != std::wstring::npos)
					{	//".\"展開
						std::wstring linePath = mapLine->GetPath(line);
						std::wstring tDir = PathProperty::GetFileDirectory(linePath);
						//std::string tDir = PathProperty::GetFileDirectory(pathSource);
						wPath = tDir.substr(PathProperty::GetModuleDirectory().size()) + wPath.substr(2);
					}
					wPath = PathProperty::GetModuleDirectory() + wPath;
					wPath = PathProperty::GetUnique(wPath);
				}

				if(posInclude < 0 || posAfterInclude < posInclude || static_cast<size_t>(posAfterInclude) > res.size())
					throw wexception(L"Invalid #include range");
				bool bReadPath = setReadPath.find(wPath) != setReadPath.end();
				if(bReadPath)
				{//すでに読み込まれていた
					ReplaceInclude(res, posInclude, posAfterInclude, {}, encoding);
					break;
				}

				const ScriptInput* input = request_->Include(wPath);
				if (!input)
				{
					source = res;
					engine_->SetSource(source);

					std::wstring error;
					error += StringUtility::Format(L"#Include file is not found[%s].\r\n", wPath.c_str());
					error += StringUtility::Format(L"(#includeで置換するファイル[%s]が見つかりません)", wPath.c_str());
					_RaiseError(line, error, editorIncludes ? "script.io" : "script.call");
				}

				// Decode the physical child before inserting it. A 4 root always
				// uses a private UTF-16LE buffer. Legacy widening stays unchanged.
				auto child = ScriptEncoding::Prepare(input->bytes, profile_->version,
					ScriptEncoding::Choice(request_->encodings, wPath));
				if (!child.version.Accepted()) _ReportVersion(wPath, child.version);
				auto& placement = child.bytes;
				// Count physical lines before dropping the BOM or widening legacy
				// bytes. A byte equal to 0x0A inside a UTF-16 unit is not a line.
				const int childLines = child.positions ? child.positions->Count()
					: ScriptVersion::Reader::LineAt(placement, placement.size());
				if(Encoding::IsUtf16Le(placement.data(), ScriptSource::CheckedSize(placement.size())))
				{
					placement.erase(placement.begin(), placement.begin() + 2);

					//結合先がShiftJISの場合、結合先をUTF16LEに変換する。
					if(encoding == Encoding::SHIFT_JIS)
					{
						encoding = Encoding::UTF16LE;
						std::string sRes(res.begin(), res.end());
						std::wstring wRes = StringUtility::ConvertMultiToWide(sRes);

						ScriptSource::SetWide(res, wRes, true);
						resume = 0; // Byte offsets changed with the encoding.

						//再度scanしなおす
						break;
					}
				}
				else
				{
					//読み込み対象がShiftJis
					//結合先がUTF16LEの場合、読み込んだデータをUTF16LEに変換する。
					if(encoding == Encoding::UTF16LE)
					{
						std::string sPlacement(placement.begin(), placement.end());
						std::wstring wPlacement = StringUtility::ConvertMultiToWide(sPlacement);

						ScriptSource::SetWide(placement, wPlacement, false);
					}

				}
				// Publish warnings only after a possible legacy widening restart.
				_ReportVersion(wPath, child.version);
				// The first inserted line may follow indentation or comments.
				const int prefix = child.positions ? ScalarPrefix(res, posInclude) : 0;
				ReplaceInclude(res, posInclude, posAfterInclude, std::move(placement), encoding);
				mapLine->AddEntry(wPath, line, childLines, child.positions, prefix);
				setReadPath.insert(wPath);

				if(false)
				{
					static int countTest = 0;
					static std::wstring tPath = L"";
					if(tPath != pathSource)
					{
						countTest = 0;
						tPath = pathSource;
					}
					std::wstring pathTest = PathProperty::GetModuleDirectory() + StringUtility::Format(L"temp\\script_%s%03d.txt", PathProperty::GetFileName(pathSource).c_str(), countTest);
					File file(pathTest);
					file.CreateDirectory();
					file.Create();
					file.Write(&res[0], res.size());

					std::string strNewLine = "\r\n";
					std::wstring strNewLineW = L"\r\n";
					if(encoding == Encoding::UTF16LE)
					{
						file.Write(&strNewLineW[0] , strNewLine.size() * sizeof(wchar_t));
						file.Write(&strNewLineW[0] , strNewLine.size() * sizeof(wchar_t));
					}
					else
					{
						file.Write(&strNewLine[0] , strNewLine.size());
						file.Write(&strNewLine[0] , strNewLine.size());
					}

					std::list<ScriptFileLineMap::Entry> listEntry = mapLine->GetEntryList();
					std::list<ScriptFileLineMap::Entry>::iterator itr = listEntry.begin();
					for(; itr != listEntry.end() ; itr++)
					{
						if(encoding == Encoding::UTF16LE)
						{
							ScriptFileLineMap::Entry entry = (*itr);
							std::wstring strPath = entry.path_ + L"\r\n";
							std::wstring strLineStart = StringUtility::Format(   L"  lineStart   :%4d\r\n", entry.lineStart_);
							std::wstring strLineEnd = StringUtility::Format(     L"  lineEnd     :%4d\r\n", entry.lineEnd_);
							std::wstring strLineStartOrg = StringUtility::Format(L"  lineStartOrg:%4d\r\n", entry.lineStartOriginal_);
							std::wstring strLineEndOrg = StringUtility::Format(  L"  lineEndOrg  :%4d\r\n", entry.lineEndOriginal_);
						
							file.Write(&strPath[0] , strPath.size() * sizeof(wchar_t));
							file.Write(&strLineStart[0] , strLineStart.size() * sizeof(wchar_t));
							file.Write(&strLineEnd[0] , strLineEnd.size() * sizeof(wchar_t));
							file.Write(&strLineStartOrg[0] , strLineStartOrg.size() * sizeof(wchar_t));
							file.Write(&strLineEndOrg[0] , strLineEndOrg.size() * sizeof(wchar_t));
							file.Write(&strNewLineW[0] , strNewLineW.size() * sizeof(wchar_t));
						}
						else
						{
							ScriptFileLineMap::Entry entry = (*itr);
							std::string strPath = StringUtility::ConvertWideToMulti(entry.path_) + "\r\n";
							std::string strLineStart = StringUtility::Format(   "  lineStart   :%4d\r\n", entry.lineStart_);
							std::string strLineEnd = StringUtility::Format(     "  lineEnd     :%4d\r\n", entry.lineEnd_);
							std::string strLineStartOrg = StringUtility::Format("  lineStartOrg:%4d\r\n", entry.lineStartOriginal_);
							std::string strLineEndOrg = StringUtility::Format(  "  lineEndOrg  :%4d\r\n", entry.lineEndOriginal_);
						
							file.Write(&strPath[0] , strPath.size());
							file.Write(&strLineStart[0] , strLineStart.size());
							file.Write(&strLineEnd[0] , strLineEnd.size());
							file.Write(&strLineStartOrg[0] , strLineStartOrg.size());
							file.Write(&strLineEndOrg[0] , strLineEndOrg.size());
							file.Write(&strNewLine[0] , strNewLine.size());
						}

					}

					countTest++;
				}

				break;
			}
		}
	}

	res.push_back(0);
	if(encoding == Encoding::UTF16LE)
	{
		res.push_back(0);
	}

	return res;
}
bool ScriptClientBase::_CreateEngine()
{
	PlayProfile::Scope timing(PlayProfile::Parse);
	auto* run = EditorRun::Current();
	engine_->SetEngine(new script_engine(&typeManagerDefault_, engine_->GetSource(), profile_, run && run->Detailed()));
	return true;
}

void ScriptClientBase::_Warn(const ScriptDiagnostic& warning)
{
	diagnostics_.push_back(warning);
	if (auto* run = EditorRun::Current())
		run->Warning(warning.detail.message, warning.path, warning.detail.line, warning.detail.id);
	else Logger::WriteTop(warning.path + L"(" + std::to_wstring(warning.detail.line) + L"): " + warning.detail.message);
}

void ScriptClientBase::_ReportVersion(const std::wstring& path, const ScriptVersion::Result& version)
{
	for (const auto& warning : version.warnings) _Warn({path, warning});
	if (version.Accepted()) return;
	bError_ = true;
	const auto& error = version.error;
	diagnostics_.push_back({path, error});
	if (auto* run = EditorRun::Current()) run->Reject(path, error);
	throw ScriptException(path + L"(" + std::to_wstring(error.line) + L"): " + error.message);
}

void ScriptClientBase::_BeginSource(const std::wstring& path)
{
	// A machine borrows its engine. Destroy it before replacing the request,
	// including when a caller reuses the same client after a failed compile.
	delete machine_;
	machine_ = NULL;
	engine_ = new ScriptEngineData();
	engine_->SetPath(path);
	valueRes_ = value();
	request_.reset();
	profile_.reset();
	diagnostics_.clear();
	bError_ = true;
}

bool ScriptClientBase::SetSourceFromFile(std::wstring path)
{
	path = PathProperty::GetUnique(path);
	_BeginSource(path);
	ScriptInput input;
	if (!input.Read(path, false))
		throw gstd::wexception(ErrorUtility::GetFileNotFoundErrorMessage(path).c_str());
	const auto choice = ScriptEncoding::Choice(encodings_, path);
	if (cache_ == NULL) _SetSource(ScriptEncoding::Prepare(std::move(input.bytes), 0, choice));
	else {
		_SetSource(ScriptEncoding::Prepare(input.bytes, 0, choice));
		request_->root = std::move(input);
	}
	return true;
}

void ScriptClientBase::SetSource(std::string source)
{
	std::vector<char> vect(source.begin(), source.end());
	this->SetSource(vect);
}

void ScriptClientBase::SetSource(std::vector<char>& source)
{
	// source can refer to the previous engine's buffer.
	auto previous = engine_;
	_BeginSource(previous->GetPath());
	_SetSource(ScriptEncoding::Prepare(source, 0, ScriptEncoding::Choice(encodings_, engine_->GetPath())));
}

void ScriptClientBase::SetGeneratedSource(const std::string& source, CompileProfilePtr issuer)
{
	std::vector<char> bytes(source.begin(), source.end());
	_BeginSource(engine_->GetPath());
	if (!issuer) throw ScriptException(L"Missing generated script profile.");
	_SetSource(ScriptEncoding::Prepare(std::move(bytes), issuer->version), issuer);
}

void ScriptClientBase::_SetSource(const ScriptEncoding::Source& source, CompileProfilePtr issuer)
{
	const auto& version = source.version;
	_ReportVersion(engine_->GetPath(), version);
	// A caller sharing an already decoded root with the static checker may
	// also supply choices for the includes. Refuse a changed root selection.
	if (!issuer && version.effective == 4 && !encodings_.empty()) {
		const auto choice = ScriptEncoding::Choice(encodings_, engine_->GetPath());
		if (choice != ScriptEncoding::Format::Auto && choice != source.format)
			_ReportVersion(engine_->GetPath(), ScriptEncoding::Conflict().version);
	}
	engine_->SetSource(source.bytes);
	if (func_.size() > INT_MAX) throw wexception(L"Too many script functions");
	auto profile = std::make_shared<const CompileProfile>(version.effective, static_cast<int>(source.format),
		issuer ? issuer->editorIncludes : editorIncludes, static_cast<int>(func_.size()), func_.data(), tableEnds_);
	// Never install callbacks belonging to a different kind of script. Generated
	// bytes can have their own encoding, but must use the issuing context.
	if (issuer && !profile->SameContext(*issuer))
		throw ScriptException(L"Generated script registration context mismatch.");
	profile_ = issuer && issuer->encoding == profile->encoding ? std::move(issuer) : std::move(profile);
	request_.reset(new ScriptCompilation());
	request_->profile = profile_;
	request_->positions = source.positions;
	if (version.effective == 4) request_->encodings = encodings_;
	bError_ = false;
}

void ScriptClientBase::_CompileEngine()
{
	if (bError_ || !profile_) throw ScriptException(L"No valid script compilation request.");
	if (engine_->GetEngine() != NULL) return;
	const bool cacheable = cache_ != NULL && !request_->root.path.empty() &&
		request_->root.path == engine_->GetPath();
	unsigned long long epoch = 0;
	auto previous = cacheable ? cache_->Find(*request_, epoch) : nullptr;
	if (previous && request_->Validate(*previous)) {
		// Restore only output from the verified snapshot, never a live client.
		engine_->SetSource(previous->expanded);
		engine_->SetScriptFileLineMap(new ScriptFileLineMap(previous->lines));
		engine_->SetEngine(previous->program);
		profile_ = previous->profile;
		for (const auto& warning : previous->warnings) _Warn(warning);
		request_.reset();
		return;
	}

	const size_t rootWarnings = diagnostics_.size();
	auto source = _Include(engine_->GetSource());
	engine_->SetSource(source);
	_CreateEngine();
	if (engine_->GetEngine()->get_error()) _RaiseErrorFromEngine();
	if (cacheable) {
		request_->expanded = std::move(source);
		request_->lines = *engine_->GetScriptFileLineMap().GetPointer();
		request_->program = engine_->GetEngine();
		request_->warnings.assign(diagnostics_.begin() + rootWarnings, diagnostics_.end());
		cache_->Publish(std::move(request_), previous, epoch);
	}
	request_.reset();
}

void ScriptClientBase::Compile()
{
	PlayProfile::Scope timing(PlayProfile::Compile);
	_CompileEngine();
	if(machine_ != NULL)delete machine_;
	machine_ = new script_machine(engine_->GetEngine().GetPointer());
	if(machine_->get_error())
	{	
		bError_ = true;
		_RaiseErrorFromMachine();
	}
	machine_->data = this;
}

bool ScriptClientBase::Run()
{
	if(bError_ || !machine_)return false;
	machine_->run();
	if(machine_->get_error())
	{	
		bError_ = true;
		_RaiseErrorFromMachine();
	}
	return true;
}

bool ScriptClientBase::Run(std::string target)
{
	if(bError_ || !machine_)return false;
	if(!machine_->has_event(target))
	{
		std::wstring error;
		error += StringUtility::FormatToWide("@ not found[%s]", target.c_str());
		error += StringUtility::FormatToWide("(イベントが存在しません[%s])", target.c_str());
		_RaiseError(0, error);
	}

	Run();
	machine_->call(target);
	if(machine_->get_error())
	{	
		bError_ = true;
		_RaiseErrorFromMachine();
	}
	return true;
}
bool ScriptClientBase::IsEventExists(std::string name)
{
	if(bError_ || !machine_)return false;
	return machine_->has_event(name);
}
int ScriptClientBase::GetThreadCount()
{
	if(machine_ == NULL)return 0;
	int res = machine_->get_thread_count();
	return res;
}
void ScriptClientBase::SetArgumentValue(value v, int index)
{
	if(!gstd::CanGrowScriptList(index))return;
	if(listValueArg_.size() <= index)
	{
		listValueArg_.resize(index + 1);
	}
	listValueArg_[index] = v;
}
value ScriptClientBase::CreateRealValue(long double r)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_real_type(), (long double)r);
	return res;
}
value ScriptClientBase::CreateBooleanValue(bool b)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_boolean_type(), b);
	return res;
}
value ScriptClientBase::CreateStringValue(std::string s)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	std::wstring wstr = to_wide(s);
	value res(typeManager->get_string_type(), wstr);
	return res;
}
value ScriptClientBase::CreateStringValue(std::wstring s)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_string_type(), s);
	return res;
}
value ScriptClientBase::CreateRealArrayValue(const std::vector<long double>& list)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_string_type(), std::wstring());
	// Empty lists historically use the empty string type.
	if(list.empty())return res;
	auto* real = typeManager->get_real_type();
	auto* arrayType = typeManager->get_array_type(real);
	for(long double number : list)
		res.append(arrayType, value(real, number));
	return res;
}
value ScriptClientBase::CreateStringArrayValue(std::vector<std::string>& list)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_string_type(), std::wstring());
	for(const auto& item : list)
	{
		value data = CreateStringValue(item);
		res.append(typeManager->get_array_type(typeManager->get_string_type()), data);
	}
	
	return res;
}
value ScriptClientBase::CreateStringArrayValue(std::vector<std::wstring>& list)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_string_type(), std::wstring());
	for(const auto& item : list)
	{
		value data = CreateStringValue(item);
		res.append(typeManager->get_array_type(typeManager->get_string_type()), data);
	}
	
	return res;
}
value ScriptClientBase::CreateValueArrayValue(std::vector<value>& list)
{
	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	value res(typeManager->get_string_type(), std::wstring());
	for(int iData = 0 ; iData < list.size() ; iData++)
	{
		value data = list[iData];
		res.append(typeManager->get_array_type(typeManager->get_real_type()), data);
	}
	return res;
}
bool ScriptClientBase::IsRealValue(value& v)
{
	if(bError_)return false;
	if(!v.has_data())return false;

	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	return v.get_type() == typeManager->get_real_type();
}
bool ScriptClientBase::IsBooleanValue(value& v)
{
	if(bError_)return false;
	if(!v.has_data())return false;

	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	return v.get_type() == typeManager->get_boolean_type();
}
bool ScriptClientBase::IsStringValue(value& v)
{
	if(bError_)return false;
	if(!v.has_data())return false;

	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	return v.get_type() == typeManager->get_string_type();
}
bool ScriptClientBase::IsRealArrayValue(value& v)
{
	if(bError_)return false;
	if(!v.has_data())return false;

	script_type_manager* typeManager = GetEngine()->GetEngine().GetPointer()->get_type_manager();
	return v.get_type() == typeManager->get_array_type(typeManager->get_real_type());
}
void ScriptClientBase::CheckRunInMainThread()
{
	if(mainThreadID_ < 0)return;
	if(mainThreadID_ != GetCurrentThreadId())
	{
		std::wstring error;
		error += L"This function can call in main thread only.\r\n";
		error += L"(メインスレッド以外では実行できません。)";
		machine_->raise_error(error);
	}
}
std::wstring ScriptClientBase::_ExtendPath(std::wstring path)
{
	int line = machine_->get_current_line();
	std::wstring pathScript = GetEngine()->GetScriptFileLineMap()->GetPath(line);

	path = StringUtility::ReplaceAll(path, L"\\", L"/");
	path = StringUtility::ReplaceAll(path, L"./", pathScript);

	return path;
}

//共通関数：スクリプト引数結果
value ScriptClientBase::ReadArgument(const std::vector<value>& args, long double position, const wchar_t* error)
{
	const int index = gstd::ScriptIndex(position);
	if(index < 0 || static_cast<size_t>(index) >= args.size())
		throw gstd::wexception(error);
	return args[index];
}
value ScriptClientBase::Func_GetScriptArgument(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	return ReadArgument(script->listValueArg_, argv[0].as_real(),
		L"Invalid script argument index.\r\n(スクリプト引数のインデックスが不正です。)");
}
value ScriptClientBase::Func_GetScriptArgumentCount(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	const size_t res = script->listValueArg_.size();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
value ScriptClientBase::Func_SetScriptResult(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	script->valueRes_ = argv[0];
	return value();
}

//組み込み関数：数学系
value ScriptClientBase::Func_Min(script_machine* machine, int argc, value const * argv)
{
	long double v1 = argv[0].as_real();
	long double v2 = argv[1].as_real();
	long double res = v1 <= v2 ? v1 : v2;
	return value(machine->get_engine()->get_real_type(), res);
}
value ScriptClientBase::Func_Max(script_machine* machine, int argc, value const * argv)
{
	long double v1 = argv[0].as_real();
	long double v2 = argv[1].as_real();
	long double res = v1 >= v2 ? v1 : v2;
	return value(machine->get_engine()->get_real_type(), res);
}
value ScriptClientBase::Func_Log(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)log(argv[0].as_real()));
}
value ScriptClientBase::Func_Log10(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)log10(argv[0].as_real()));
}
value ScriptClientBase::Func_Cos(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)cos(Math::DegreeToRadian(argv[0].as_real())));
}
value ScriptClientBase::Func_Sin(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)sin(Math::DegreeToRadian(argv[0].as_real())));
}
value ScriptClientBase::Func_Tan(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)tan(Math::DegreeToRadian(argv[0].as_real())));
}
value ScriptClientBase::Func_Acos(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)Math::RadianToDegree(acos(argv[0].as_real())));
}
value ScriptClientBase::Func_Asin(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)Math::RadianToDegree(asin(argv[0].as_real())));
}
value ScriptClientBase::Func_Atan(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)Math::RadianToDegree(atan(argv[0].as_real())));
}
value ScriptClientBase::Func_Atan2(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(),(long double)Math::RadianToDegree(atan2(argv[0].as_real(),argv[1].as_real())));
}
value ScriptClientBase::Func_Rand(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	script->CheckRunInMainThread();

	double min=argv[0].as_real();
	double max=argv[1].as_real();
	long double res = script->mt_->GetReal(min, max);
	return value(machine->get_engine()->get_real_type(),res);
}

// No implicit conversion: an invalid argument must not reset inheritance,
// close a numeric group, or alias a user-supplied string.
static bool is_group_name(script_machine* machine, const value& arg)
{
	return arg.has_data() && arg.get_type() == machine->get_engine()->get_string_type();
}

value ScriptClientBase::Func_SetSpawnGroup(script_machine* machine, int, value const* argv)
{
	return value(machine->get_engine()->get_boolean_type(),
		is_group_name(machine, *argv) && machine->set_spawn_group(argv->as_string()));
}

value ScriptClientBase::Func_StopGroup(script_machine* machine, int, value const* argv)
{
	return value(machine->get_engine()->get_boolean_type(),
		is_group_name(machine, *argv) && machine->stop_group(argv->as_string()));
}

value ScriptClientBase::Func_GetGroupCount(script_machine* machine, int, value const* argv)
{
	const int count = is_group_name(machine, *argv) ? machine->group_count(argv->as_string()) : -1;
	return value(machine->get_engine()->get_real_type(), static_cast<long double>(count));
}

value ScriptClientBase::Func_EnableGroup(script_machine* machine, int, value const* argv)
{
	return value(machine->get_engine()->get_boolean_type(),
		is_group_name(machine, *argv) && machine->enable_group(argv->as_string()));
}

template<bool Integer>
value ScriptClientBase::Func_Random(script_machine* machine, int, value const* argv)
{
	auto* script = static_cast<ScriptClientBase*>(machine->data);
	script->CheckRunInMainThread();
	if(machine->get_error()) return value();

	auto* type = machine->get_engine()->get_real_type();
	for(int i = 0; i < 2; ++i)
	{
		auto* actual = argv[i].has_data() ? argv[i].get_type() : nullptr;
		if(actual != type)
		{
			machine->argument_type_mismatch(i + 1, type, actual);
			return value();
		}
	}

	const auto lo = argv[0].as_real(), hi = argv[1].as_real();
	auto next = [script]() { return script->mt_->NextUInt32(); };
	long double result;
	const bool valid = Integer
		? script_detail::random_range::integer(lo, hi, next, result)
		: script_detail::random_range::real(lo, hi, next, result);
	if(!valid)
	{
		machine->raise_error(Integer
			? L"Random::Int requires integer bounds -2147483648 <= min < max <= 2147483648.\r\n"
			  L"(Random::Int には範囲内の整数を小さい順に指定してください)"
			: L"Random::Real requires finite binary64 bounds with min < max.\r\n"
			  L"(Random::Real には有限の実数を小さい順に指定してください)");
		return value();
	}
	return value(type, result);
}

//組み込み関数：文字列操作
value ScriptClientBase::Func_ToString(script_machine* machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_string_type(), argv[0].as_string());
}
namespace {
bool ToScriptInteger(long double number, long long& result)
{
	if(!gstd::FitsInt64(number))return false;
	result = static_cast<long long>(number);
	return true;
}
}
value ScriptClientBase::Func_IntToString(script_machine* machine, int argc, value const * argv)
{
	long long number;
	std::wstring res = ToScriptInteger(argv[0].as_real(), number) ? std::to_wstring(number) : L"error format";
	return value(machine->get_engine()->get_string_type(), res);
}
value ScriptClientBase::Func_ItoA(script_machine* machine, int argc, value const * argv)
{
	return Func_IntToString(machine, argc, argv);
}
value ScriptClientBase::Func_RtoA(script_machine* machine, int argc, value const * argv)
{
	std::wstring res = std::to_wstring(static_cast<double>(argv[0].as_real()));
	return value(machine->get_engine()->get_string_type(), res); 
}
value ScriptClientBase::Func_RtoS(script_machine* machine, int argc, value const * argv)
{
	std::string res = "";
	std::string fmtV = to_mbcs(argv[0].as_string());
	double num = argv[1].as_real();

	try
	{
		bool bF = false;
		int countIS = 0;
		int countI0 = 0;
		int countF = 0;
		
		for(int iCh = 0 ; iCh < fmtV.size() ; iCh++)
		{
			char ch = fmtV[iCh];
			if(IsDBCSLeadByte(ch))throw false;

			if(ch == '#')countIS++;
			else if(ch == '.' && bF)throw false;
			else if(ch == '.')bF = true;
			else if(ch == '0')
			{
				if(bF)countF++;
				else countI0++;
			}
		}

		std::string fmt = "";
		if(countI0 > 0 && countF >= 0)
		{
			fmt += "%0";
			fmt += StringUtility::Format("%d", countI0);
			fmt += ".";
			fmt += StringUtility::Format("%d", countF);
			fmt += "f";
		}
		else if(countIS > 0 && countF >= 0)
		{
			fmt += "%";
			fmt += StringUtility::Format("%d", countIS);
			fmt += ".";
			fmt += StringUtility::Format("%d", countF);
			fmt += "f";
		}

		if(fmt.size() > 0)
		{
			res = StringUtility::Format((char*)fmt.c_str(), num);
		}
	}
	catch(...)
	{
		res = "error format";
	}

	return value(machine->get_engine()->get_string_type(), to_wide(res)); 
}
value ScriptClientBase::Func_VtoS(script_machine* machine, int argc, value const * argv)
{
	std::string res = "";
	std::string fmtV = to_mbcs(argv[0].as_string());

	// Validate the entire format before passing exactly one argument to the CRT.
	size_t pos = 0;
	if(!fmtV.empty() && fmtV[0] == '-')++pos;
	size_t widthStart = pos;
	while(pos < fmtV.size() && fmtV[pos] >= '0' && fmtV[pos] <= '9')++pos;
	bool valid = pos > widthStart;
	if(pos < fmtV.size() && fmtV[pos] == '.')
	{
		++pos;
		while(pos < fmtV.size() && fmtV[pos] >= '0' && fmtV[pos] <= '9')++pos;
	}
	if(!valid || pos + 1 != fmtV.size())res = "error format";
	else
	{
		char type = fmtV[pos];
		fmtV.insert(0, 1, '%');
		if(type == 'd')
		{
			long long number;
			fmtV.insert(fmtV.size()-1, "I64");
			if(ToScriptInteger(argv[1].as_real(), number))res = StringUtility::Format(&fmtV[0], number);
			else res = "error format";
		}
		else if(type == 'f')res = StringUtility::Format(&fmtV[0], static_cast<double>(argv[1].as_real()));
		else if(type == 's')res = StringUtility::Format(&fmtV[0], to_mbcs(argv[1].as_string()).c_str());
		else res = "error format";
	}

	return value(machine->get_engine()->get_string_type(), to_wide(res)); 
}
value ScriptClientBase::Func_AtoI(script_machine* machine, int argc, value const * argv)
{
	std::wstring str = argv[0].as_string();
	long long num = _wcstoi64(str.c_str(), NULL, 10);
	return value(machine->get_engine()->get_real_type(), (long double)num); 
}
value ScriptClientBase::Func_AtoR(script_machine* machine, int argc, value const * argv)
{
	std::wstring str = argv[0].as_string();
	double num = StringUtility::ToDouble(str);
	return value(machine->get_engine()->get_real_type(), (long double)num); 
}
value ScriptClientBase::Func_TrimString(script_machine* machine, int argc, value const * argv)
{
	std::wstring str = argv[0].as_string();
	std::wstring res = StringUtility::Trim(str);
	return value(machine->get_engine()->get_string_type(), res); 
}
value ScriptClientBase::Func_SplitString(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	std::wstring str = argv[0].as_string();
	std::wstring delim = argv[1].as_string();
	std::vector<std::wstring> list = StringUtility::Split(str, delim);
	
	gstd::value res = script->CreateStringArrayValue(list);
	return res;
}

//共通関数：パス関連
value ScriptClientBase::Func_GetModuleDirectory(script_machine* machine, int argc, value const * argv)
{
	std::wstring res = PathProperty::GetModuleDirectory();
	return value(machine->get_engine()->get_string_type(), res);
}
value ScriptClientBase::Func_GetMainScriptDirectory(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	std::wstring path = script->GetEngine()->GetPath();
	std::wstring res = PathProperty::GetFileDirectory(path);
	return value(machine->get_engine()->get_string_type(), res);
}
value ScriptClientBase::Func_GetCurrentScriptDirectory(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	int line = machine->get_current_line();
	std::wstring path = script->GetEngine()->GetScriptFileLineMap()->GetPath(line);
	std::wstring res = PathProperty::GetFileDirectory(path);
	return value(machine->get_engine()->get_string_type(), res);
}
value ScriptClientBase::Func_GetFileDirectory(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	std::wstring path = argv[0].as_string();
	//path = StringUtility::ReplaceAll(path, "/", "\\");
	std::wstring res = PathProperty::GetFileDirectory(path);

	return value(machine->get_engine()->get_string_type(), res);
}
value ScriptClientBase::Func_GetFilePathList(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	std::wstring path = argv[0].as_string();
	std::wstring dir = PathProperty::GetFileDirectory(path);
	std::vector<std::wstring> listDir = File::GetFilePathList(dir);
	gstd::value res = script->CreateStringArrayValue(listDir);
	return res;
}
value ScriptClientBase::Func_GetDirectoryList(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script=(ScriptClientBase*)machine->data;
	std::wstring path = argv[0].as_string();
	std::wstring dir = PathProperty::GetFileDirectory(path);
	std::vector<std::wstring> listDir = File::GetDirectoryPathList(dir);
	gstd::value res = script->CreateStringArrayValue(listDir);
	return res;
}

//共通関数：時刻関連
value ScriptClientBase::Func_GetCurrentDateTimeS(script_machine* machine, int argc, value const * argv)
{
	SYSTEMTIME date;
	GetLocalTime(&date);

	std::wstring strDateTime = StringUtility::Format(
		L"%04d%02d%02d%02d%02d%02d",
		date.wYear, date.wMonth, date.wDay,
		date.wHour, date.wMinute, date.wSecond
	);
	return value(machine->get_engine()->get_string_type(), strDateTime);
}

//共通関数：デバッグ関連
value ScriptClientBase::Func_WriteLog(script_machine* machine, int argc, value const * argv)
{
	std::wstring msg = argv[0].as_string();
	if(auto* run = EditorRun::Current())run->Log(msg);
	Logger::WriteTop(msg);
	return value();
}
value ScriptClientBase::Func_RaiseError(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	std::wstring msg = argv[0].as_string();
	script->RaiseError(msg);

	return value();
}

//共通関数：共通データ
value ScriptClientBase::Func_SetDefaultCommonDataArea(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string name = to_mbcs(argv[0].as_string());
	commonDataManager->SetDefaultAreaName(name);

	return value();
}
value ScriptClientBase::Func_SetCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	std::string area = commonDataManager->GetDefaultAreaName();

	std::string key = to_mbcs(argv[0].as_string());
	value val = argv[1];
	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->SetValue(key, val);
	return value();
}
value ScriptClientBase::Func_GetCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	std::string area = commonDataManager->GetDefaultAreaName();

	std::string key = to_mbcs(argv[0].as_string());
	auto data = commonDataManager->GetData(area);
	if(data == NULL)return argv[1];
	return data->GetValue(key, argv[1]);
}
value ScriptClientBase::Func_ClearCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	std::string area = commonDataManager->GetDefaultAreaName();

	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->Clear();
	return value();
}
value ScriptClientBase::Func_DeleteCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	std::string area = commonDataManager->GetDefaultAreaName();

	std::string key = to_mbcs(argv[0].as_string());
	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->DeleteValue(key);
	return value();
}
value ScriptClientBase::Func_SetAreaCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	std::string key = to_mbcs(argv[1].as_string());
	value val = argv[2];

	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->SetValue(key, val);

	return value();
}
value ScriptClientBase::Func_GetAreaCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	std::string key = to_mbcs(argv[1].as_string());
	auto data = commonDataManager->GetData(area);
	if(data == NULL)return argv[2];
	return data->GetValue(key, argv[2]);
}
value ScriptClientBase::Func_ClearAreaCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->Clear();
	return value();
}
value ScriptClientBase::Func_DeleteAreaCommonData(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	std::string key = to_mbcs(argv[1].as_string());
	if(!commonDataManager->IsExists(area))return value();
	gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
	data->DeleteValue(key);
	return value();
}
value ScriptClientBase::Func_CreateCommonDataArea(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	commonDataManager->CreateArea(area);

	return value();
}
value ScriptClientBase::Func_CopyCommonDataArea(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string areaDest = to_mbcs(argv[0].as_string());
	std::string areaSrc = to_mbcs(argv[1].as_string());
	if(commonDataManager->IsExists(areaSrc))
		commonDataManager->CopyArea(areaDest, areaSrc);

	return value();
}
value ScriptClientBase::Func_IsCommonDataAreaExists(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::string area = to_mbcs(argv[0].as_string());
	bool res = commonDataManager->IsExists(area);
	return value(machine->get_engine()->get_boolean_type(), res);
}
value ScriptClientBase::Func_GetCommonDataAreaKeyList(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::vector<std::string> listKey = commonDataManager->GetKeyList();
	gstd::value res = script->CreateStringArrayValue(listKey);
	return res;
}
value ScriptClientBase::Func_GetCommonDataValueKeyList(script_machine* machine, int argc, value const * argv)
{
	ScriptClientBase* script = (ScriptClientBase*)machine->data;
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();

	std::vector<std::string> listKey;
	std::string area = to_mbcs(argv[0].as_string());
	if(commonDataManager->IsExists(area))
	{
		gstd::ref_count_ptr<ScriptCommonData> data = commonDataManager->GetData(area);
		listKey = data->GetKeyList();
	}
	gstd::value res = script->CreateStringArrayValue(listKey);
	return res;
}


/**********************************************************
//ScriptFileLineMap
**********************************************************/
ScriptFileLineMap::ScriptFileLineMap()
{

}
ScriptFileLineMap::~ScriptFileLineMap()
{

}
ScriptEncoding::Position ScriptFileLineMap::Entry::OriginalPosition(int line, int scalar) const
{
	if (!positions_ || line < lineStart_ || line > lineEnd_ || scalar < 1) return {};
	const int original = lineStartOriginal_ + (line - lineStart_);
	return positions_->At(original, scalar - (original == 1 ? prefix_ : 0));
}

void ScriptFileLineMap::AddEntry(std::wstring path, int lineAdd, int lineCount,
	std::shared_ptr<const ScriptEncoding::Positions> positions, int prefix)
{
	if (lineAdd <= 0 || lineCount <= 0 || lineCount - 1 > INT_MAX - lineAdd)
		throw wexception(L"Invalid script line range");
	Entry added{lineAdd, lineAdd + (lineCount - 1), 1, lineCount, std::move(path), std::move(positions), prefix};
	if (listEntry_.empty()) {
		listEntry_.push_back(std::move(added));
		return;
	}

	// Replace exactly the directive line. A parent can already be a slice
	// after an earlier expansion: both halves retain its original offset.
	auto it = listEntry_.begin();
	while (it != listEntry_.end() && it->lineEnd_ < lineAdd) ++it;
	if (it == listEntry_.end() || it->lineStart_ > lineAdd || listEntry_.back().lineEnd_ > INT_MAX - (lineCount - 1))
		throw wexception(L"Invalid script include location");
	Entry parent = *it;
	it = listEntry_.erase(it);
	const int original = parent.lineStartOriginal_ + (lineAdd - parent.lineStart_);
	if (parent.lineStart_ < lineAdd) {
		Entry left = parent;
		left.lineEnd_ = lineAdd - 1;
		left.lineEndOriginal_ = original - 1;
		listEntry_.insert(it, std::move(left));
	}
	listEntry_.insert(it, std::move(added));
	if (lineAdd < parent.lineEnd_) {
		parent.lineStart_ = lineAdd + 1;
		parent.lineStartOriginal_ = original + 1;
		it = listEntry_.insert(it, std::move(parent));
	}
	for (; it != listEntry_.end(); ++it) {
		it->lineStart_ += lineCount - 1;
		it->lineEnd_ += lineCount - 1;
	}
}
ScriptFileLineMap::Entry ScriptFileLineMap::GetEntry(int line)
{
	Entry res = {};
	std::list<Entry>::iterator itrInsert;
	for(itrInsert = listEntry_.begin(); itrInsert!=listEntry_.end();itrInsert++)
	{
		res = *itrInsert;
		if(line >=res.lineStart_ && line <= res.lineEnd_)break;
	}
	return res;
}
std::wstring ScriptFileLineMap::GetPath(int line)
{
	Entry entry = GetEntry(line);
	return entry.path_;
}

/**********************************************************
//ScriptCommonDataManager
**********************************************************/
ScriptCommonDataManager::ScriptCommonDataManager()
{
	nameAreaDefailt_ = "";
	CreateArea("");
}
ScriptCommonDataManager::~ScriptCommonDataManager()
{
}
void ScriptCommonDataManager::Clear()
{
	mapData_.clear();
}
bool ScriptCommonDataManager::IsExists(std::string name)
{
	return mapData_.find(name) != mapData_.end();
}
void ScriptCommonDataManager::CreateArea(std::string name)
{
	if(IsExists(name))return;
	mapData_[name] = new ScriptCommonData();
}
void ScriptCommonDataManager::CopyArea(std::string nameDest, std::string nameSrc)
{
	gstd::ref_count_ptr<ScriptCommonData> dataSrc = mapData_[nameSrc];
	gstd::ref_count_ptr<ScriptCommonData> dataDest = new ScriptCommonData();
	dataDest->Copy(dataSrc);
	mapData_[nameDest] = dataDest;
}
gstd::ref_count_ptr<ScriptCommonData> ScriptCommonDataManager::GetData(const std::string& name)
{
	auto it = mapData_.find(name);
	if(it == mapData_.end())return NULL;
	return it->second;
}
void ScriptCommonDataManager::SetData(std::string name, gstd::ref_count_ptr<ScriptCommonData> commonData)
{
	mapData_[name] = commonData;
}
template<class T>
static std::vector<std::string> CommonDataKeys(const std::map<std::string, T>& entries)
{
	std::vector<std::string> keys;
	keys.reserve(entries.size());
	for(const auto& entry : entries)keys.push_back(entry.first);
	return keys;
}

std::vector<std::string> ScriptCommonDataManager::GetKeyList()
{
	return CommonDataKeys(mapData_);
}
/**********************************************************
//ScriptCommonData
**********************************************************/
ScriptCommonData::ScriptCommonData()
{
}
ScriptCommonData::~ScriptCommonData()
{
}
void ScriptCommonData::Clear()
{
	mapValue_.clear();
}
bool ScriptCommonData::IsExists(std::string name)
{
	return mapValue_.find(name) != mapValue_.end();
}
gstd::value ScriptCommonData::GetValue(const std::string& name, const gstd::value& fallback)
{
	auto it = mapValue_.find(name);
	if(it == mapValue_.end())return fallback;
	return it->second;
}
void ScriptCommonData::SetValue(std::string name, gstd::value v)
{
	mapValue_[name] = v;
}
void ScriptCommonData::DeleteValue(std::string name)
{
	mapValue_.erase(name);
}
void ScriptCommonData::Copy(gstd::ref_count_ptr<ScriptCommonData> dataSrc)
{
	mapValue_.clear();
	std::vector<std::string> listSrcKey = dataSrc->GetKeyList();
	for(int iKey = 0 ; iKey < listSrcKey.size() ; iKey++)
	{
		std::string key = listSrcKey[iKey];
		gstd::value vSrc = dataSrc->GetValue(key);
		gstd::value vDest = vSrc;
		vDest.unique();
		mapValue_[key] = vDest;
	}
}
std::vector<std::string> ScriptCommonData::GetKeyList()
{
	return CommonDataKeys(mapValue_);
}
void ScriptCommonData::ReadRecord(gstd::RecordBuffer& record)
{
	decltype(mapValue_) values;
	int budget = 1000000;
	std::vector<std::string> listKey = record.GetKeyList();
	for(int iKey = 0 ; iKey < listKey.size() ; iKey++)
	{
		std::string key = listKey[iKey];
		std::string keyValSize = key + "_size";
		if(record.GetEntryType(key) == RecordEntry::TYPE_INTEGER && key.size() >= 5 &&
			key.compare(key.size()-5, 5, "_size") == 0 && record.IsExists(key.substr(0,key.size()-5)))continue;
		if(record.GetEntryType(keyValSize) != RecordEntry::TYPE_INTEGER)throw wexception(L"Missing common data size");
		int valSize = record.GetRecordAsInteger(keyValSize);

		gstd::ByteBuffer buffer;
		if(valSize < 4 || valSize != record.GetEntrySize(key))throw wexception(L"Invalid common data size");
		buffer.SetSize(valSize);
		record.GetRecord(key, buffer.GetPointer(), valSize);
		gstd::value comVal = _ReadRecord(buffer, 0, budget);
		if(buffer.Remaining())throw wexception(L"Trailing common data");
		values[key] = comVal;
	}
	mapValue_.swap(values);
}
gstd::value ScriptCommonData::_ReadRecord(gstd::ByteBuffer &buffer, int depth, int& budget)
{
	if(depth > 64 || --budget < 0)throw wexception(L"Common data nesting or element limit");
	script_type_manager* scriptTypeManager = ScriptClientBase::GetDefaultScriptTypeManager();
	gstd::value res;
	int kind = buffer.ReadInteger();

	if(kind == type_data::tk_real)
	{
		long double data = buffer.ReadDouble();
		res = gstd::value(scriptTypeManager->get_real_type(), data);
	}
	else if(kind == type_data::tk_char)
	{
		wchar_t data;
		buffer.Read(&data, sizeof(wchar_t));
		res = gstd::value(scriptTypeManager->get_char_type(), data);
	}
	else if(kind == type_data::tk_boolean)
	{
		bool data = buffer.ReadBoolean();
		res = gstd::value(scriptTypeManager->get_boolean_type(), data);
	}
	else if(kind == type_data::tk_array)
	{
		int arrayLength = buffer.ReadInteger();
		if(arrayLength < 0 || arrayLength > buffer.Remaining()/5 || arrayLength > budget)
			throw wexception(L"Invalid array size");
		value v(scriptTypeManager->get_string_type(), std::wstring());
		for(int iArray = 0 ; iArray < arrayLength ; iArray++)
		{
			value arrayValue = _ReadRecord(buffer, depth + 1, budget);
			v.append(scriptTypeManager->get_array_type(arrayValue.get_type()),
				arrayValue);
		}
		res = v;
	}
	else throw wexception(L"Invalid common data type");
	return res;
}
void ScriptCommonData::WriteRecord(gstd::RecordBuffer& record)
{
	std::map<std::string, gstd::value>::iterator itrValue;
	for(itrValue = mapValue_.begin() ; itrValue != mapValue_.end() ; itrValue++)
	{
		std::string key = itrValue->first;
		gstd::value comVal = itrValue->second;

		gstd::ByteBuffer buffer;
		_WriteRecord(buffer, comVal);
		std::string keyValSize = key + "_size";
		int valSize = buffer.GetSize();
		record.SetRecordAsInteger(keyValSize, valSize);
		record.SetRecord(key, buffer.GetPointer(), valSize);
	}
}
void ScriptCommonData::_WriteRecord(gstd::ByteBuffer &buffer, gstd::value& comValue)
{
	type_data::type_kind kind = comValue.get_type()->get_kind();
	buffer.WriteInteger(kind);
	if(kind==type_data::tk_real)
	{
		buffer.WriteDouble(comValue.as_real());
	}
	else if(kind==type_data::tk_char)
	{
		wchar_t wch = comValue.as_char();
		buffer.Write(&wch, sizeof(wchar_t));
	}
	else if(kind==type_data::tk_boolean)
	{
		buffer.WriteBoolean(comValue.as_boolean());
	}
	else if(kind==type_data::tk_array)
	{
		int arrayLength = comValue.length_as_array();
		buffer.WriteInteger(arrayLength);

		for(int iArray = 0 ; iArray < arrayLength ; iArray++)
		{
			value& arrayValue = comValue.index_as_array(iArray);
			_WriteRecord(buffer, arrayValue);
		}
	}
}


/**********************************************************
//ScriptCommonDataPanel
**********************************************************/
ScriptCommonDataInfoPanel::ScriptCommonDataInfoPanel()
{
	timeLastUpdate_=0;
	timeUpdateInterval_ = 500;
	commonDataManager_ = new ScriptCommonDataManager();
}
bool ScriptCommonDataInfoPanel::_AddedLogger(HWND hTab)
{
	Create(hTab);

	gstd::WListView::Style styleListViewArea;
	styleListViewArea.SetStyle(WS_CHILD | WS_VISIBLE | 
		LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL| LVS_NOCOLUMNHEADER);
	styleListViewArea.SetStyleEx(WS_EX_CLIENTEDGE);
	styleListViewArea.SetListViewStyleEx(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	wndListViewArea_.Create(hWnd_, styleListViewArea);
	wndListViewArea_.AddColumn(256, 0, L"area");

	gstd::WListView::Style styleListViewValue;
	styleListViewValue.SetStyle(WS_CHILD | WS_VISIBLE | 
		LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL| LVS_NOSORTHEADER);
	styleListViewValue.SetStyleEx(WS_EX_CLIENTEDGE);
	styleListViewValue.SetListViewStyleEx(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	wndListViewValue_.Create(hWnd_, styleListViewValue);
	wndListViewValue_.AddColumn(96, COL_KEY, L"Key");
	wndListViewValue_.AddColumn(256, COL_VALUE, L"Value");

	wndSplitter_.Create(hWnd_, WSplitter::TYPE_HORIZONTAL);
	wndSplitter_.SetRatioY(0.25f);

	return true;
}
void ScriptCommonDataInfoPanel::LocateParts()
{
	int wx = GetClientX();
	int wy = GetClientY();
	int wWidth = GetClientWidth();
	int wHeight = GetClientHeight();

	int ySplitter = (int)((float)wHeight*wndSplitter_.GetRatioY());
	int heightSplitter = 6;

	wndSplitter_.SetBounds(wx, ySplitter, wWidth, heightSplitter);
	wndListViewArea_.SetBounds(wx, wy, wWidth, ySplitter);
	wndListViewValue_.SetBounds(wx, ySplitter+heightSplitter, wWidth, wHeight-ySplitter-heightSplitter);
}
void ScriptCommonDataInfoPanel::Update(gstd::ref_count_ptr<ScriptCommonDataManager> commonDataManager)
{
	if(!IsWindowVisible())return;
	{
		Lock lock(lock_);
		commonDataManager_->Clear();

		if(commonDataManager != NULL)
		{
			std::vector<std::string> listKey = commonDataManager->GetKeyList();
			for(int iKey = 0 ; iKey < listKey.size() ; iKey++)
			{
				std::string area = listKey[iKey];
				gstd::ref_count_ptr<ScriptCommonData> dataSrc = commonDataManager->GetData(area);
				gstd::ref_count_ptr<ScriptCommonData> dataDest = new ScriptCommonData();
				dataDest->Copy(dataSrc);
				commonDataManager_->SetData(area, dataDest);
			}
		}

		_UpdateAreaView();
		_UpdateValueView();
	}
}
void ScriptCommonDataInfoPanel::_UpdateListViewKey(WListView* listView, std::vector<std::string> listKey)
{
	std::set<std::string> listManageData;
	std::set<std::string> listAdd;

	int iKey = 0;
	for(iKey = 0 ; iKey < listKey.size() ; iKey++)
	{
		std::string area = listKey[iKey];
		listManageData.insert(area);
		listAdd.insert(area);
	}

	int countView = listView->GetRowCount();
	int iRow = 0;
	for(iRow = 0 ; iRow < countView ; iRow++)
	{
		std::wstring wArea = listView->GetText(iRow, COL_KEY);
		std::string area = StringUtility::ConvertWideToMulti(wArea);
		listAdd.erase(area);
	}

	//削除
	for(iRow=0; iRow<listView->GetRowCount();)
	{
		std::wstring wKey = listView->GetText(iRow, COL_KEY);
		std::string key = StringUtility::ConvertWideToMulti(wKey);
		if(listManageData.find(key) != listManageData.end())iRow++;
		else listView->DeleteRow(iRow);
	}

	//追加
	iRow = 0;
	countView = listView->GetRowCount();
	std::set<std::string>::iterator itr = listAdd.begin();
	for(; itr != listAdd.end() ;)
	{
		std::string str1 = *itr;
		for(;iRow < listView->GetRowCount() ; iRow++)
		{
			std::wstring wstr2 = listView->GetText(iRow, COL_KEY);
			std::string str2 = StringUtility::ConvertWideToMulti(wstr2);
			int index = strcmp(str1.c_str(), str2.c_str());
			if(index < 0)
			{
				std::wstring wstr1 = StringUtility::ConvertMultiToWide(str1);
				listView->SetText(iRow, COL_KEY, wstr1);
				break;
			}
		}
		if(iRow >= listView->GetRowCount())
			break;
		itr = listAdd.erase(itr);
	}

	itr = listAdd.begin();
	for(; itr != listAdd.end() ; itr++)
	{
		std::string str1 = *itr;
		std::wstring wstr1 = StringUtility::ConvertMultiToWide(str1);
		listView->SetText(listView->GetRowCount(), COL_KEY, wstr1);
	}
}
void ScriptCommonDataInfoPanel::_UpdateAreaView()
{
	std::vector<std::string> listKey = commonDataManager_->GetKeyList();
	_UpdateListViewKey(&wndListViewArea_, listKey);
}
void ScriptCommonDataInfoPanel::_UpdateValueView()
{
	int indexArea = wndListViewArea_.GetSelectedRow();
	if(indexArea < 0) 
	{
		if(wndListViewValue_.GetRowCount() > 0)
			wndListViewValue_.Clear();
		return;
	}

	std::wstring wArea = wndListViewArea_.GetText(indexArea, COL_AREA);
	std::string area = StringUtility::ConvertWideToMulti(wArea);
	gstd::ref_count_ptr<ScriptCommonData> commonData = commonDataManager_->GetData(area);
	std::vector<std::string> listKey = commonData->GetKeyList();
	_UpdateListViewKey(&wndListViewValue_, listKey);

	int countView = wndListViewValue_.GetRowCount();
	for(int iRow = 0 ; iRow < countView ; iRow++)
	{
		std::wstring wKey = wndListViewValue_.GetText(iRow, COL_KEY);
		std::string key = StringUtility::ConvertWideToMulti(wKey);
		gstd::value val = commonData->GetValue(key);
		wndListViewValue_.SetText(iRow, COL_VALUE, val.as_string());
	}
}

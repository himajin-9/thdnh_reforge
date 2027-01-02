#include "ScriptOperations.hpp"
#include "ScriptQualified.hpp"
#include "IntegerConversion.hpp"
#include "GstdUtility.hpp"
#include "ScriptVersion.hpp"
#include <algorithm>
#include <cwctype>
#include <cassert>
#include <cctype>
#include <clocale>
#include <cstdio>
#include <cstdlib>
#include <windows.h>

using namespace gstd;

/* parser_error */

class parser_error : public gstd::wexception
{
public:
	// A missing delimiter can leave the lookahead in another source file.
	const int line;
	parser_error(std::wstring const & message, int line = -1)
		: gstd::wexception(message), line(line) {}
};

/* lexical analyzer */

enum token_kind
{
	tk_end, tk_invalid, tk_scope, tk_word, tk_real, tk_char, tk_string, tk_open_par, tk_close_par, tk_open_bra, tk_close_bra, tk_open_cur,
	   tk_close_cur, tk_open_abs, tk_close_abs, tk_comma, tk_semicolon, tk_tilde, tk_assign, tk_plus, tk_minus, tk_inc, tk_dec,
	   tk_asterisk, tk_slash, tk_percent, tk_caret, tk_e, tk_g, tk_ge, tk_l, tk_le, tk_ne, tk_exclamation, tk_ampersand,
	   tk_and_then, tk_vertical, tk_or_else, tk_at, tk_add_assign, tk_subtract_assign, tk_multiply_assign, tk_divide_assign,
	   tk_remainder_assign, tk_power_assign, tk_range, tk_ALTERNATIVE, tk_ASCENT, tk_BREAK, tk_CASE, tk_CONTINUE, tk_DESCENT, tk_DO, tk_ELSE,
	   tk_FUNCTION, tk_IF, tk_IN, tk_LET, tk_LOCAL, tk_LOOP, tk_OTHERS, tk_REAL, tk_RETURN, tk_SUB, tk_TASK,
	   tk_TIMES, tk_WHILE, tk_YIELD, tk_CONST, tk_ENUM,
};

class scanner
{
	const unsigned syntaxFeatures;
	int encoding;
	char const * begin;
	char const * current;
	char const * endPoint;
	int cursorLine = 1; // May advance past the current token's starting line.

	inline wchar_t current_char();
	inline wchar_t index_from_current_char(int index);
	inline wchar_t next_char();
public:
	token_kind next;
	std::string word;
	bool asciiWord = true;
	long double real_value;
	wchar_t char_value;
	std::wstring string_value;
	int line;

	scanner(char const * source, char const * end, unsigned features)
		: syntaxFeatures(features), begin(source), current(source), line(1)
	{
		endPoint = end;
		encoding = Encoding::SHIFT_JIS;
		if(end - source >= 2 && Encoding::IsUtf16Le(source, 2))
		{
			encoding = Encoding::UTF16LE;

			int bomSize = Encoding::GetBomSize(source, 2);
			current += bomSize;
		}

		advance(true);
	}

	scanner(scanner const & source) :
		syntaxFeatures(source.syntaxFeatures), encoding(source.encoding),
		begin(source.begin), current(source.current), endPoint(source.endPoint), cursorLine(source.cursorLine),
		next(source.next),
		word(source.word), asciiWord(source.asciiWord),
		line(source.line)
	{
	}

	// For tk_word, current is just past the identifier. Delay the linear
	// scan for a scalar column until an error actually needs it.
	ScriptSite identifier() const {
		const int width = static_cast<int>(word.size());
		const int bytes = encoding == Encoding::UTF16LE ? 2 : 1;
		return {line, static_cast<int>(current - begin) - width * bytes, width};
	}

	void skip(bool lineStart);
	void advance(bool first = false);

void AddLog(wchar_t* data);
};

wchar_t scanner::current_char()
{
	if(endPoint - current < (encoding == Encoding::UTF16LE ? 2 : 1))return 0;
	wchar_t res = L'\0';
	if(encoding == Encoding::UTF16LE)
	{
		res = (wchar_t&)current[0];
	}
	else
	{
		res = * current;
	}
	return res;
}
wchar_t scanner::index_from_current_char(int index)
{
	wchar_t res = L'\0';
	if(encoding == Encoding::UTF16LE)
	{
		const char* pos = current + index * 2;
		if(pos >= endPoint)return L'\0';
		res = (wchar_t&)current[index * 2];
	}
	else
	{
		const char* pos = current + index;
		if(pos >= endPoint)return L'\0';
		res = current[index];
	}

	return res;
}
wchar_t scanner::next_char()
{
	const wchar_t previous = current_char();
	if(encoding == Encoding::UTF16LE)
	{
		current += 2;
	}
	else
	{
		++current;
	}

	const wchar_t res = current_char();
	// Count physical breaks in every token, including escaped characters,
	// without changing the units passed to the literal decoder.
	if(previous == L'\n' || (previous == L'\r' && res != L'\n')) ++cursorLine;
	return res;
}

void scanner::skip(bool lineStart)
{
	//空白を飛ばす
	wchar_t ch1 = current_char();
	wchar_t ch2 = index_from_current_char(1);
	while(ch1 == '\r' || ch1 == '\n' || ch1 == L'\t' || ch1 == L' '
	   || ch1 == L'#' || (ch1 == L'/' && (ch2 == L'/' || ch2 == L'*')))
	   {
		   if(ch1 == L'\r' || ch1 == L'\n') lineStart = true;
		   //コメントを飛ばす
		   if(ch1 == L'#' ||
			   (ch1 == L'/' && (ch2 == L'/' || ch2 == L'*')))
		   {
			   // Preserve the legacy whole-line skip for all other # headers.
			   const size_t header = ch1 == L'#' && lineStart
				   ? ScriptVersion::Reader::MultilineHeaderLength(current, endPoint - current, encoding == Encoding::UTF16LE)
				   : 0;
			   if(header)
			   {
				   current += header;
				   ch1 = current_char();
			   }
			   else if(ch1 == L'#' || ch2 == L'/')
			   {
				   do
				   {
					   ch1 = next_char();
				   }
				   while(ch1 && ch1 != L'\r' && ch1 != L'\n');
			   }
			   else
			   {
				   next_char();
				   ch1 = next_char();
				   ch2 = index_from_current_char(1);
				   while(ch1 != L'*' || ch2 != L'/')
				   {
					   if(!ch1)
					   {
						   line = cursorLine;
						   throw parser_error(L"Unterminated comment");
					   }
					   if(ch1 == L'\r' || ch1 == L'\n') lineStart = true;
					   ch1 = next_char();
					   ch2 = index_from_current_char(1);
				   }
				   ch1 = next_char();
				   ch1 = next_char();
			   }
		   }
		   else
			   ch1 = next_char();
		   ch2 = index_from_current_char(1);
	}
}

void scanner::AddLog(wchar_t* data)
{
	{
		wchar_t* pStart = (wchar_t*)current;
		wchar_t* pEnd = (wchar_t*)(current + (std::min<ptrdiff_t>)(16, endPoint - current));
		std::wstring wstr = std::wstring(pStart, pEnd);
		//Logger::WriteTop(StringUtility::Format(L"%s current=%d, endPoint=%d, val=%d, ch=%s", data, pStart, endPoint, (wchar_t)*current, wstr.c_str()));
	}
}

void scanner::advance(bool first)
{
	skip(first);
	line = cursorLine;

	wchar_t ch = current_char();
	if(ch == L'\0' || current >= endPoint)
	{
		next = tk_end;
		return;
	}

	switch(ch)
	{
		case L'[':
			next = tk_open_bra;
			ch = next_char();
			break;
		case L']':
			next = tk_close_bra;
			ch = next_char();
			break;
		case L'(':
			next = tk_open_par;
			ch = next_char();
			if(ch == L'|')
			{
				next = tk_open_abs;
				ch = next_char();
			}
			break;
		case L')':
			next = tk_close_par;
			ch = next_char();
			break;
		case L'{':
			next = tk_open_cur;
			ch = next_char();
			break;
		case L'}':
			next = tk_close_cur;
			ch = next_char();
			break;
		case L'@':
			next = tk_at;
			ch = next_char();
			break;
		case L',':
			next = tk_comma;
			ch = next_char();
			break;
		case L':':
			next = tk_invalid;
			if(next_char() == L':')
			{
				next = tk_scope;
				next_char();
			}
			break;
		case L';':
			next = tk_semicolon;
			ch = next_char();
			break;
		case L'~':
			next = tk_tilde;
			ch = next_char();
			break;
		case L'*':
			next = tk_asterisk;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_multiply_assign;
				ch = next_char();
			}
			break;
		case L'/':
			next = tk_slash;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_divide_assign;
				ch = next_char();
			}
			break;
		case L'%':
			next = tk_percent;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_remainder_assign;
				ch = next_char();
			}
			break;
		case L'^':
			next = tk_caret;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_power_assign;
				ch = next_char();
			}
			break;
		case L'=':
			next = tk_assign;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_e;
				ch = next_char();
			}
			break;
		case L'>':
			next = tk_g;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_ge;
				ch = next_char();
			}
			break;
		case L'<':
			next = tk_l;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_le;
				ch = next_char();
			}
			break;
		case L'!':
			next = tk_exclamation;
			ch = next_char();
			if(ch == L'=')
			{
				next = tk_ne;
				ch = next_char();
			}
			break;
		case L'+':
			next = tk_plus;
			ch = next_char();
			if(ch == L'+')
			{
				next = tk_inc;
				ch = next_char();
			}
			else if(ch == L'=')
			{
				next = tk_add_assign;
				ch = next_char();
			}
			break;
		case L'-':
			next = tk_minus;
			ch = next_char();
			if(ch == L'-')
			{
				next = tk_dec;
				ch = next_char();
			}
			else if(ch == L'=')
			{
				next = tk_subtract_assign;
				ch = next_char();
			}
			break;
		case L'&':
			next = tk_ampersand;
			ch = next_char();
			if(ch == L'&')
			{
				next = tk_and_then;
				ch = next_char();
			}
			break;
		case L'|':
			next = tk_vertical;
			ch = next_char();
			if(ch == L'|')
			{
				next = tk_or_else;
				ch = next_char();
			}
			else if(ch == L')')
			{
				next = tk_close_abs;
				ch = next_char();
			}
			break;
		case L'.':
			ch = next_char();
			if(ch == L'.')
			{
				next = tk_range;
				ch = next_char();
			}
			else
			{
				std::wstring error;
				error += L"It's script does not allow to alone period\r\n";
				error += L"(単独のピリオドはこのスクリプトでは使いません)";
				throw parser_error(error);
			}
			break;

		case L'\'':
		case L'\"':
			{
				wchar_t q = current_char();
				next = (q == L'\"') ? tk_string : tk_char;
				std::wstring wide;
				std::string narrow;
				for(;;)
				{
					const int width = encoding == Encoding::UTF16LE ? 2 : 1;
					if(endPoint - current < 2 * width)
						throw parser_error(L"Unterminated string literal");
					ch = next_char();
					if(ch == q)break;
					if(ch == L'\\')
					{
						if(endPoint - current < 2 * width)
							throw parser_error(L"Unterminated string literal");
						ch = next_char();
					}
					if(ch == 0)throw parser_error(L"Unterminated string literal");
					if(encoding == Encoding::UTF16LE)
						wide += ch;
					else
					{
						narrow += *current;
						if(IsDBCSLeadByteEx(Encoding::CP_SHIFT_JIS, (BYTE)ch))
						{
							if(endPoint - current < 2 || !next_char())
								throw parser_error(L"Truncated Shift-JIS character");
							narrow += *current;
						}
					}
				}
				next_char();
				string_value = encoding == Encoding::UTF16LE ? wide : to_wide(narrow);

				if(q == L'\'')
				{
					if(string_value.size() == 1)
						char_value = string_value[0];
					else
						throw parser_error(L"文字型の値の長さは1だけです");
				}
			}
			break;
		case L'\\':
			{
				ch = next_char();
				next = tk_char;
				wchar_t c = ch;
				ch = next_char();
				switch(c)
				{
					case L'0':
						char_value = L'\0';
						break;
					case L'n':
						char_value = L'\n';
						break;
					case L'r':
						char_value = L'\r';
						break;
					case L't':
						char_value = L'\t';
						break;
					case L'x':
						char_value = 0;
						while(std::isxdigit(ch))
						{
							char_value = char_value * 16 + (ch >= L'a') ? ch - L'a' + 10 : (ch >= L'A') ?
							   ch - L'A' + 10 : ch - L'0';
							ch = next_char();
						}
						break;
					default:
						{
							std::wstring error;
							error += L"There is a strange character.\r\n";
							error += L"特殊文字が変です(「\"...\"」を忘れていませんか)";
							throw parser_error(error);
						}
				}
			}
			break;
		default:
			if(std::iswdigit(ch))
			{
				next = tk_real;
				real_value = 0.0;
				do
				{
					real_value = real_value * 10. + (ch - L'0');
					ch = next_char();
				}
				while(std::iswdigit(ch));

				wchar_t ch2 = index_from_current_char(1);
				if(ch == L'.' && std::iswdigit(ch2))
				{
					ch = next_char();
					long double d = 1;
					while(std::iswdigit(ch))
					{
						d = d / 10;
						real_value = real_value + d * (ch - L'0');
						ch = next_char();
					}
				}
			}
			else if(std::iswalpha(ch) || ch == L'_')
			{
				next = tk_word;
				asciiWord = true;
				if(encoding == Encoding::UTF16LE)
				{
					word = "";
					do
					{
						// Do not let narrowing a wide letter forge an ASCII alias.
						if(ch > 127) asciiWord = false;
						word += (char)ch;
						ch = next_char();
					}
					while(std::iswalpha(ch) || ch == '_' || std::iswdigit(ch));
				}
				else
				{
					char* pStart = (char*)current;
					char* pEnd = pStart;
					do
					{
						ch = next_char();
						pEnd = (char*)current;
					}
					while(std::iswalpha(ch) || ch == '_' || std::iswdigit(ch));
					word = std::string(pStart, pEnd);
				}

				if(word == "alternative")
					next = tk_ALTERNATIVE;
				else if(word == "ascent")
					next = tk_ASCENT;
				else if(word == "break")
					next = tk_BREAK;
				else if(word == "case")
					next = tk_CASE;
				else if((syntaxFeatures & CompileProfile::Constants) && asciiWord && word == "const")
					next = tk_CONST;
				else if((syntaxFeatures & CompileProfile::Constants) && asciiWord && word == "enum")
					next = tk_ENUM;
				else if((syntaxFeatures & CompileProfile::Continue) && asciiWord && word == "continue")
					next = tk_CONTINUE;
				else if(word == "descent")
					next = tk_DESCENT;
				else if((syntaxFeatures & CompileProfile::DoWhile) && asciiWord && word == "do")
					next = tk_DO;
				else if(word == "else")
					next = tk_ELSE;
				else if(word == "function")
					next = tk_FUNCTION;
				else if(word == "if")
					next = tk_IF;
				else if(word == "in")
					next = tk_IN;
				else if(word == "let" || word == "var")
					next = tk_LET;
				else if(word == "local")
					next = tk_LOCAL;
				else if(word == "loop")
					next = tk_LOOP;
				else if(word == "others")
					next = tk_OTHERS;
				else if(word == "real")
					next = tk_REAL;
				else if(word == "return")
					next = tk_RETURN;
				else if(word == "sub")
					next = tk_SUB;
				else if(word == "task")
					next = tk_TASK;
				else if(word == "times")
					next = tk_TIMES;
				else if(word == "while")
					next = tk_WHILE;
				else if(word == "yield")
					next = tk_YIELD;
			}
			else
			{
				next = tk_invalid;
			}
	}

}

/* parser */

class gstd::parser
{
public:
	struct symbol
	{
		int level = 0;
		script_engine::block * sub = nullptr;
		int variable = -1;
		BuiltinTable table = BuiltinTable::Other;
		value constant;
		bool is_constant() const { return !sub && variable < 0; }
	};

	struct scope : public std::map < std::string, symbol >
	{
		script_engine::block_kind kind;

		scope(script_engine::block_kind the_kind) : kind(the_kind)
		{
		}
	};

	std::vector < scope > frame;
	scanner * lex;
	script_engine * engine;
	bool error;
	std::wstring error_message;
	int error_line;
	std::map < std::string, script_engine::block * > events;

	parser(script_engine * e, scanner * s, int funcc, function const * funcv);

	virtual ~parser()
	{
	}

	int parse_parentheses(script_engine::block * block, int requiredBy = -1);
	void parse_clause(script_engine::block * block);
	void parse_prefix(script_engine::block * block);
	void parse_suffix(script_engine::block * block);
	void parse_product(script_engine::block * block);
	void parse_sum(script_engine::block * block);
	void parse_comparison(script_engine::block * block);
	void parse_logic(script_engine::block * block);
	void parse_expression(script_engine::block * block);
	int parse_arguments(script_engine::block * block);
	bool parse_statements(script_engine::block * block);
	void parse_inline_block(script_engine::block * block, script_engine::block_kind kind);
	void parse_block(script_engine::block * block, std::vector < std::string > const * args, bool adding_result);
private:
	// Use the ordinary expression grammar, redirecting literals and operators
	// to this stack only while reading a declaration. Never emit initializer code.
	struct initializer
	{
		std::vector<value> operands;
		bool skipped = false;
	};
	initializer* folding = nullptr;
	void parse_constants(script_engine::block* block);
	void write_scalar(script_engine::block* block, int line, const value& v);
	// A qualified-only registration must never participate in lexical lookup.
	std::map<std::string, std::map<std::string, symbol>> qualifiedFunctions;
	struct reference {
		symbol* target;
		std::string qualifiedName;
		ScriptSite site;
	};
	void remember(script_engine::block* block, const ScriptSite& site) {
		if(engine->diagnostics_) engine->diagnostics_->sites[block].emplace(block->codes.length, site);
	}
	void register_function(function const & func, BuiltinTable table);
	reference read_reference(bool statement);
	void emit_call(script_engine::block* block, const reference& ref, script_engine::command_kind command);
	[[noreturn]] void name_error(ScriptSite site, const std::string& name, const std::wstring& reason);
	symbol * search(std::string const & name);
	symbol * search_result();
	void scan_current_scope(int level, std::vector < std::string > const * args, bool adding_result);
	void write_operation(script_engine::block * block, char const * name, int clauses, int operationLine);

	typedef script_engine::code code;
};

parser::parser(script_engine * e, scanner * s, int funcc, function const * funcv) : engine(e), lex(s), frame(), error(false), error_line(-1)
{
	frame.push_back(scope(script_engine::bk_normal));

	for(size_t i = 0; i < script_detail::operationCount; ++i)
		register_function(script_detail::operations[i], BuiltinTable::Operations);

	for(int i = 0; i < funcc; ++i)
		register_function(funcv[i], e->GetCompileProfile().TableAt(i));

	try
	{
		scan_current_scope(0, NULL, false);
		parse_statements(engine->main_block);
		if(lex->next != tk_end)
		{
			std::wstring error;
			error += L"Unable to be interpreted (Don't forget \";\"s).\r\n";
			error += L"(解釈できないものがあります(「;」を忘れていませんか))";
			throw parser_error(error);
		}
	}
	catch(parser_error & e)
	{
		error = true;
		error_message = e.what();
		error_line = e.line > 0 ? e.line : lex->line;
	}
}

static bool qualified_table(BuiltinTable table)
{
	return table == BuiltinTable::QualifiedClient || table == BuiltinTable::QualifiedStage ||
		table == BuiltinTable::QualifiedDx || table == BuiltinTable::QualifiedControl ||
		table == BuiltinTable::QualifiedAttack || table == BuiltinTable::QualifiedAttackConstant ||
		table == BuiltinTable::QualifiedTask;
}

void parser::register_function(function const & func, BuiltinTable table)
{
	const bool qualified = qualified_table(table);
	if(qualified && engine->GetCompileProfile().lookup != CompileProfile::Lookup::BuiltinNamespaces) return;
	symbol s;
	s.table = table;
	s.level = 0;
	s.sub = engine->new_block(0, script_engine::bk_function);
	s.sub->arguments = func.arguments;
	s.sub->name = func.name;
	s.sub->func = func.func;
	s.variable = -1;
	if(qualified)
	{
		const auto& full = s.sub->name;
		const auto split = full.find("::");
		assert(split != std::string::npos);
		qualifiedFunctions[full.substr(0, split)][full.substr(split + 2)] = s;
	}
	else frame[0] [func.name] = s;
}

parser::symbol * parser::search(std::string const & name)
{
	for(size_t i = frame.size(); i > 0;)
	{
		--i;
		if(frame[i].find(name) != frame[i].end())
			return & (frame[i] [name]);
	}
	return NULL;
}

void parser::name_error(ScriptSite site, const std::string& name, const std::wstring& reason)
{
	// The lexer may already be in the caller after the end of an include.
	if(engine->diagnostics_ && !engine->diagnostics_->compile.code) {
		engine->diagnostics_->compile.code = "name.qualified";
		engine->diagnostics_->compile.site = site;
	}
	lex->line = site.line;
	throw parser_error(StringUtility::ConvertMultiToWide(name) + L" " + reason);
}

parser::reference parser::read_reference(bool statement)
{
	const auto site = lex->identifier();
	const std::string name = lex->word;
	const bool ascii = lex->asciiWord;
	lex->advance();
	if(lex->next != tk_scope)
	{
		auto* s = search(name);
		if(!s)
		{
			if(engine->diagnostics_) {
				engine->diagnostics_->compile.code = "name.undefined";
				engine->diagnostics_->compile.site = site;
			}
			lex->line = site.line;
			const auto identifier = StringUtility::ConvertMultiToWide(name);
			throw parser_error(identifier + L" is not defined.\r\n(" + identifier + L"は未定義の識別子です)");
		}
		return {s, {}, site};
	}

	lex->advance();
	if(lex->next != tk_word)
		name_error(site, name + "::", L"expected a built-in member name.");

	const std::string full = name + "::" + lex->word;
	if(engine->GetCompileProfile().lookup != CompileProfile::Lookup::BuiltinNamespaces)
		name_error(site, full, L"requires #ScriptVersion[4].");

	// Only the native entry from the designated registration table is visible.
	// Neither half of a qualified name participates in lexical scope lookup.
	const auto space = qualifiedFunctions.find(name);
	symbol* direct = nullptr;
	bool known = ascii && space != qualifiedFunctions.end();
	if(known && lex->asciiWord)
	{
		auto member = space->second.find(lex->word);
		if(member != space->second.end()) direct = &member->second;
	}
	const script_detail::BuiltinAlias* match = nullptr;
	for(const auto& alias : script_detail::aliases)
	{
		if(!ascii || name != alias.space) continue;
		known = true;
		if(lex->asciiWord && lex->word == alias.member)
		{
			match = &alias;
			break;
		}
	}
	lex->advance();
	if(lex->next == tk_scope)
		name_error(site, full, L"expected exactly two identifiers.");
	if(!direct && script_detail::is_qualified_api(full))
		name_error(site, full, L"unavailable in this script context.");
	if(!known) name_error(site, full, L"unknown built-in namespace.");
	if(direct)
	{
		const bool constant = direct->table == BuiltinTable::QualifiedAttackConstant;
		if(constant || direct->table == BuiltinTable::QualifiedAttack)engine->usesAttack_ = true;
		if(direct->table == BuiltinTable::QualifiedTask)engine->usesTaskGroups_ = true;
		if(constant && (statement || lex->next == tk_open_par))
			name_error(site, full, L"is a constant. Use it as a value.");
		if(!constant && lex->next != tk_open_par)
			name_error(site, full, L"is a function. Parentheses are required.");
		return {direct, full, site};
	}
	if(!match) name_error(site, full, L"unknown built-in member.");
	auto entry = frame.front().find(match->original);
	if(entry == frame.front().end() || entry->second.table != match->table)
		name_error(site, full, L"unavailable in this script context.");

	if(match->kind == script_detail::AliasKind::Constant)
	{
		if(statement || lex->next == tk_open_par)
			name_error(site, full, L"is a constant. Use it as a value.");
	}
	else if(lex->next != tk_open_par)
		name_error(site, full, L"is a function. Parentheses are required.");
	return {&entry->second, full, site};
}

// Public callable operations in the generation dictionary. Never export
// internal operation names or host callbacks from an unidentified table.
static bool diagnostic_api(BuiltinTable table, const std::string& name)
{
	if(table == BuiltinTable::Operations) {
		for(const char* op : {"absolute", "append", "assert", "ceil", "erase", "floor", "length",
			"modc", "round", "slice", "trunc", "truncate"})
			if(name == op) return true;
		return false;
	}
	return qualified_table(table) || table == BuiltinTable::Client ||
		table == BuiltinTable::Stage || table == BuiltinTable::Player;
}

void parser::emit_call(script_engine::block* block, const reference& ref, script_engine::command_kind command)
{
	auto* sub = ref.target->sub;
	int argc = parse_arguments(block);
	auto site = ref.site;
	site.native = engine->diagnostics_ && sub->func && diagnostic_api(ref.target->table, sub->name);
	if(argc != sub->arguments)
	{
		if(engine->diagnostics_) {
			auto& failure = engine->diagnostics_->compile;
			failure.code = "call.arity";
			failure.site = site;
			if(site.native) failure.api = sub->name;
			failure.expectedCount = sub->arguments;
			failure.actualCount = argc;
		}
		if(!ref.qualifiedName.empty())
			name_error(site, ref.qualifiedName,
				L"expected " + std::to_wstring(sub->arguments) +
				(sub->arguments == 1 ? L" argument, got " : L" arguments, got ") + std::to_wstring(argc) + L".");
		std::wstring error;
		error += StringUtility::FormatToWide(
			"%s incorrect number of parameters. Check to make sure you have the correct number of parameters.\r\n",
			sub->name.c_str());
		error += StringUtility::FormatToWide("(%sの引数の数が違います)", sub->name.c_str());
		throw parser_error(error);
	}
	remember(block, site);
	block->codes.push_back(code(ref.qualifiedName.empty() ? lex->line : site.line, command, sub, argc));
}

parser::symbol * parser::search_result()
{
	for(size_t i = frame.size(); i > 0;)
	{
		--i;
		auto result = frame[i].find("result");
		if(result != frame[i].end() && !result->second.is_constant())
			return &result->second;
		if(frame[i].kind == script_engine::bk_sub || frame[i].kind == script_engine::bk_microthread)
			return NULL;
	}
	return NULL;
}

void parser::scan_current_scope(int level, std::vector < std::string > const * args, bool adding_result)
{
	//先読みして識別子を登録する
	scanner lex2(* lex);
	try
	{
		scope * current_frame = & frame[frame.size() - 1];
		int cur = 0;
		int var = 0;

		if(adding_result)
		{
			symbol s;
			s.level = level;
			s.sub = NULL;
			s.variable = var;
			++var;
			(* current_frame) ["result"] = s;
		}

		if(args != NULL)
		{
			for(unsigned i = 0; i < args->size(); ++i)
			{
				symbol s;
				s.level = level;
				s.sub = NULL;
				s.variable = var;
				++var;
				(* current_frame) [(* args) [i]] = s;
			}
		}

		while(cur >= 0 && lex2.next != tk_end && lex2.next != tk_invalid)
		{
			switch(lex2.next)
			{
				case tk_open_cur:
					++cur;
					lex2.advance();
					break;
				case tk_close_cur:
					--cur;
					lex2.advance();
					break;
				case tk_at:
				case tk_SUB:
				case tk_FUNCTION:
				case tk_TASK:
					{
						token_kind type = lex2.next;
						lex2.advance();
						if(cur == 0)
						{
							if((* current_frame).find(lex2.word) != (* current_frame).end())
							{
								std::wstring error;
								error += L"Functions and variables of the same name are declared in the same scope.\r\n";
								error += L"(同じスコープで同名のルーチンが複数宣言されています)";
								throw parser_error(error);
							}
							script_engine::block_kind kind = (type == tk_SUB || type == tk_at) ? script_engine::bk_sub :
							   (type == tk_FUNCTION) ? script_engine::bk_function : script_engine::bk_microthread;

							symbol s;
							s.level = level;
							s.sub = engine->new_block(level + 1, kind);
							s.sub->name = lex2.word;
							s.sub->func = NULL;
							s.variable = -1;
							(* current_frame) [lex2.word] = s;
							lex2.advance();
							if(kind != script_engine::bk_sub && lex2.next == tk_open_par)
							{
								lex2.advance();
								while(lex2.next == tk_word || lex2.next == tk_LET || lex2.next == tk_REAL)
								{
									++(s.sub->arguments);
									if(lex2.next == tk_LET || lex2.next == tk_REAL) lex2.advance();
									if(lex2.next == tk_word) lex2.advance();
									if(lex2.next != tk_comma)
										break;
									lex2.advance();
								}
							}
						}
					}
					break;
				case tk_REAL:
				case tk_LET:
					lex2.advance();
					if(cur == 0)
					{
#ifdef __SCRIPT_H__NO_CHECK_DUPLICATED
            if(lex2.word == "result"){
#endif
						if((* current_frame).find(lex2.word) != (* current_frame).end())
						{
							std::wstring error;
							error += L"Variables of the same name are declared in the same scope.\r\n";
							error += L"(同じスコープで同名の変数が複数宣言されています)";
							throw parser_error(error);
						}
#ifdef __SCRIPT_H__NO_CHECK_DUPLICATED
            }
#endif
						symbol s;
						s.level = level;
						s.sub = NULL;
						s.variable = var;
						++var;
						(* current_frame) [lex2.word] = s;

						lex2.advance();
					}
					break;
				default:
					lex2.advance();
					break;
			}
		}
	}
	catch(...)
	{
		lex->line = lex2.line;
		throw;
	}
}

void parser::parse_constants(script_engine::block* block)
{
	const bool enumeration = lex->next == tk_ENUM;
	const int declarationLine = lex->line;
	lex->advance();
	if(enumeration)
	{
		if(lex->next != tk_open_cur)
			throw parser_error(L"Expected '{' after enum.\r\n(enum の後に { が必要です)", declarationLine);
		lex->advance();
	}

	long double next = 0;
	for(;;)
	{
		if(lex->next != tk_word)
			throw parser_error(L"Expected a constant name.\r\n(定数名が必要です)", declarationLine);
		const int line = lex->line;
		// Variables and routines have already been reserved by scan_current_scope.
		// Reserve the name before reading its value so it cannot refer to itself.
		auto entry = frame.back().emplace(lex->word, symbol{});
		if(!entry.second)
			throw parser_error(L"Duplicate constant name in this scope.\r\n(同じスコープで定数名が重複しています)", line);
		value& result = entry.first->second.constant;
		lex->advance();
		if(lex->next == tk_assign)
		{
			lex->advance();
			initializer expression;
			folding = &expression;
			parse_expression(block);
			folding = nullptr;
			assert(expression.operands.size() == 1);
			result = expression.operands.back();
		}
		else if(enumeration)
			result = value(engine->get_real_type(), next);
		else
			throw parser_error(L"Expected a constant initializer.\r\n(定数の初期値が必要です)", line);

		if(!enumeration) return;
		int number;
		if(result.get_type() != engine->get_real_type() || !TryInt32(result.as_real(), number) || result.as_real() != number)
			throw parser_error(L"Expected a signed 32-bit integer.\r\n(列挙子には符号付き32ビット整数が必要です)", line);
		// Check the successor only if it is actually used. INT_MAX may be
		// followed by an explicit restart or the end of the list.
		next = static_cast<long double>(number) + 1;
		if(lex->next == tk_close_cur)
		{
			lex->advance();
			return;
		}
		if(lex->next != tk_comma)
			throw parser_error(L"Expected ',' or '}' in enum.\r\n(列挙子の後に , または } が必要です)", line);
		lex->advance();
	}
}

void parser::write_scalar(script_engine::block* block, int line, const value& v)
{
	if(folding) folding->operands.push_back(v);
	else block->codes.push_back(engine->push_literal(line, v));
}

void parser::write_operation(script_engine::block * block, char const * name, int clauses, int operationLine)
{
	symbol * s = search(name);
	// Keep the nearest binding. A shadowing variable has no block, and
	// sub/task blocks cannot supply the result required by an operator.
	if(!s || !s->sub || s->sub->kind != script_engine::bk_function)
	{
		// Parsing the operands may have advanced into the including file.
		lex->line = operationLine;
		throw parser_error(L"Operator requires a function. Check for a conflicting variable, sub or task.\r\n"
			L"(演算子に対応する関数が見つかりません。変数、sub、task との名前の重複を確認してください)");
	}
	if(s->sub->arguments != clauses)
	{
		std::wstring error;
		error += L"Overwriting function does not allow to different argument count.\r\n";
		error += L"(演算子に対応する関数が上書き定義されましたが引数の数が違います)";
		throw parser_error(error);
	}

	if(folding)
	{
		if(s->table != BuiltinTable::Operations)
			throw parser_error(L"Constant expressions require built-in operators.\r\n"
				L"(定数式に上書きされた演算子は使えません)", operationLine);
		auto& stack = folding->operands;
		assert(stack.size() >= static_cast<size_t>(clauses));
		const size_t first = stack.size() - clauses;
		if(!folding->skipped)
		{
			auto result = script_detail::fold_scalar(*engine, s->sub->func, stack.data() + first, clauses);
			if(!result.has_data())
				throw parser_error(L"Invalid operation in constant expression.\r\n(定数式の演算が不正です)", operationLine);
			stack[first] = result;
		}
		stack.resize(first + 1);
		return;
	}

	block->codes.push_back(script_engine::code(lex->line, script_engine::pc_call_and_push_result, s->sub, clauses));
}

int parser::parse_parentheses(script_engine::block * block, int requiredBy)
{
	if(lex->next != tk_open_par)
	{
		std::wstring error;
		error += L"\"(\" is nessasary.\r\n";
		error += L"(\"(\"が必要です)";
		throw parser_error(error, requiredBy);
	}
	lex->advance();

	parse_expression(block);

	if(lex->next != tk_close_par)
	{
		std::wstring error;
		error += L"\")\" is nessasary.\r\n";
		error += L"(\")\"が必要です)";
		throw parser_error(error, requiredBy);
	}
	const int closeLine = lex->line;
	lex->advance();
	return closeLine;
}

void parser::parse_clause(script_engine::block * block)
{
	if(folding && (lex->next == tk_string || lex->next == tk_open_bra))
		throw parser_error(L"Expected a scalar constant.\r\n(定数式に配列や文字列は使えません)");
	if(lex->next == tk_real)
	{
		write_scalar(block, lex->line, value(engine->get_real_type(), lex->real_value));
		lex->advance();
	}
	else if(lex->next == tk_char)
	{
		write_scalar(block, lex->line, value(engine->get_char_type(), lex->char_value));
		lex->advance();
	}
	else if(lex->next == tk_string)
	{
		std::wstring str = lex->string_value;
		lex->advance();
		while(lex->next == tk_string || lex->next == tk_char)
		{
			str += (lex->next == tk_string) ? lex->string_value : (std::wstring() + lex->char_value);
			lex->advance();
		}

		block->codes.push_back(engine->push_literal(lex->line, value(engine->get_string_type(), str)));
	}
	else if(lex->next == tk_word)
	{
		const auto ref = read_reference(false);
		symbol* s = ref.target;
		if(s->is_constant())
		{
			if(!s->constant.has_data() || lex->next == tk_open_par)
				throw parser_error(L"Expected a previously defined constant value.\r\n"
					L"(定義済みの定数を値として使用してください)", ref.site.line);
			write_scalar(block, ref.site.line, s->constant);
		}
		else if(folding)
		{
			value literal;
			if(s->table == BuiltinTable::Operations && s->sub && lex->next != tk_open_par)
				literal = script_detail::fold_scalar(*engine, s->sub->func, nullptr, 0);
			if(!literal.has_data())
				throw parser_error(L"Expected a scalar literal or earlier constant.\r\n"
					L"(定数式に実行時の値や関数呼び出しは使えません)", ref.site.line);
			write_scalar(block, ref.site.line, literal);
		}
		else if(s->sub != NULL)
		{
			if(s->sub->kind != script_engine::bk_function)
			{
				std::wstring error;
				error += L"sub and task cannot call in the statement.\r\n";
				error += L"(subやtaskは式中で呼べません)";
				throw parser_error(error);
			}

			emit_call(block, ref, script_engine::pc_call_and_push_result);
		}
		else
		{
			//変数
			block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));
		}
	}
	else if(lex->next == tk_open_bra)
	{
		const int operationLine = lex->line;
		lex->advance();
		block->codes.push_back(engine->push_literal(lex->line, value(engine->get_string_type(), std::wstring())));
		while(lex->next != tk_close_bra)
		{
			parse_expression(block);
			write_operation(block, "append", 2, operationLine);
			if(lex->next != tk_comma) break;
			lex->advance();
		}
		if(lex->next != tk_close_bra)
		{
			std::wstring error;
			error += L"\"]\" is nessasary.\r\n";
			error += L"(\"]\"が必要です)";
			throw parser_error(error);
		}
		lex->advance();
	}
	else if(lex->next == tk_open_abs)
	{
		const int operationLine = lex->line;
		lex->advance();
		parse_expression(block);
		write_operation(block, "absolute", 1, operationLine);
		if(lex->next != tk_close_abs)
		{
			std::wstring error;
			error += L"\"|\" is nessasary.\r\n";
			error += L"(\"|)\"が必要です)";
			throw parser_error(error);
		}
		lex->advance();
	}
	else if(lex->next == tk_open_par)
	{
		parse_parentheses(block);
	}
	else
	{
		std::wstring error;
		error += L"Invalid expression.\r\n";
		error += L"(項として無効な式があります)";
		throw parser_error(error);
	}
}

void parser::parse_suffix(script_engine::block * block)
{
	parse_clause(block);
	if(lex->next == tk_caret)
	{
		const int operationLine = lex->line;
		lex->advance();
		parse_suffix(block); //再帰
		write_operation(block, "power", 2, operationLine);
	}
	else
	{
		while(lex->next == tk_open_bra)
		{
			if(folding) throw parser_error(L"Indexing is not constant.\r\n(定数式に添字は使えません)");
			const int indexLine = lex->line;
			lex->advance();
			parse_expression(block);

			if(lex->next == tk_range)
			{
				lex->advance();
				parse_expression(block);
				write_operation(block, "slice", 3, indexLine);
			}
			else
			{
				remember(block, ScriptSite{indexLine});
				write_operation(block, "index_", 2, indexLine);
			}

			if(lex->next != tk_close_bra)
			{
				std::wstring error;
				error += L"\"]\" is nessasary.\r\n";
				error += L"(\"]\"が必要です)";
				throw parser_error(error);
			}
			lex->advance();
		}
	}
}

void parser::parse_prefix(script_engine::block * block)
{
	if(lex->next == tk_plus)
	{
		lex->advance();
		parse_prefix(block);	//再帰
	}
	else if(lex->next == tk_minus)
	{
		const int operationLine = lex->line;
		lex->advance();
		parse_prefix(block);	//再帰
		write_operation(block, "negative", 1, operationLine);
	}
	else if(lex->next == tk_exclamation)
	{
		const int operationLine = lex->line;
		lex->advance();
		parse_prefix(block);	//再帰
		write_operation(block, "not", 1, operationLine);
	}
	else
	{
		parse_suffix(block);
	}
}

void parser::parse_product(script_engine::block * block)
{
	parse_prefix(block);
	while(lex->next == tk_asterisk || lex->next == tk_slash || lex->next == tk_percent)
	{
		const int operationLine = lex->line;
		char const * name = (lex->next == tk_asterisk) ? "multiply" : (lex->next == tk_slash) ? "divide" : "remainder";
		lex->advance();
		parse_prefix(block);
		write_operation(block, name, 2, operationLine);
	}
}

void parser::parse_sum(script_engine::block * block)
{
	parse_product(block);
	while(lex->next == tk_tilde || lex->next == tk_plus || lex->next == tk_minus)
	{
		const int operationLine = lex->line;
		if(folding && lex->next == tk_tilde)
			throw parser_error(L"Concatenation is not scalar.\r\n(定数式に連結は使えません)");
		char const * name = (lex->next == tk_tilde) ? "concatenate" : (lex->next == tk_plus) ? "add" : "subtract";
		lex->advance();
		parse_product(block);
		write_operation(block, name, 2, operationLine);
	}
}

void parser::parse_comparison(script_engine::block * block)
{
	parse_sum(block);
	switch(lex->next)
	{
		case tk_assign:
		{
			std::wstring error;
			error += L"Do you not mistake it for \"==\"?\r\n";
			error += L"(\"==\"と間違えてませんか？)";
			throw parser_error(error);
		}

		case tk_e:
		case tk_g:
		case tk_ge:
		case tk_l:
		case tk_le:
		case tk_ne:
			const int operationLine = lex->line;
			token_kind op = lex->next;
			lex->advance();
			parse_sum(block);
			write_operation(block, "compare", 2, operationLine);
			if(folding)
			{
				auto& result = folding->operands.back();
				const long double order = result.as_real();
				const bool test = op == tk_e ? order == 0 : op == tk_ne ? order != 0 :
					op == tk_g ? order > 0 : op == tk_ge ? order >= 0 :
					op == tk_l ? order < 0 : order <= 0;
				result = value(engine->get_boolean_type(), test);
				return;
			}
			switch(op)
			{
				case tk_e:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_e));
					break;
				case tk_g:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_g));
					break;
				case tk_ge:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_ge));
					break;
				case tk_l:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_l));
					break;
				case tk_le:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_le));
					break;
				case tk_ne:
					block->codes.push_back(code(lex->line, script_engine::pc_compare_ne));
					break;
			}
			break;
	}
}

void parser::parse_logic(script_engine::block * block)
{
	parse_comparison(block);
	while(lex->next == tk_and_then || lex->next == tk_or_else)
	{
		script_engine::command_kind cmd = (lex->next == tk_and_then) ? script_engine::pc_case_if_not : script_engine::pc_case_if;
		lex->advance();

		if(folding)
		{
			// Short-circuit like the VM, preserving the selected operand.
			// Still parse skipped operands to reject runtime references and calls.
			auto& stack = folding->operands;
			const bool outer = folding->skipped;
			folding->skipped = outer || stack.back().as_boolean() == (cmd == script_engine::pc_case_if);
			parse_comparison(block);
			if(!folding->skipped) stack[stack.size() - 2] = stack.back();
			stack.pop_back();
			folding->skipped = outer;
			continue;
		}

		block->codes.push_back(code(lex->line, script_engine::pc_dup));
		block->codes.push_back(code(lex->line, script_engine::pc_case_begin));
		block->codes.push_back(code(lex->line, cmd));
		block->codes.push_back(code(lex->line, script_engine::pc_pop));

		parse_comparison(block);

		block->codes.push_back(code(lex->line, script_engine::pc_case_end));
	}
}

void parser::parse_expression(script_engine::block * block)
{
	parse_logic(block);
}

int parser::parse_arguments(script_engine::block * block)
{
	int result = 0;
	if(lex->next == tk_open_par)
	{
		lex->advance();
		while(lex->next != tk_close_par)
		{
			++result;
			parse_expression(block);
			if(lex->next != tk_comma) break;
			lex->advance();
		}
		if(lex->next != tk_close_par)
		{
			std::wstring error;
			error += L"\")\" is nessasary.\r\n";
			error += L"(\")\"が必要です)";
			throw parser_error(error);
		}
		lex->advance();
	}
	return result;
}

static const char* compound_operation(token_kind kind)
{
	switch(kind)
	{
		case tk_add_assign: return "add";
		case tk_subtract_assign: return "subtract";
		case tk_multiply_assign: return "multiply";
		case tk_divide_assign: return "divide";
		case tk_remainder_assign: return "remainder";
		case tk_power_assign: return "power";
		default: return nullptr;
	}
}

// True only when a parsed statement ran into another token without a separator.
bool parser::parse_statements(script_engine::block * block)
{
	for( ; ; )
	{
		bool need_semicolon = true;

		if(lex->next == tk_word)
		{
			const auto ref = read_reference(true);
			const int operationLine = lex->line;
			symbol* s = ref.target;
			if(s->is_constant())
				throw parser_error(L"A constant cannot be written or called.\r\n"
					L"(定数への書き込みや呼び出しはできません)", ref.site.line);
			// Native constants also occupy function entries, never variable slots.
			if(s->sub && (engine->GetCompileProfile().syntaxFeatures & CompileProfile::Constants) &&
				(lex->next == tk_assign || lex->next == tk_inc || lex->next == tk_dec || compound_operation(lex->next)))
				throw parser_error(L"Assignment requires a variable.\r\n(代入の対象には変数が必要です)", ref.site.line);
			switch(lex->next)
			{
				case tk_assign:
					lex->advance();
					parse_expression(block);
					remember(block, ref.site);
					block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
					break;

				case tk_open_bra:
				{
					// A plain store can enclose a compound store in its RHS.
					// Keep index! validation but never keep a writable alias across that call.
					const bool guarded = (engine->GetCompileProfile().syntaxFeatures & CompileProfile::IndexedCompound) != 0;
					if(guarded && s->sub)
						throw parser_error(L"Indexed assignment requires a variable.\r\n"
							L"(添字代入の対象には変数が必要です)", ref.site.line);
					auto indexed = [&](script_engine::command_kind command) {
						remember(block, ref.site);
						block->codes.push_back(code(ref.site.line, command, s->level, s->variable));
					};
					if(guarded) indexed(script_engine::pc_begin_index);
					else block->codes.push_back(code(lex->line, script_engine::pc_push_variable_writable, s->level, s->variable));
					lex->advance();
					parse_expression(block);
					if(lex->next != tk_close_bra)
					{
						std::wstring error;
						error += L"\"]\" is nessasary.\r\n";
						error += L"(\"]\"が必要です)";
						throw parser_error(error);
					}
					lex->advance();
					const auto* op = guarded ? compound_operation(lex->next) : nullptr;
					if(guarded) indexed(op ? script_engine::pc_compound_index : script_engine::pc_plain_index);
					remember(block, ref.site);
					write_operation(block, "index!", 2, operationLine);
					if(!op && lex->next != tk_assign)
					{
						std::wstring error;
						error += L"\"=\" is nessasary.\r\n";
						error += L"(\"=\"が必要です)";
						throw parser_error(error);
					}
					if(guarded && !op)
						block->codes.push_back(code(lex->line, script_engine::pc_pop));
					const int opLine = lex->line;
					lex->advance();
					parse_expression(block);
					if(op)
					{
						indexed(script_engine::pc_check_operand);
						remember(block, ref.site);
						write_operation(block, op, 2, opLine);
					}
					if(guarded) indexed(script_engine::pc_store_index);
					else
					{
						remember(block, ref.site);
						block->codes.push_back(code(lex->line, script_engine::pc_assign_writable));
					}
					break;
				}

				case tk_add_assign:
				case tk_subtract_assign:
				case tk_multiply_assign:
				case tk_divide_assign:
				case tk_remainder_assign:
				case tk_power_assign:
					{
						const auto* f = compound_operation(lex->next);
						lex->advance();

						block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));

						parse_expression(block);
						write_operation(block, f, 2, operationLine);

						block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
					}
					break;

				case tk_inc:
				case tk_dec:
					{
						char const * f = (lex->next == tk_inc) ? "successor" : "predecessor";
						lex->advance();

						block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));
						write_operation(block, f, 1, operationLine);
						block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
					}
					break;
				default:
					//関数, sub呼出し
					if(s->sub == NULL)
					{
						std::wstring error;
						error += L"You cannot call a variable as if it were a function or a subroutine.\r\n";
						error += L"(変数は関数やsubのようには呼べません)";
						throw parser_error(error);
					}

					emit_call(block, ref, script_engine::pc_call);
			}
		}
		else if(lex->next == tk_CONST || lex->next == tk_ENUM)
			parse_constants(block);
		else if(lex->next == tk_LET || lex->next == tk_REAL)
		{
			lex->advance();

			if(lex->next != tk_word)
			{
				std::wstring error;
				error += L"Symbol name is nessasary.\r\n";
				error += L"(識別子が必要です)";
				throw parser_error(error);
			}

			symbol * s = search(lex->word);

			lex->advance();
			if(lex->next == tk_assign)
			{
				lex->advance();
				parse_expression(block);
				block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
			}
		}
		else if(lex->next == tk_LOCAL)
		{
			lex->advance();
			parse_inline_block(block, script_engine::bk_normal);
			need_semicolon = false;
		}
		else if(lex->next == tk_LOOP)
		{
			lex->advance();
			if(lex->next == tk_open_par)
			{
				parse_parentheses(block);
				int ip = block->codes.length;
				block->codes.push_back(code(lex->line, script_engine::pc_loop_count));
				parse_inline_block(block, script_engine::bk_loop);
				block->codes.push_back(code(lex->line, script_engine::pc_loop_back, ip));
				block->codes.push_back(code(lex->line, script_engine::pc_pop));
			}
			else
			{
				int ip = block->codes.length;
				parse_inline_block(block, script_engine::bk_loop);
				block->codes.push_back(code(lex->line, script_engine::pc_loop_back, ip));
			}
			need_semicolon = false;
		}
		else if(lex->next == tk_TIMES)
		{
			lex->advance();
			parse_parentheses(block);
			int ip = block->codes.length;
			if(lex->next == tk_LOOP)
			{
				lex->advance();
			}
			block->codes.push_back(code(lex->line, script_engine::pc_loop_count));
			parse_inline_block(block, script_engine::bk_loop);
			block->codes.push_back(code(lex->line, script_engine::pc_loop_back, ip));
			block->codes.push_back(code(lex->line, script_engine::pc_pop));
			need_semicolon = false;
		}
		else if(lex->next == tk_DO)
		{
			const int startLine = lex->line;
			lex->advance();
			if(lex->next != tk_open_cur)
				throw parser_error(L"Expected '{' after do.\r\n(do の後に { が必要です)", startLine);
			const int ip = block->codes.length;
			parse_inline_block(block, script_engine::bk_loop);
			if(lex->next != tk_WHILE || !lex->asciiWord)
				throw parser_error(L"Expected 'while' after do block.\r\n(do の後に while が必要です)", startLine);
			const int testLine = lex->line;
			lex->advance();
			const int closeLine = parse_parentheses(block, testLine);
			// Unlike a statement separator, this terminator is mandatory even at EOF.
			if(lex->next != tk_semicolon)
				throw parser_error(L"Expected ';' after do-while.\r\n(do-while の末尾に ; が必要です)", closeLine);

			// break skips to the end of the loop, including the condition.
			block->codes.push_back(code(testLine, script_engine::pc_loop_if));
			block->codes.push_back(code(testLine, script_engine::pc_loop_back, ip));
		}
		else if(lex->next == tk_WHILE)
		{
			lex->advance();
			int ip = block->codes.length;
			parse_parentheses(block);
			if(lex->next == tk_LOOP)
			{
				lex->advance();
			}
			block->codes.push_back(code(lex->line, script_engine::pc_loop_if));
			parse_inline_block(block, script_engine::bk_loop);
			block->codes.push_back(code(lex->line, script_engine::pc_loop_back, ip));
			need_semicolon = false;
		}
		else if(lex->next == tk_ASCENT || lex->next == tk_DESCENT)
		{
			const int operationLine = lex->line;
			bool back = lex->next == tk_DESCENT;
			lex->advance();

			if(lex->next != tk_open_par)
			{
				std::wstring error;
				error += L"\"(\" is nessasary.\r\n";
				error += L"(\"(\"が必要です)";
				throw parser_error(error);
			}
			lex->advance();

			if(lex->next == tk_LET || lex->next == tk_REAL)
			{
				lex->advance();
			}

			if(lex->next != tk_word)
			{
				std::wstring error;
				error += L"The symbol name is nessasary.\r\n";
				error += L"(識別子が必要です)";
				throw parser_error(error);
			}

			std::string s = lex->word;

			lex->advance();

			if(lex->next != tk_IN)
			{
				std::wstring error;
				error += L"\"in\" is nessasary.\r\n";
				error += L"(inが必要です)";
				throw parser_error(error);
			}
			lex->advance();

			parse_expression(block);

			if(lex->next != tk_range)
			{
				std::wstring error;
				error += L"\"..\" is nessasary.\r\n";
				error += L"(\"..\"が必要です)";
				throw parser_error(error);
			}
			lex->advance();

			parse_expression(block);

			if(lex->next != tk_close_par)
			{
				std::wstring error;
				error += L"\")\" is nessasary.\r\n";
				error += L"(\")\"が必要です)";
				throw parser_error(error);
			}
			lex->advance();

			if(lex->next == tk_LOOP)
			{
				lex->advance();
			}

			if(!back)
			{
				block->codes.push_back(code(lex->line, script_engine::pc_swap));
			}

			int ip = block->codes.length;

			block->codes.push_back(code(lex->line, script_engine::pc_dup2));
			write_operation(block, "compare", 2, operationLine);

			block->codes.push_back(code(lex->line, back ? script_engine::pc_loop_descent : script_engine::pc_loop_ascent));

			if(back)
			{
				write_operation(block, "predecessor", 1, operationLine);
			}

			script_engine::block * b = engine->new_block(block->level + 1, script_engine::bk_loop);
			std::vector < std::string > counter;
			counter.push_back(s);
			parse_block(b, & counter, false);
			block->codes.push_back(code(lex->line, script_engine::pc_dup));
			block->codes.push_back(code(lex->line, script_engine::pc_call, b, 1));

			if(!back)
			{
				write_operation(block, "successor", 1, operationLine);
			}

			block->codes.push_back(code(lex->line, script_engine::pc_loop_back, ip));
			block->codes.push_back(code(lex->line, script_engine::pc_pop));
			block->codes.push_back(code(lex->line, script_engine::pc_pop));

			need_semicolon = false;
		}
		else if(lex->next == tk_IF)
		{
			lex->advance();
			block->codes.push_back(code(lex->line, script_engine::pc_case_begin));

			parse_parentheses(block);
			block->codes.push_back(code(lex->line, script_engine::pc_case_if_not));
			parse_inline_block(block, script_engine::bk_normal);
			while(lex->next == tk_ELSE)
			{
				lex->advance();
				block->codes.push_back(code(lex->line, script_engine::pc_case_next));
				if(lex->next == tk_IF)
				{
					lex->advance();
					parse_parentheses(block);
					block->codes.push_back(code(lex->line, script_engine::pc_case_if_not));
					parse_inline_block(block, script_engine::bk_normal);
				}
				else
				{
					parse_inline_block(block, script_engine::bk_normal);
					break;
				}
			}

			block->codes.push_back(code(lex->line, script_engine::pc_case_end));
			need_semicolon = false;
		}
		else if(lex->next == tk_ALTERNATIVE)
		{
			lex->advance();
			parse_parentheses(block);
			block->codes.push_back(code(lex->line, script_engine::pc_case_begin));
			while(lex->next == tk_CASE)
			{
				const int operationLine = lex->line;
				lex->advance();

				if(lex->next != tk_open_par)
				{
					std::wstring error;
					error += L"\"(\" is nessasary.\r\n";
					error += L"(\"(\"が必要です)";
					throw parser_error(error);
				}
				block->codes.push_back(code(lex->line, script_engine::pc_case_begin));
				do
				{
					lex->advance();

					block->codes.push_back(code(lex->line, script_engine::pc_dup));
					parse_expression(block);
					write_operation(block, "compare", 2, operationLine);
					block->codes.push_back(code(lex->line, script_engine::pc_compare_e));
					block->codes.push_back(code(lex->line, script_engine::pc_dup));
					block->codes.push_back(code(lex->line, script_engine::pc_case_if));
					block->codes.push_back(code(lex->line, script_engine::pc_pop));

				}
				while(lex->next == tk_comma);
				block->codes.push_back(engine->push_literal(lex->line, value(engine->get_boolean_type(), false)));
				block->codes.push_back(code(lex->line, script_engine::pc_case_end));
				if(lex->next != tk_close_par)
				{
					std::wstring error;
					error += L"\")\" is nessasary.\r\n";
					error += L"(\")\"が必要です)";
					throw parser_error(error);
				}
				lex->advance();

				block->codes.push_back(code(lex->line, script_engine::pc_case_if_not));
				block->codes.push_back(code(lex->line, script_engine::pc_pop));
				parse_inline_block(block, script_engine::bk_normal);
				block->codes.push_back(code(lex->line, script_engine::pc_case_next));
			}
			if(lex->next == tk_OTHERS)
			{
				lex->advance();
				block->codes.push_back(code(lex->line, script_engine::pc_pop));
				parse_inline_block(block, script_engine::bk_normal);
			}
			else
			{
				block->codes.push_back(code(lex->line, script_engine::pc_pop));
			}
			block->codes.push_back(code(lex->line, script_engine::pc_case_end));
			need_semicolon = false;
		}
		else if(lex->next == tk_CONTINUE)
		{
			const int line = lex->line;
			// Only inline blocks may separate this statement from its loop.
			auto target = frame.rbegin();
			while(target != frame.rend() && target->kind == script_engine::bk_normal)
				++target;
			if(target == frame.rend() || target->kind != script_engine::bk_loop)
				throw parser_error(L"Expected a loop around continue.\r\n(continue は同じ実行単位のループ内でのみ使用できます)", line);

			lex->advance();
			if(lex->next != tk_semicolon)
				throw parser_error(L"Expected ';' after continue.\r\n(continue の後に ; が必要です)", line);
			block->codes.push_back(code(line, script_engine::pc_continue_loop));
		}
		else if(lex->next == tk_BREAK)
		{
			lex->advance();
			block->codes.push_back(code(lex->line, script_engine::pc_break_loop));
		}
		else if(lex->next == tk_RETURN)
		{
			lex->advance();
			switch(lex->next)
			{
				case tk_end:
				case tk_invalid:
				case tk_semicolon:
				case tk_close_cur:
					break;
				default:
					parse_expression(block);
					symbol * s = search_result();
					if(s == NULL)
					{
						std::wstring error;
						error += L"\"return\" can call in function only.\r\n";
						error += L"(ここはfunctionの中ではありません)";
						throw parser_error(error);
					}

					block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
			}
			block->codes.push_back(code(lex->line, script_engine::pc_break_routine));
		}
		else if(lex->next == tk_YIELD)
		{
			lex->advance();
			block->codes.push_back(code(lex->line, script_engine::pc_yield));
		}
		else if(lex->next == tk_at || lex->next == tk_SUB || lex->next == tk_FUNCTION || lex->next == tk_TASK)
		{
			bool is_event = lex->next == tk_at;

			lex->advance();
			if(lex->next != tk_word)
			{
				std::wstring error;
				error += L"Symbol name is nessasary.\r\n";
				error += L"(識別子が必要です)";
				throw parser_error(error);
			}

			symbol * s = search(lex->word);

			if(is_event)
			{
				if(s->sub->level > 1)
				{
					std::wstring error;
					error += L"\"@\" cannot use in inner function and task.\r\n";
					error += L"(イベントを深い階層に記述することはできません)";
					throw parser_error(error);
				}
				events[s->sub->name] = s->sub;
			}

			lex->advance();

			std::vector < std::string > args;
			if(s->sub->kind != script_engine::bk_sub)
			{
				if(lex->next == tk_open_par)
				{
					lex->advance();
					while(lex->next == tk_word || lex->next == tk_LET || lex->next == tk_REAL)
					{
						if(lex->next == tk_LET || lex->next == tk_REAL)
						{
							lex->advance();
							if(lex->next != tk_word)
							{
								std::wstring error;
								error += L"Function parameter is nessasary.\r\n";
								error += L"(仮引数が必要です)";
								throw parser_error(error);
							}
						}
						args.push_back(lex->word);
						lex->advance();
						if(lex->next != tk_comma)
							break;
						lex->advance();
					}
					if(lex->next != tk_close_par)
					{
						std::wstring error;
						error += L"\")\" is nessasary.\r\n";
						error += L"(\")\"が必要です)";
						throw parser_error(error);
					}
					lex->advance();
				}
			}
			else
			{
				//互換性のため空の括弧だけ許す
				if(lex->next == tk_open_par)
				{
					lex->advance();
					if(lex->next != tk_close_par)
					{
						std::wstring error;
						error += L"\")\" is nessasary.\r\n";
						error += L"(\")\"が必要…というか\"(\"要らんです)";
						throw parser_error(error);
					}
					lex->advance();
				}
			}
			parse_block(s->sub, & args, s->sub->kind == script_engine::bk_function);
			need_semicolon = false;
		}

		else if(lex->next != tk_semicolon)
			return false;

		// A final statement before '}' or EOF can omit the separator.
		if(need_semicolon && lex->next != tk_semicolon)
			return lex->next != tk_close_cur && lex->next != tk_end;

		if(lex->next == tk_semicolon)
			lex->advance();
	}
}

void parser::parse_inline_block(script_engine::block * block, script_engine::block_kind kind)
{
	script_engine::block * b = engine->new_block(block->level + 1, kind);
	parse_block(b, NULL, false);
	block->codes.push_back(code(lex->line, script_engine::pc_call, b, 0));
}

void parser::parse_block(script_engine::block * block, std::vector < std::string > const * args, bool adding_result)
{
	if(lex->next != tk_open_cur)
	{
		std::wstring error;
		error += L"\"{\" is nessasary.\r\n";
		error += L"(\"{\"が必要です)";
		throw parser_error(error);
	}
	lex->advance();

	frame.push_back(scope(block->kind));

	scan_current_scope(block->level, args, adding_result);

	if(args != NULL)
	{
		for(unsigned i = 0; i < args->size(); ++i)
		{
			symbol * s = search((* args) [i]);
			block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
		}
	}
	const bool missingSeparator = parse_statements(block);

	frame.pop_back();

	if(lex->next != tk_close_cur)
	{
		std::wstring error;
		error += L"\"}\" is nessasary.\r\n";
		error += L"(\"}\"が必要です)";
		if(missingSeparator)
		{
			error += L"\r\nCheck whether the previous statement is missing a semicolon (;).";
			error += L"\r\n直前の文末に「;」を付け忘れていないか確認してください。";
		}
		throw parser_error(error);
	}
	lex->advance();
}

/* script_engine */

CompileProfile::CompileProfile(int generation, int encoding, bool editor, int count,
	const function* bindings, const std::vector<BindingRange>& ends)
	: tableEnds_(ends), version(generation),
	  syntaxFeatures(generation == 4 ? DoWhile | Continue | IndexedCompound | Constants : 0u),
	  lookup(generation == 4 ? Lookup::BuiltinNamespaces : Lookup::Legacy),
	  encoding(encoding), editorIncludes(editor)
{
	if ((version != 3 && version != 4) || count < 0 || (count && !bindings))
		throw std::invalid_argument("Invalid compile profile");
	// Own the names even for registrations supplied by the caller. Binding
	// addresses, arities and table order all participate in cache equality.
	names_.reserve(count);
	bindings_.reserve(count);
	for (int i = 0; i < count; ++i) {
		names_.emplace_back(bindings[i].name);
		bindings_.push_back({names_.back().c_str(), bindings[i].func, bindings[i].arguments});
	}
}

bool CompileProfile::SameContext(const CompileProfile& other) const
{
	if (version != other.version || syntaxFeatures != other.syntaxFeatures || lookup != other.lookup ||
		abi != other.abi || editorIncludes != other.editorIncludes ||
		tableEnds_ != other.tableEnds_ || names_ != other.names_) return false;
	for (size_t i = 0; i < bindings_.size(); ++i) {
		if (bindings_[i].func != other.bindings_[i].func ||
			bindings_[i].arguments != other.bindings_[i].arguments) return false;
	}
	return true;
}

script_engine::script_engine(script_type_manager* types, const std::string& source, int count, const function* bindings)
	: script_engine(types, std::vector<char>(source.begin(), source.end()), count, bindings)
{}

script_engine::script_engine(script_type_manager* types, const std::vector<char>& source, int count, const function* bindings)
	: script_engine(types, source, std::make_shared<const CompileProfile>(3,
		source.size() >= 2 && Encoding::IsUtf16Le(source.data(), 2) ? Encoding::UTF16LE : Encoding::SHIFT_JIS,
		false, count, bindings))
{}

script_engine::script_engine(script_type_manager* types, const std::vector<char>& source, CompileProfilePtr profile, bool detailed)
	: data(NULL), type_manager(types), profile_(std::move(profile))
{
	if(detailed) diagnostics_.reset(new Diagnostics());
	main_block = new_block(0, bk_normal);
	const char* begin = source.empty() ? "" : source.data();
	scanner s(begin, begin + source.size(), profile_->syntaxFeatures);
	parser p(this, &s, profile_->Count(), profile_->Bindings());
	events = p.events;
	error = p.error;
	error_message = p.error_message;
	error_line = p.error_line;
}

script_engine::~script_engine()
{
	blocks.clear();
}

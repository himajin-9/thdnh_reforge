#include "ScriptOperations.hpp"
#include "GstdUtility.hpp"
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
	parser_error(std::wstring const & the_message) : gstd::wexception(the_message)
	{
	}

private:

};

/* lexical analyzer */

enum token_kind
{
	tk_end, tk_invalid, tk_word, tk_real, tk_char, tk_string, tk_open_par, tk_close_par, tk_open_bra, tk_close_bra, tk_open_cur,
	   tk_close_cur, tk_open_abs, tk_close_abs, tk_comma, tk_semicolon, tk_tilde, tk_assign, tk_plus, tk_minus, tk_inc, tk_dec,
	   tk_asterisk, tk_slash, tk_percent, tk_caret, tk_e, tk_g, tk_ge, tk_l, tk_le, tk_ne, tk_exclamation, tk_ampersand,
	   tk_and_then, tk_vertical, tk_or_else, tk_at, tk_add_assign, tk_subtract_assign, tk_multiply_assign, tk_divide_assign,
	   tk_remainder_assign, tk_power_assign, tk_range, tk_ALTERNATIVE, tk_ASCENT, tk_BREAK, tk_CASE, tk_DESCENT, tk_ELSE,
	   tk_FUNCTION, tk_IF, tk_IN, tk_LET, tk_LOCAL, tk_LOOP, tk_OTHERS, tk_REAL, tk_RETURN, tk_SUB, tk_TASK,
	   tk_TIMES, tk_WHILE, tk_YIELD,
};

class scanner
{
	int encoding;
	char const * current;
	char const * endPoint;

	inline wchar_t current_char();
	inline wchar_t index_from_current_char(int index);
	inline wchar_t next_char();
public:
	token_kind next;
	std::string word;
	long double real_value;
	wchar_t char_value;
	std::wstring string_value;
	int line;

	scanner(char const * source, char const * end) : current(source), line(1)
	{
		endPoint = end;
		encoding = Encoding::SHIFT_JIS;
		if(end - source >= 2 && Encoding::IsUtf16Le(source, 2))
		{
			encoding = Encoding::UTF16LE;

			int bomSize = Encoding::GetBomSize(source, 2);
			current += bomSize;
		}

		advance();
	}

	scanner(scanner const & source) :
		encoding(source.encoding),
		current(source.current), endPoint(source.endPoint),
		next(source.next),
		word(source.word),
		line(source.line)
	{
	}

	void skip();
	void advance();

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
	if(encoding == Encoding::UTF16LE)
	{
		current += 2;
	}
	else
	{
		++current;
	}

	wchar_t res = current_char();
	return res;
}

void scanner::skip()
{
	//空白を飛ばす
	wchar_t ch1 = current_char();
	wchar_t ch2 = index_from_current_char(1);
	while(ch1 == '\r' || ch1 == '\n' || ch1 == L'\t' || ch1 == L' '
	   || ch1 == L'#' || (ch1 == L'/' && (ch2 == L'/' || ch2 == L'*')))
	   {
		   //コメントを飛ばす
		   if(ch1 == L'#' ||
			   (ch1 == L'/' && (ch2 == L'/' || ch2 == L'*')))
		   {
			   if(ch1 == L'#' || ch2 == L'/')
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
					   if(!ch1)throw parser_error(L"Unterminated comment");
					   if(ch1 == L'\n') ++line;
					   ch1 = next_char();
					   ch2 = index_from_current_char(1);
				   }
				   ch1 = next_char();
				   ch1 = next_char();
			   }
		   }
		   else if(ch1 == L'\n')
		   {
			   ++line;
			   ch1 = next_char();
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

void scanner::advance()
{
	skip();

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
				if(encoding == Encoding::UTF16LE)
				{
					word = "";
					do
					{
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
				else if(word == "descent")
					next = tk_DESCENT;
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
		int level;
		script_engine::block * sub;
		int variable;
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

	void parse_parentheses(script_engine::block * block);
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
	void register_function(function const & func);
	symbol * search(std::string const & name);
	symbol * search_result();
	void scan_current_scope(int level, std::vector < std::string > const * args, bool adding_result);
	void write_operation(script_engine::block * block, char const * name, int clauses);

	typedef script_engine::code code;
};

parser::parser(script_engine * e, scanner * s, int funcc, function const * funcv) : engine(e), lex(s), frame(), error(false), error_line(-1)
{
	frame.push_back(scope(script_engine::bk_normal));

	for(size_t i = 0; i < script_detail::operationCount; ++i)
		register_function(script_detail::operations[i]);

	for(int i = 0; i < funcc; ++i)
		register_function(funcv[i]);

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
		error_line = lex->line;
	}
}

void parser::register_function(function const & func)
{
	symbol s;
	s.level = 0;
	s.sub = engine->new_block(0, script_engine::bk_function);
	s.sub->arguments = func.arguments;
	s.sub->name = func.name;
	s.sub->func = func.func;
	s.variable = -1;
	frame[0] [func.name] = s;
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

parser::symbol * parser::search_result()
{
	for(size_t i = frame.size(); i > 0;)
	{
		--i;
		if(frame[i].find("result") != frame[i].end())
			return & (frame[i] ["result"]);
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

void parser::write_operation(script_engine::block * block, char const * name, int clauses)
{
	symbol * s = search(name);
	assert(s != NULL);
	if(s->sub->arguments != clauses)
	{
		std::wstring error;
		error += L"Overwriting function does not allow to different argument count.\r\n";
		error += L"(演算子に対応する関数が上書き定義されましたが引数の数が違います)";
		throw parser_error(error);
	}

	block->codes.push_back(script_engine::code(lex->line, script_engine::pc_call_and_push_result, s->sub, clauses));
}

void parser::parse_parentheses(script_engine::block * block)
{
	if(lex->next != tk_open_par)
	{
		std::wstring error;
		error += L"\"(\" is nessasary.\r\n";
		error += L"(\"(\"が必要です)";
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
}

void parser::parse_clause(script_engine::block * block)
{
	if(lex->next == tk_real)
	{
		block->codes.push_back(code(lex->line, script_engine::pc_push_value, value(engine->get_real_type(), lex->real_value)));
		lex->advance();
	}
	else if(lex->next == tk_char)
	{
		block->codes.push_back(code(lex->line, script_engine::pc_push_value, value(engine->get_char_type(), lex->char_value)));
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

		block->codes.push_back(code(lex->line, script_engine::pc_push_value, value(engine->get_string_type(), str)));
	}
	else if(lex->next == tk_word)
	{
		symbol * s = search(lex->word);
		if(s == NULL)
		{
			std::wstring error;
			error += StringUtility::FormatToWide("%s is not defined.\r\n", lex->word.c_str());
			error += StringUtility::FormatToWide("(%sは未定義の識別子です)", lex->word.c_str());
			throw parser_error(error);
		}

		lex->advance();

		if(s->sub != NULL)
		{
			if(s->sub->kind != script_engine::bk_function)
			{
				std::wstring error;
				error += L"sub and task cannot call in the statement.\r\n";
				error += L"(subやtaskは式中で呼べません)";
				throw parser_error(error);
			}

			int argc = parse_arguments(block);

			if(argc != s->sub->arguments)
			{
				std::wstring error;
				error += StringUtility::FormatToWide(
					"%s incorrect number of parameters. Check to make sure you have the correct number of parameters.\r\n",
					s->sub->name.c_str());
				error += StringUtility::FormatToWide("(%sの引数の数が違います)", s->sub->name.c_str());
				throw parser_error(error);
			}

			block->codes.push_back(code(lex->line, script_engine::pc_call_and_push_result, s->sub, argc));
		}
		else
		{
			//変数
			block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));
		}
	}
	else if(lex->next == tk_open_bra)
	{
		lex->advance();
		block->codes.push_back(code(lex->line, script_engine::pc_push_value, value(engine->get_string_type(), std::wstring())));
		while(lex->next != tk_close_bra)
		{
			parse_expression(block);
			write_operation(block, "append", 2);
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
		lex->advance();
		parse_expression(block);
		write_operation(block, "absolute", 1);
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
		lex->advance();
		parse_suffix(block); //再帰
		write_operation(block, "power", 2);
	}
	else
	{
		while(lex->next == tk_open_bra)
		{
			lex->advance();
			parse_expression(block);

			if(lex->next == tk_range)
			{
				lex->advance();
				parse_expression(block);
				write_operation(block, "slice", 3);
			}
			else
			{
				write_operation(block, "index_", 2);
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
		lex->advance();
		parse_prefix(block);	//再帰
		write_operation(block, "negative", 1);
	}
	else if(lex->next == tk_exclamation)
	{
		lex->advance();
		parse_prefix(block);	//再帰
		write_operation(block, "not", 1);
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
		char const * name = (lex->next == tk_asterisk) ? "multiply" : (lex->next == tk_slash) ? "divide" : "remainder";
		lex->advance();
		parse_prefix(block);
		write_operation(block, name, 2);
	}
}

void parser::parse_sum(script_engine::block * block)
{
	parse_product(block);
	while(lex->next == tk_tilde || lex->next == tk_plus || lex->next == tk_minus)
	{
		char const * name = (lex->next == tk_tilde) ? "concatenate" : (lex->next == tk_plus) ? "add" : "subtract";
		lex->advance();
		parse_product(block);
		write_operation(block, name, 2);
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
			token_kind op = lex->next;
			lex->advance();
			parse_sum(block);
			write_operation(block, "compare", 2);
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

// True only when a parsed statement ran into another token without a separator.
bool parser::parse_statements(script_engine::block * block)
{
	for( ; ; )
	{
		bool need_semicolon = true;

		if(lex->next == tk_word)
		{
			symbol * s = search(lex->word);
			if(s == NULL)
			{
				std::wstring error;
				error += StringUtility::FormatToWide("%s is not defined.\r\n", lex->word.c_str());
				error += StringUtility::FormatToWide("(%sは未定義の識別子です)", lex->word.c_str());
				throw parser_error(error);
			}
			lex->advance();
			switch(lex->next)
			{
				case tk_assign:
					lex->advance();
					parse_expression(block);
					block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
					break;

				case tk_open_bra:
					block->codes.push_back(code(lex->line, script_engine::pc_push_variable_writable, s->level, s->variable));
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
					write_operation(block, "index!", 2);
					if(lex->next != tk_assign)
					{
						std::wstring error;
						error += L"\"=\" is nessasary.\r\n";
						error += L"(\"=\"が必要です)";
						throw parser_error(error);
					}
					lex->advance();
					parse_expression(block);
					block->codes.push_back(code(lex->line, script_engine::pc_assign_writable));
					break;

				case tk_add_assign:
				case tk_subtract_assign:
				case tk_multiply_assign:
				case tk_divide_assign:
				case tk_remainder_assign:
				case tk_power_assign:
					{
						char const * f;
						switch(lex->next)
						{
							case tk_add_assign:
								f = "add";
								break;
							case tk_subtract_assign:
								f = "subtract";
								break;
							case tk_multiply_assign:
								f = "multiply";
								break;
							case tk_divide_assign:
								f = "divide";
								break;
							case tk_remainder_assign:
								f = "remainder";
								break;
							case tk_power_assign:
								f = "power";
								break;
						}
						lex->advance();

						block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));

						parse_expression(block);
						write_operation(block, f, 2);

						block->codes.push_back(code(lex->line, script_engine::pc_assign, s->level, s->variable));
					}
					break;

				case tk_inc:
				case tk_dec:
					{
						char const * f = (lex->next == tk_inc) ? "successor" : "predecessor";
						lex->advance();

						block->codes.push_back(code(lex->line, script_engine::pc_push_variable, s->level, s->variable));
						write_operation(block, f, 1);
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

					int argc = parse_arguments(block);

					if(argc != s->sub->arguments)
					{
						std::wstring error;
						error += StringUtility::FormatToWide(
							"%s incorrect number of parameters. Check to make sure you have the correct number of parameters.\r\n",
							s->sub->name.c_str());
						error += StringUtility::FormatToWide("(%sの引数の数が違います)", s->sub->name.c_str());
						throw parser_error(error);
					}

					block->codes.push_back(code(lex->line, script_engine::pc_call, s->sub, argc));
			}
		}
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
			write_operation(block, "compare", 2);

			block->codes.push_back(code(lex->line, back ? script_engine::pc_loop_descent : script_engine::pc_loop_ascent));

			if(back)
			{
				write_operation(block, "predecessor", 1);
			}

			script_engine::block * b = engine->new_block(block->level + 1, script_engine::bk_loop);
			std::vector < std::string > counter;
			counter.push_back(s);
			parse_block(b, & counter, false);
			block->codes.push_back(code(lex->line, script_engine::pc_dup));
			block->codes.push_back(code(lex->line, script_engine::pc_call, b, 1));

			if(!back)
			{
				write_operation(block, "successor", 1);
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
					write_operation(block, "compare", 2);
					block->codes.push_back(code(lex->line, script_engine::pc_compare_e));
					block->codes.push_back(code(lex->line, script_engine::pc_dup));
					block->codes.push_back(code(lex->line, script_engine::pc_case_if));
					block->codes.push_back(code(lex->line, script_engine::pc_pop));

				}
				while(lex->next == tk_comma);
				block->codes.push_back(code(lex->line, script_engine::pc_push_value, value(engine->get_boolean_type(), false)));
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

script_engine::script_engine(script_type_manager * a_type_manager, std::string const & source, int funcc, function const * funcv) :
   data(NULL), type_manager(a_type_manager)
   {
	   main_block = new_block(0, bk_normal);

	   scanner s(source.c_str(), source.c_str() + source.size());
	   parser p(this, & s, funcc, funcv);

	   events = p.events;

	   error = p.error;
	   error_message = p.error_message;
	   error_line = p.error_line;
}

script_engine::script_engine(script_type_manager * a_type_manager, std::vector<char> const & source, int funcc, function const * funcv) :
   data(NULL), type_manager(a_type_manager)
   {
	   main_block = new_block(0, bk_normal);

	   if(false)
	   {
		   wchar_t* pStart = (wchar_t*)&source[0];
		   wchar_t* pEnd = (wchar_t*)(&source[0] + (std::min<size_t>)(source.size(), 64));
		   std::wstring str = std::wstring(pStart, pEnd);
		   //Logger::WriteTop(str);
	   }
	   const char* begin = source.empty() ? "" : source.data();
	   scanner s(begin, begin + source.size());
	   parser p(this, & s, funcc, funcv);

	   events = p.events;

	   error = p.error;
	   error_message = p.error_message;
	   error_line = p.error_line;
}

script_engine::~script_engine()
{
	blocks.clear();
}

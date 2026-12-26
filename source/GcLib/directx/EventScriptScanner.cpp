#include"EventScript.hpp"
#include"DirectGraphics.hpp"
#include"DirectInput.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//EventScriptScanner
**********************************************************/
const int EventScriptScanner::TOKEN_TAG_START = EventScriptToken::TK_OPENB;
const int EventScriptScanner::TOKEN_TAG_END = EventScriptToken::TK_CLOSEB;
const std::string EventScriptScanner::TAG_START = "[";
const std::string EventScriptScanner::TAG_END = "]";
const std::string EventScriptScanner::TAG_NEW_LINE = "r";
const std::string EventScriptScanner::TAG_RUBY = "ruby";
const std::string EventScriptScanner::TAG_FONT = "font";
const char CHAR_TAG_START = '[';
const char CHAR_TAG_END = ']';
EventScriptScanner::EventScriptScanner(char* str,int size)
{
	std::vector<char> buf;
	buf.resize(size);
	if(buf.size() != 0)
	{
		memcpy(&buf[0], str, size);
	}

	buf.push_back('\0');
	this->EventScriptScanner::EventScriptScanner(buf);
}
EventScriptScanner::EventScriptScanner(std::string str)
{
	std::vector<char> buf;
	buf.resize(str.size()+1);
	memcpy(&buf[0], str.c_str(), str.size()+1);
	this->EventScriptScanner::EventScriptScanner(buf);
}
EventScriptScanner::EventScriptScanner(std::vector<char>& buf)
{
	buffer_ = buf;
	pointer_ = buffer_.begin();

	line_ = 1;
	bTagScan_ = false;
}
EventScriptScanner::~EventScriptScanner()
{

}

char EventScriptScanner::_NextChar()
{
	if(HasNext() == false)
	{
		_RaiseError(L"_NextChar:すでに文字列終端です");
	}

	if(IsDBCSLeadByte(*pointer_))pointer_+=2;
	else pointer_++;

	if(IsDBCSLeadByte(*pointer_) == 0 && *pointer_ == '\n')
		line_++;
	return *pointer_;
}
void EventScriptScanner::_SkipComment()
{
	while(true)
	{
		std::vector<char>::iterator posStart = pointer_;
		_SkipSpace();

		char ch = *pointer_;

		if(ch=='/')
		{//コメントアウト処理
			std::vector<char>::iterator tPos = pointer_;
			ch = _NextChar();
			if(ch=='/')
			{// "//"
				while(true)
				{
					ch = _NextChar();
					if(IsDBCSLeadByte(ch))continue;
					if(ch =='\r' || ch == '\n')break;
				}
			}
			else if(ch=='*')
			{// "/*"-"*/"
				while(true)
				{
					ch = _NextChar();
					if(ch=='*')
					{
						ch = _NextChar();
						if(ch=='/')
							break;
					}
				}
				ch = _NextChar();
			}
			else
			{
				pointer_ = tPos;
				ch = '/';
			}
		}

		//スキップも空白飛ばしも無い場合、終了
		if(posStart == pointer_)break;
	}
}
void EventScriptScanner::_SkipSpace()
{
	char ch = *pointer_;
	while(true)
	{
		if(ch!=' ' && ch!='\t')break;
		ch = _NextChar();
	}
}
void EventScriptScanner::_RaiseError(std::wstring str)
{
	throw gstd::wexception(str);
}
bool EventScriptScanner::_IsTextStartSign()
{
	if(bTagScan_)return false;

	bool res = false;
	char ch = *pointer_;

	if(false && ch == '\\')
	{
		std::vector<char>::iterator pos = pointer_;
		ch = _NextChar();//次のタグまで進める
		bool bDBSSLeadByte = IsDBCSLeadByte(ch) != 0;
		bool bLess = (!bDBSSLeadByte && ch == CHAR_TAG_START );
		if(!bLess)
		{
			res = false;
			SetCurrentPointer(pos);
		}
		else
		{
			res = bDBSSLeadByte || !bLess;
		}
	}
	else
	{
		bool bDBSSLeadByte = IsDBCSLeadByte(ch) != 0;
		bool bLess = (!bDBSSLeadByte && ch == CHAR_TAG_START );
		res = bDBSSLeadByte || !bLess;
	}

	return res;
}
bool EventScriptScanner::_IsTextScan()
{
	bool res = false;
	char ch = _NextChar();
	if(!HasNext())
	{
		return false;
	}
	else if(ch=='/')
	{
		ch = *(pointer_+1);
		if(ch== '/' || ch =='*')res = false;
	}
	else if(false && ch == '\\')
	{
		ch = _NextChar();//次のタグまで進める
		res = true;
	}
	else
	{
		bool bGreater = (IsDBCSLeadByte(ch) == 0 && ch == CHAR_TAG_END );
		if(bGreater)
		{
			_RaiseError(L"テキスト中にタグ終了文字が存在しました");
		}
		bool bNotLess = !(IsDBCSLeadByte(ch) == 0 && ch == CHAR_TAG_START );
		res = bNotLess;
	}
	return res;
}
EventScriptToken& EventScriptScanner::GetToken()
{
	return token_;
}
EventScriptToken& EventScriptScanner::Next()
{
	if(!HasNext())
	{
		_RaiseError(L"Next:すでに終端です");
	}

	_SkipComment();//コメントをとばします

	char ch = *pointer_;
	if(ch == '\0')
	{
		token_ = EventScriptToken(EventScriptToken::TK_EOF, "\0");
		return token_;
	}

	EventScriptToken::Type type = EventScriptToken::TK_UNKNOWN;
	std::vector<char>::iterator posStart = pointer_;//先頭を保存

	if(_IsTextStartSign())
	{
		ch = *pointer_;

		posStart = pointer_;
		while(_IsTextScan())
		{

		}

		ch = *pointer_;
		if(IsDBCSLeadByte(*pointer_) == 0 && ch == CHAR_TAG_START )
		{
		}
		else if(!HasNext())
		{
		}
//		else _RaiseError("Next:すでに文字列終端です");

		type = EventScriptToken::TK_TEXT;
		std::string text = std::string(posStart, pointer_);
		text = StringUtility::ReplaceAll(text, "\\", "");
		token_ = EventScriptToken(type, text);
	}
	else
	{
		switch(ch)
		{
			case '\0': type = EventScriptToken::TK_EOF; break;//終端
			case ',': _NextChar(); type = EventScriptToken::TK_COMMA;  break;
			case '=': _NextChar(); type = EventScriptToken::TK_EQUAL;  break;
			case '(': _NextChar(); type = EventScriptToken::TK_OPENP; break;
			case ')': _NextChar(); type = EventScriptToken::TK_CLOSEP; break;
			case '[': _NextChar(); type = EventScriptToken::TK_OPENB; break;
			case ']': _NextChar(); type = EventScriptToken::TK_CLOSEB; break;
			case '{': _NextChar(); type = EventScriptToken::TK_OPENC; break;
			case '}': _NextChar(); type = EventScriptToken::TK_CLOSEC; break;
			case '*': _NextChar(); type = EventScriptToken::TK_ASTERISK; break;
			case '/': _NextChar(); type = EventScriptToken::TK_SLASH; break;
			case ':': _NextChar(); type = EventScriptToken::TK_COLON; break;
			case ';': _NextChar(); type = EventScriptToken::TK_SEMICOLON; break;
			case '~': _NextChar(); type = EventScriptToken::TK_TILDE; break;
			case '!': _NextChar(); type = EventScriptToken::TK_EXCLAMATION; break;
			case '#': _NextChar(); type = EventScriptToken::TK_SHARP; break;
			case '<': _NextChar(); type = EventScriptToken::TK_LESS; break;
			case '>': _NextChar(); type = EventScriptToken::TK_GREATER; break;

			case '"':
			{
				ch = _NextChar();//1つ進めて
				char pre = ch;
				while(true)
				{
					if(ch == '"' && pre != '\\')break;
					pre = ch;
					ch = _NextChar();//次のダブルクオーテーションまで進める
				}

				if(ch == '"') _NextChar();//ダブルクオーテーションだったら1つ進める
				else _RaiseError(L"Next:すでに文字列終端です");
				type = EventScriptToken::TK_STRING;
				break;
			}

			case '\r':case '\n'://改行
				//改行がいつまでも続くようなのも1つの改行として扱う
				while(ch=='\r' || ch=='\n') ch = _NextChar();
				type = EventScriptToken::TK_NEWLINE;
				break;

			case '+':case '-':
			{
				if(ch == '+')
				{
					ch = _NextChar(); type = EventScriptToken::TK_PLUS;

				}
				else if(ch == '-')
				{
					ch = _NextChar(); type = EventScriptToken::TK_MINUS;
				}

				if(!isdigit(ch))break;//次が数字でないなら抜ける
			}


			default:
			{
				if(isdigit(ch))
				{
					//整数か実数
					while(isdigit(ch))ch = _NextChar();//数字だけの間ポインタを進める
					type = EventScriptToken::TK_INT;
					if( ch == '.' )
					{
						//実数か整数かを調べる。小数点があったら実数
						ch = _NextChar();
						while(isdigit(ch))ch = _NextChar();//数字だけの間ポインタを進める
						type = EventScriptToken::TK_REAL;
					}

					if( ch == 'E' || ch == 'e')
					{
						//1E-5みたいなケース
						std::vector<char>::iterator pos = pointer_;
						ch = _NextChar();
						while(isdigit(ch) || ch=='-')ch = _NextChar();//数字だけの間ポインタを進める
						type = EventScriptToken::TK_REAL;
					}

				}
				else if(isalpha(ch) || ch == '_')
				{
					//たぶん識別子
					while(isalpha(ch) || isdigit(ch) || ch == '_')ch = _NextChar();//たぶん識別子な間ポインタを進める
					type = EventScriptToken::TK_ID;
				}
				else
				{
					_NextChar();
					type = EventScriptToken::TK_UNKNOWN;
				}
				break;
			}
		}
		if(type == EventScriptScanner::TOKEN_TAG_START)bTagScan_ = true;
		else if(type == EventScriptScanner::TOKEN_TAG_END)bTagScan_ = false;

		if(type == EventScriptToken::TK_STRING)
		{
			//\を除去
			std::string str = StringUtility::ReplaceAll(std::string(posStart, pointer_), "\\\"", "\"");
			token_ = EventScriptToken(type, str);
		}
		else
		{
			token_ = EventScriptToken(type, std::string(posStart, pointer_));
		}

	}

	return token_;
}
bool EventScriptScanner::HasNext()
{
	return pointer_ != buffer_.end() && *pointer_ != '\0' &&token_.GetType()!=EventScriptToken::TK_EOF;
}
void EventScriptScanner::CheckType(EventScriptToken& tok, int type)
{
	if(tok.type_ != type)
	{
		std::wstring str = StringUtility::Format(L"CheckType error[%s]:",tok.element_.c_str());
		_RaiseError(str);
	}
}
void EventScriptScanner::CheckIdentifer(EventScriptToken& tok, std::string id)
{
	if(tok.type_ != EventScriptToken::TK_ID || tok.GetIdentifier() != id)
	{
		std::wstring str = StringUtility::Format(L"CheckID error[%s]:",tok.element_.c_str());
		_RaiseError(str);
	}
}
int EventScriptScanner::GetCurrentLine()
{
	return line_;
}
int EventScriptScanner::SearchCurrentLine()
{
	int line=1;
	char* pbuf=&(*buffer_.begin());
	char* ebuf=&(*pointer_);
	while(true)
	{
		if(pbuf>=ebuf)break;
		else if(*pbuf=='\n')line++;
		if(IsDBCSLeadByte(*pbuf))pbuf+=2;
		else pbuf++;
	}
	return line;
}
std::vector<char>::iterator EventScriptScanner::GetCurrentPointer()
{
	return pointer_;
}
void EventScriptScanner::SetCurrentPointer(std::vector<char>::iterator pos)
{
	pointer_ = pos;
}
int EventScriptScanner::GetCurrentPosition()
{
	if(buffer_.size() == 0)return 0;
	return CheckedCount(pointer_ - buffer_.begin());
}


//EventScriptToken
std::string& EventScriptToken::GetIdentifier()
{
	if(type_ != TK_ID)
	{
		throw gstd::wexception(L"EventScriptToken::GetIdentifier:データのタイプが違います");
	}
	return element_;
}
std::string EventScriptToken::GetString()
{
	if(type_ != TK_STRING)
	{
		throw gstd::wexception(L"EventScriptToken::GetString:データのタイプが違います");
	}
	return element_.substr(1,element_.size()-2);
}
int EventScriptToken::GetInteger()
{
	if(type_ != TK_INT)
	{
		throw gstd::wexception(L"EventScriptToken::GetInterger:データのタイプが違います");
	}
	return atoi(element_.c_str());
}
double EventScriptToken::GetReal()
{
	if(type_ != TK_REAL && type_ != TK_INT)
	{
		throw gstd::wexception(L"EventScriptToken::GetReal:データのタイプが違います");
	}
	return atof(element_.c_str());
}
bool EventScriptToken::GetBoolean()
{
	bool res = false;
	if(type_ == TK_REAL && type_ == TK_INT)
	{
		res = GetReal() == 1;
	}
	else
	{
		res = element_ == "true";
	}
	return res;
}

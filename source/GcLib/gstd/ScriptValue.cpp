#include "Script.hpp"
#include "GstdUtility.hpp"
#include <cassert>
#include <cstdlib>

using namespace gstd;

std::string gstd::to_mbcs(std::wstring const & s)
{
	std::string result = StringUtility::ConvertWideToMulti(s);
	//int len = std::wcstombs(NULL, s.c_str(), s.size());
	//if(len < 0)
	//	return "(BAD-DATA)";
	//char * buffer = new char[len + 1];
	//std::wcstombs(buffer, s.c_str(), len);
	//std::string result(buffer, len);
	//delete[] buffer;
	return result;
}

std::wstring gstd::to_wide(std::string const & s)
{
	std::wstring result = StringUtility::ConvertMultiToWide(s);
	//int len = std::mbstowcs(NULL, s.c_str(), s.size());
	//wchar_t * buffer = new wchar_t[len + 1];
	//std::mbstowcs(buffer, s.c_str(), len);
	//std::wstring result(buffer, len);
	//delete[] buffer;
	return result;
}

/* value */

value::value(type_data * t, std::wstring v)
{
	data = new body();
	data->ref_count = 1;
	data->type = t;
	for(unsigned i = 0; i < v.size(); ++i)
		data->array_value.push_back(value(t->get_element(), v[i]));
}

void value::append(type_data * t, value const & x)
{
	unique();
	data->type = t;
	data->array_value.push_back(x);
}

void value::concatenate(value const & x)
{
	unique();
	unsigned l = data->array_value.length;
	unsigned r = x.data->array_value.length;
	unsigned t = l + r;
	if(l == 0)
		data->type = x.data->type;
	while(data->array_value.capacity < t)
		data->array_value.expand();
	for(unsigned i = 0; i < r; ++i)
		data->array_value[l + i] = x.data->array_value.at[i];
	data->array_value.length = t;
}

long double value::as_real() const
{
	if(data == NULL)
		return 0.0L;
	else
	{
		switch(data->type->get_kind())
		{
			case type_data::tk_real:
				return data->real_value;
			case type_data::tk_char:
				return static_cast < long double > (data->char_value);
			case type_data::tk_boolean:
				return (data->boolean_value) ? 1.0L : 0.0L;
			case type_data::tk_array:
				if(data->type->get_element()->get_kind() == type_data::tk_char)
					return std::atof(to_mbcs(as_string()).c_str());
				else
					return 0.0L;
			default:
				assert(false);
				return 0.0L;
		}
	}
}

wchar_t value::as_char() const
{
	if(data == NULL)
		return 0.0L;
	else
	{
		switch(data->type->get_kind())
		{
			case type_data::tk_real:
				if(!(data->real_value >= 0 && data->real_value < 65536))return L'\0';
				return static_cast<wchar_t>(data->real_value);
			case type_data::tk_char:
				return data->char_value;
			case type_data::tk_boolean:
				return (data->boolean_value) ? L'1' : L'0';
			case type_data::tk_array:
				return L'\0';
			default:
				assert(false);
				return L'\0';
		}
	}
}

bool value::as_boolean() const
{
	if(data == NULL)
		return false;
	else
	{
		switch(data->type->get_kind())
		{
			case type_data::tk_real:
				return data->real_value != 0.0L;
			case type_data::tk_char:
				return data->char_value != L'\0';
			case type_data::tk_boolean:
				return data->boolean_value;
			case type_data::tk_array:
				return data->array_value.size() != 0;
			default:
				assert(false);
				return false;
		}
	}
}

std::wstring value::as_string() const
{
	if(data == NULL)
		return L"(VOID)";

	else
	{
		switch(data->type->get_kind())
		{
			case type_data::tk_real:
				{
					// Windows printf expects a double. Zig's long double has a different ABI.
					// C++14 to_wstring uses %f and sizes the output for large values.
					return std::to_wstring(static_cast<double>(data->real_value));
				}

			case type_data::tk_char:
				{
					std::wstring result;
					result += data->char_value;
					return result;
				}

			case type_data::tk_boolean:
				return (data->boolean_value) ? L"true" : L"false";

			case type_data::tk_array:
				{
					if(data->type->get_element()->get_kind() == type_data::tk_char)
					{
						std::wstring result;
						for(unsigned i = 0; i < data->array_value.size(); ++i)
							result += data->array_value[i].as_char();
						return result;
					}
					else
					{
						std::wstring result = L"[";
						for(unsigned i = 0; i < data->array_value.size(); ++i)
						{
							result += data->array_value[i].as_string();
							if(i != data->array_value.size() - 1)
								result += L",";
						}
						result += L"]";
						return result;
					}
				}
			default:
				assert(false);
				return L"(INTERNAL-ERROR)";
		}
	}
}

unsigned value::length_as_array() const
{
	assert(data != NULL && data->type->get_kind() == type_data::tk_array);
	return data->array_value.size();
}

value const & value::index_as_array(unsigned i) const
{
	assert(data != NULL && data->type->get_kind() == type_data::tk_array);
	assert(i < data->array_value.length);
	return data->array_value[i];
}

value & value::index_as_array(unsigned i)
{
	assert(data != NULL && data->type->get_kind() == type_data::tk_array);
	assert(i < data->array_value.length);
	return data->array_value[i];
}

type_data * value::get_type() const
{
	assert(data != NULL);
	return data->type;
}

void value::overwrite(value const & source)
{
	assert(data != NULL);
	if(data == source.data)return;

	release();
	* data = * source.data;
	data->ref_count = 2;

//	* data = * source.data;
//	++(data->ref_count);
}

/* script_type_manager */

script_type_manager::script_type_manager()
{
	real_type = & * types.insert(types.end(), type_data(type_data::tk_real));
	char_type = & * types.insert(types.end(), type_data(type_data::tk_char));
	boolean_type = & * types.insert(types.end(), type_data(type_data::tk_boolean));
	string_type = & * types.insert(types.end(), type_data(type_data::tk_array, char_type));
}

type_data * script_type_manager::get_array_type(type_data * element)
{
	// Compilers and machines share stable type identities, never a list traversal.
	std::lock_guard<std::mutex> guard(arrayTypesLock_);
	for(std::list < type_data >::iterator i = types.begin(); i != types.end(); ++i)
	{
		if(i->get_kind() == type_data::tk_array && i->get_element() == element)
		{
			return & * i;
		}
	}
	return & * types.insert(types.end(), type_data(type_data::tk_array, element));
}

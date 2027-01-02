#include "ScriptOperations.hpp"
#include "IntegerConversion.hpp"
#include <cassert>
#include <cmath>

#ifdef _MSC_VER
namespace std {
	using ::powl;
	using ::floorl;
	using ::ceill;
	using ::fabsl;
}
#endif

using namespace gstd;

long double fmodl2(long double i, long double j)
{
	if(j < 0)
	{
		//return (i < 0) ? -(-i % -j) : (i % -j) + j;
		return (i < 0) ? -fmodl(-i, -j) : fmodl(i, -j) + j;
	}
	else
	{
		//return (i < 0) ? -(-i % j) + j : i % j;
		return (i < 0) ? -fmodl(-i, j) + j : fmodl(i, j);
	}
}

/* operations */

value add(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);
	if(argv[0].get_type()->get_kind() == type_data::tk_array)
	{
		if(argv[0].get_type() != argv[1].get_type())
		{
			machine->type_mismatch(argv[0].get_type(), argv[1].get_type());
			return value();
		}
		if(argv[0].length_as_array() != argv[1].length_as_array())
		{
			std::wstring error;
			error += L"array length mismatch\r\n";
			error += L"(長さが一致しません)";
			machine->raise_error(error);
			return value();
		}
		value result;
		for(unsigned i = 0; i < argv[1].length_as_array(); ++i)
		{
			value v[2];
			v[0] = argv[0].index_as_array(i);
			v[1] = argv[1].index_as_array(i);
			result.append(argv[1].get_type(), add(machine, 2, v));
		}
		return result;
	}
	else
		return value(machine->get_engine()->get_real_type(), argv[0].as_real() + argv[1].as_real());
}

value subtract(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);
	if(argv[0].get_type()->get_kind() == type_data::tk_array)
	{
		if(argv[0].get_type() != argv[1].get_type())
		{
			machine->type_mismatch(argv[0].get_type(), argv[1].get_type());
			return value();
		}
		if(argv[0].length_as_array() != argv[1].length_as_array())
		{
			std::wstring error;
			error += L"array length mismatch\r\n";
			error += L"(長さが一致しません)";
			machine->raise_error(error);
			return value();
		}
		value result;
		for(unsigned i = 0; i < argv[1].length_as_array(); ++i)
		{
			value v[2];
			v[0] = argv[0].index_as_array(i);
			v[1] = argv[1].index_as_array(i);
			result.append(argv[1].get_type(), subtract(machine, 2, v));
		}
		return result;
	}
	else
		return value(machine->get_engine()->get_real_type(), argv[0].as_real() - argv[1].as_real());
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value multiply(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), argv[0].as_real() * argv[1].as_real());
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value divide(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), argv[0].as_real() / argv[1].as_real());
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value remainder(script_machine * machine, int argc, value const * argv)
{
	long double x = argv[0].as_real();
	long double y = argv[1].as_real();
	return value(machine->get_engine()->get_real_type(), fmodl2(x, y));
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value modc(script_machine * machine, int argc, value const * argv)
{
	long double x = argv[0].as_real();
	long double y = argv[1].as_real();
	return value(machine->get_engine()->get_real_type(), fmodl(x, y));
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value negative(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), -argv[0].as_real());
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value power(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), std::powl(argv[0].as_real(), argv[1].as_real()));
}

#ifdef __BORLANDC__
#pragma argsused
#endif
enum class ValueOrder { Less = -1, Equal = 0, Greater = 1, TypeMismatch };

template<class T>
static ValueOrder CompareScalar(T a, T b)
{
	// Preserve the VM's comparison order, including unordered real operands.
	return a == b ? ValueOrder::Equal : a < b ? ValueOrder::Less : ValueOrder::Greater;
}

static ValueOrder CompareValues(const value& a, const value& b)
{
	if(!a.has_data() || !b.has_data() || a.get_type() != b.get_type())
		return ValueOrder::TypeMismatch;

	switch(a.get_type()->get_kind())
	{
	case type_data::tk_real:
		return CompareScalar(a.as_real(), b.as_real());
	case type_data::tk_char:
		return CompareScalar(a.as_char(), b.as_char());
	case type_data::tk_boolean:
		return CompareScalar(a.as_boolean(), b.as_boolean());
	case type_data::tk_array:
		{
			const unsigned left = a.length_as_array();
			const unsigned right = b.length_as_array();
			for(unsigned i = 0; i < left && i < right; ++i)
			{
				const auto order = CompareValues(a.index_as_array(i), b.index_as_array(i));
				if(order != ValueOrder::Equal)return order;
			}
			return CompareScalar(left, right);
		}
	default:
		return ValueOrder::TypeMismatch;
	}
}

value compare(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);
	const auto order = CompareValues(argv[0], argv[1]);
	if(order == ValueOrder::TypeMismatch)
	{
		machine->raise_error(L"Variables of different types are being compared\r\n(型が違う値同士を比較しようとしました)");
		return value();
	}
	return value(machine->get_engine()->get_real_type(), static_cast<long double>(order));
}

value predecessor(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 1);
	assert(argv[0].has_data());
	switch(argv[0].get_type()->get_kind())
	{
		case type_data::tk_real:
			return value(argv[0].get_type(), argv[0].as_real() - 1);

		case type_data::tk_char:
			{
				wchar_t c = argv[0].as_char();
				--c;
				return value(argv[0].get_type(), c);
			}
		case type_data::tk_boolean:
			return value(argv[0].get_type(), false);
		default:
			{
				std::wstring error;
				error += L"This variables does not allow predecessor\r\n";
				error += L"(この型の値にpredecessorは使えません)";
				machine->raise_error(error);
				return value();
			}
	}
}

value successor(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 1);
	assert(argv[0].has_data());
	switch(argv[0].get_type()->get_kind())
	{
		case type_data::tk_real:
			return value(argv[0].get_type(), argv[0].as_real() + 1);

		case type_data::tk_char:
			{
				wchar_t c = argv[0].as_char();
				++c;
				return value(argv[0].get_type(), c);
			}
		case type_data::tk_boolean:
			return value(argv[0].get_type(), true);
		default:
			{
				std::wstring error;
				error += L"This variables does not allow successor\r\n";
				error += L"(この型の値にsuccessorは使えません)";
				machine->raise_error(error);
				return value();
			}
	}
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value true_(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_boolean_type(), true);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value false_(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_boolean_type(), false);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value not_(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_boolean_type(), !argv[0].as_boolean());
}

value length(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 1);
	return value(machine->get_engine()->get_real_type(), static_cast < long double > (argv[0].length_as_array()));
}

value index(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);

	if(argv[0].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array index operation.\r\n";
		error += L"(配列以外にindexを使いました)";
		machine->raise_error(error);
		return value();
	}

	const long double raw_index = argv[1].as_real();
	int index;

	if(!gstd::TryInt32(raw_index, index) || raw_index != index)
	{
		std::wstring error;
		error += L"Array index access does not allow to period.\r\n";
		error += L"(小数点以下があります)";
		machine->raise_error(error);
		return value();
	}

	if(index < 0 || index >= argv[0].length_as_array())
	{
		std::wstring error;
		error += L"Array index out of bounds.\r\n";
		error += L"(配列のサイズを超えています)";
		machine->raise_error(error);
		return value();
	}

	value const & result = argv[0].index_as_array(index);
	return result;
}

value index_writable(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);

	if(argv[0].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array index operation.\r\n";
		error += L"(配列以外にindex!を使いました)";
		machine->raise_error(error);
		return value();
	}

	const long double raw_index = argv[1].as_real();
	int index;

	if(!gstd::TryInt32(raw_index, index) || raw_index != index)
	{
		std::wstring error;
		error += L"Array index access does not allow to period.\r\n";
		error += L"(小数点以下があります)";
		machine->raise_error(error);
		return value();
	}

	if(index < 0 || index >= argv[0].length_as_array())
	{
		std::wstring error;
		error += L"Array index out of bounds.\r\n";
		error += L"(配列のサイズを超えています)";
		machine->raise_error(error);
		return value();
	}

	value const & result = argv[0].index_as_array(index);
	result.unique();
	return result;
}

value slice(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 3);

	if(argv[0].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array slice operation.\r\n";
		error += L"(配列以外にindexを使いました)";
		machine->raise_error(error);
		return value();
	}

	const long double raw_index_1 = argv[1].as_real();
	int index_1;

	if(!gstd::TryInt32(raw_index_1, index_1) || raw_index_1 != index_1)
	{
		std::wstring error;
		error += L"Array slicing does not allow to period.\r\n";
		error += L"(開始位置に小数点以下があります)";
		machine->raise_error(error);
		return value();
	}

	const long double raw_index_2 = argv[2].as_real();
	int index_2;

	if(!gstd::TryInt32(raw_index_2, index_2) || raw_index_2 != index_2)
	{
		std::wstring error;
		error += L"Array slicing does not allow to period.\r\n";
		error += L"(終端位置に小数点以下があります)";
		machine->raise_error(error);
		return value();
	}

	if(index_1 < 0 || index_1 > index_2 || index_2 > argv[0].length_as_array())
	{
		std::wstring error;
		error += L"Array index out of bounds.\r\n";
		error += L"(配列のサイズを超えています)";
		machine->raise_error(error);
		return value();
	}

	value result(argv[0].get_type(), std::wstring());

	for(int i = index_1; i < index_2; ++i)
	{
		result.append(result.get_type(), argv[0].index_as_array(i));
	}

	return result;
}

value erase(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);

	if(argv[0].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array erase operation.\r\n";
		error += L"(配列以外にeraseを使いました)";
		machine->raise_error(error);
		return value();
	}

	const long double raw_index_1 = argv[1].as_real();
	int index_1;
	const unsigned length = argv[0].length_as_array();

	if(!gstd::TryInt32(raw_index_1, index_1) || raw_index_1 != index_1)
	{
		std::wstring error;
		error += L"Array erasing does not allow to period.\r\n";
		error += L"(削除位置に小数点以下があります)";
		machine->raise_error(error);
		return value();
	}

	if(index_1 < 0 || index_1 >= argv[0].length_as_array())
	{
		std::wstring error;
		error += L"Array index out of bounds.\r\n";
		error += L"(配列のサイズを超えています)";
		machine->raise_error(error);
		return value();
	}

	value result(argv[0].get_type(), std::wstring());

	for(int i = 0; i < index_1; ++i)
	{
		result.append(result.get_type(), argv[0].index_as_array(i));
	}
	for(unsigned i = static_cast<unsigned>(index_1) + 1; i < length; ++i)
	{
		result.append(result.get_type(), argv[0].index_as_array(i));
	}
	return result;
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value append(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);

	if(argv[0].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array append operation.\r\n";
		error += L"(配列以外にappendを使いました)";
		machine->raise_error(error);
		return value();
	}

	if(argv[0].length_as_array() > 0 && argv[0].get_type()->get_element() != argv[1].get_type())
	{
		machine->type_mismatch(argv[0].get_type()->get_element(), argv[1].get_type(), argv[0].length_as_array() + 1);
		return value();
	}

	value result = argv[0];
	result.append(machine->get_engine()->get_array_type(argv[1].get_type()), argv[1]);
	return result;
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value concatenate(script_machine * machine, int argc, value const * argv)
{
	assert(argc == 2);

	if(argv[0].get_type()->get_kind() != type_data::tk_array || argv[1].get_type()->get_kind() != type_data::tk_array)
	{
		std::wstring error;
		error += L"This variables does not allow to array concatenate operation.\r\n";
		error += L"(配列以外にconcatenateを使いました)";
		machine->raise_error(error);
		return value();
	}

	if(argv[0].length_as_array() > 0 && argv[1].length_as_array() > 0 && argv[0].get_type() != argv[1].get_type())
	{
		machine->type_mismatch(argv[0].get_type(), argv[1].get_type());
		return value();
	}

	value result = argv[0];
	result.concatenate(argv[1]);
	return result;
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value round(script_machine * machine, int argc, value const * argv)
{
	long double r = std::floorl(argv[0].as_real() + 0.5);
	return value(machine->get_engine()->get_real_type(), r);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value truncate(script_machine * machine, int argc, value const * argv)
{
	long double r = argv[0].as_real();
	r = (r > 0) ? std::floorl(r) : std::ceill(r);
	return value(machine->get_engine()->get_real_type(), r);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value ceil(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), std::ceill(argv[0].as_real()));
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value floor(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), std::floorl(argv[0].as_real()));
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value absolute(script_machine * machine, int argc, value const * argv)
{
	long double r = std::fabsl(argv[0].as_real());
	return value(machine->get_engine()->get_real_type(), r);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
static constexpr long double piValue = (long double) 3.14159265358979323846;

value pi(script_machine * machine, int argc, value const * argv)
{
	return value(machine->get_engine()->get_real_type(), piValue);
}

#ifdef __BORLANDC__
#pragma argsused
#endif
value assert_(script_machine * machine, int argc, value const * argv)
{
  assert(argc == 2);
  if(!argv[0].as_boolean()){
    machine->raise_error(argv[1].as_string());
  }
  return value();
}

namespace script_detail {
value fold_scalar(script_engine& engine, callback op, const value* args, int count)
{
	auto real = [&](long double x) { return value(engine.get_real_type(), x); };
	if(count == 0)
	{
		if(op == true_ || op == false_) return value(engine.get_boolean_type(), op == true_);
		if(op == pi) return real(piValue);
		return value();
	}

	if(count == 1)
	{
		if(op == not_) return value(engine.get_boolean_type(), !args[0].as_boolean());
		if(op == negative) return real(-args[0].as_real());
		if(op == absolute) return real(std::fabsl(args[0].as_real()));
		return value();
	}
	if(count != 2) return value();
	if(op == compare)
	{
		const auto order = CompareValues(args[0], args[1]);
		if(order == ValueOrder::TypeMismatch) return value();
		return real(static_cast<long double>(order));
	}
	const long double x = args[0].as_real();
	const long double y = args[1].as_real();
	if(op == add) return real(x + y);
	if(op == subtract) return real(x - y);
	if(op == multiply) return real(x * y);
	if(op == divide) return real(x / y);
	if(op == static_cast<callback>(remainder)) return real(fmodl2(x, y));
	if(op == power) return real(std::powl(x, y));
	return value();
}

function const operations[] = {
	{"true", true_, 0},
	{"false", false_, 0},
	{"pi", pi, 0},
	{"length", length, 1},
	{"not", not_, 1},
	{"negative", negative, 1},
	{"predecessor", predecessor, 1},
	{"successor", successor, 1},
	{"round", round, 1},
	{"trunc", truncate, 1},
	{"truncate", truncate, 1},
	{"ceil", ceil, 1},
	{"floor", floor, 1},
	{"absolute", absolute, 1},
	{"add", add, 2},
	{"subtract", subtract, 2},
	{"multiply", multiply, 2},
	{"divide", divide, 2},
	{"remainder", remainder, 2},
	{"modc", modc, 2},
	{"power", power, 2},
	{"index_", index, 2},
	{"index!", index_writable, 2},
	{"slice", slice, 3},
	{"erase", erase, 2},
	{"append", append, 2},
	{"concatenate", concatenate, 2},
	{"compare", compare, 2},
  {"assert", assert_, 2}
};
const size_t operationCount = sizeof(operations) / sizeof(operations[0]);
} // namespace script_detail

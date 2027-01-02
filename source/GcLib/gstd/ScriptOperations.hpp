#pragma once

#include "Script.hpp"

namespace script_detail {
	extern const gstd::function operations[];
	extern const size_t operationCount;

	// Constant expressions never invoke a VM callback. An empty result
	// indicates an unsupported operation or incompatible scalar types.
	gstd::value fold_scalar(gstd::script_engine& engine, gstd::callback op, const gstd::value* args, int count);

	// The migration ledger reads this allowlist. Never register another
	// callback: the compiler emits the original block, including its arity.
	enum class AliasKind { Function, Constant };
	struct BuiltinAlias {
		gstd::BuiltinTable table;
		AliasKind kind;
		const char* original;
		const char* space;
		const char* member;
	};
	constexpr BuiltinAlias aliases[] = {
		{gstd::BuiltinTable::Client, AliasKind::Function, "sin", "Math", "Sin"},
		{gstd::BuiltinTable::Client, AliasKind::Function, "cos", "Math", "Cos"},
		{gstd::BuiltinTable::Operations, AliasKind::Constant, "pi", "Math", "Pi"},
		{gstd::BuiltinTable::Stage, AliasKind::Function, "CreateShotA1", "Shot", "CreateA1"},
		{gstd::BuiltinTable::Stage, AliasKind::Function, "CreateItemA1", "Item", "CreateA1"},
		{gstd::BuiltinTable::Stage, AliasKind::Constant, "ITEM_POINT", "Item", "Point"},
		{gstd::BuiltinTable::Player, AliasKind::Function, "GetSpellManageObject", "Player", "GetSpellManageObject"},
	};
}

#include "expression/symbols.h"

#include <unordered_map>

const std::unordered_map<std::string, g3d::SymbolInfo> binaryTable {
	// NAME          LBP, LBPSUB
	{ g3d::SYM_ADD, { 20, 0 }},
	{ g3d::SYM_SUB, { 20, 0 }},
	{ g3d::SYM_MUL, { 30, 0 }},
	{ g3d::SYM_DIV, { 30, 0 }},
	{ g3d::SYM_MOD, { 30, 0 }},
	{ g3d::SYM_POW, { 40, 1 }},
	{ g3d::SYM_GT,  { 10, 0 }},
	{ g3d::SYM_LT,  { 10, 0 }},
	{ g3d::SYM_EQ,  { 10, 0 }}
};

const std::unordered_map<std::string, g3d::SymbolInfo> unaryTable {
	// NAME           LBP, LBPSUB
	{ g3d::SYM_SIN, { 110, 1 }},
	{ g3d::SYM_COS, { 110, 1 }},
	{ g3d::SYM_TAN, { 110, 1 }},
	{ g3d::SYM_EXP, { 110, 1 }},
	{ g3d::SYM_LOG, { 110, 1 }},
	{ g3d::SYM_ABS, { 110, 1 }}
};

namespace g3d {
const SymbolInfo& binarySymbolInfo(const std::string& s) {
	if (!binaryTable.contains(s)) {
		throw std::runtime_error(std::format(
			"Symbol \"{}\" cannot be used as a binary operator.", s
		));
	}

	return binaryTable.at(s);
}

const SymbolInfo& unarySymbolInfo(const std::string& s) {
	if (!unaryTable.contains(s)) {
		throw std::runtime_error(std::format(
			"Symbol \"{}\" cannot be used as a unary operator.", s
		));
	}

	return unaryTable.at(s);
}
}

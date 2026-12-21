#pragma once

#include <string>

namespace g3d {
constexpr char DEC_POINT2 = '.';
constexpr char IMAGINARY_UNIT = 'i';

enum class BinaryOperator {
	add,
	sub,
	mul,
	div,
	mod,
	pow,
	gt,
	lt,
	eq
};

enum class UnaryOperator {
	neg,
	pos,
	sin,
	cos,
	tan,
	exp,
	log,
	abs
};

constexpr std::string SYM_LPAREN { "(" };
constexpr std::string SYM_RPAREN { ")" };
constexpr std::string SYM_ADD { "+" };
constexpr std::string SYM_SUB { "-" };
constexpr std::string SYM_MUL { "*" };
constexpr std::string SYM_DIV { "/" };
constexpr std::string SYM_MOD { "%" };
constexpr std::string SYM_POW { "^" };
constexpr std::string SYM_GT  { ">" };
constexpr std::string SYM_LT  { "<" };
constexpr std::string SYM_EQ  { "=" };

constexpr std::string SYM_SIN { "sin" };
constexpr std::string SYM_COS { "cos" };
constexpr std::string SYM_TAN { "tan" };
constexpr std::string SYM_EXP { "exp" };
constexpr std::string SYM_LOG { "log" };
constexpr std::string SYM_ABS { "abs" };
}

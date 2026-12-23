#pragma once

#include "expression/symbols.h"
#include "expression/types.h"

#include <variant>

namespace g3d {
struct EndToken {};

enum class LiteralType {
	real,
	imag
};

struct LiteralToken {
	real value;
	LiteralType type;
};

struct SymbolToken {
	std::string s;
};

struct VariableToken {
	char c;
};

using Token = std::variant<EndToken, LiteralToken, SymbolToken, VariableToken>;

struct ParseIntResult {
	unsigned int val = 0;
	unsigned int digits = 0;
};

class Tokenizer {
private:
	std::string _expression;
	size_t _position = 0;
	bool _atEnd = false;

public:
	bool parseImaginary;

	Tokenizer(
		const std::string& expression,
		bool parseImaginary = false
	)
	: _expression { expression },
	  parseImaginary { parseImaginary }
	{}

	bool atEnd() const;
	char peek() const;

	void advance();
	char nextChar();

	ParseIntResult parseInt();
	float parseFloat();
	LiteralToken parseLiteral();

	std::string parseAlphaString();
	Token nextToken();
};

struct FormattingTokenVisitor {
	std::string operator()(const EndToken& t);
	std::string operator()(const LiteralToken& t);
	std::string operator()(const SymbolToken& t);
	std::string operator()(const VariableToken& t);
};

std::string stringFromToken(const Token& t);

void tokenizerTest(const std::string& expression, bool parseImaginary=false);
}

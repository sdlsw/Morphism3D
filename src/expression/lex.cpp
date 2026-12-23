#include "expression/lex.h"

#include <cctype>
#include <format>
#include <iostream>

// Converts a character representing a single decimal digit to a number.
// Only valid if the character is actually a digit, check with std::isdigit
// beforehand.
static unsigned int toDigit(char c) {
	return static_cast<unsigned int>(c - '0');
}

namespace g3d {
bool Tokenizer::atEnd() const {
	return _position >= _expression.size();
}

char Tokenizer::peek() const {
	return _expression[_position];
}

void Tokenizer::advance() {
	_position++;
}

char Tokenizer::nextChar() {
	char c = peek();
	advance();
	return c;
}

ParseIntResult Tokenizer::parseInt() {
	ParseIntResult result;
	while (!atEnd() && std::isdigit(peek())) {
		result.val *= 10;
		result.val += toDigit(nextChar());
		result.digits++;
	}
	return result;
}

float Tokenizer::parseFloat() {
	// We expect to be on an int already, so parse it
	float whole = static_cast<float>(parseInt().val);

	// If no decimal point, just return whole number
	if (atEnd() || peek() != DEC_POINT2) {
		return whole;
	}

	// Found dec point, so grab fractional part
	advance();
	if (atEnd()) {
		throw std::runtime_error("Unexpected end of expression while parsing float literal");
	}

	if (!std::isdigit(peek())) {
		throw std::runtime_error("Non-digit character after decimal point");
	}

	auto fracResult = parseInt();
	float frac = fracResult.val * std::pow(10.0f, -static_cast<float>(fracResult.digits));

	return whole + frac;
}

LiteralToken Tokenizer::parseLiteral() {
	char c = peek();
	// obvious weird value just in case the value isn't initialized somehow
	float value = 0.123412341234;
	LiteralType type = LiteralType::real;

	if (std::isdigit(c)) {
		value = parseFloat();
	} else if (parseImaginary && c == IMAGINARY_UNIT) {
		value = 1;
	} else {
		throw std::runtime_error("Attempt to parseLiteral() on something that isn't a literal");
	}

	if (!atEnd() && parseImaginary && peek() == IMAGINARY_UNIT) {
		type = LiteralType::imag;
		advance();
	}

	return { value, type };
}

std::string Tokenizer::parseAlphaString() {
	std::string s;
	while (!atEnd() && std::isalpha(peek())) {
		s.push_back(nextChar());
	}
	return s;
}

Token Tokenizer::nextToken() {
	// skip whitespace
	while (!atEnd() && peek() == ' ') advance();

	if (atEnd()) return EndToken();

	char c = peek();

	if (std::isdigit(c) || (parseImaginary && c == IMAGINARY_UNIT)) {
		return parseLiteral();
	}

	std::string s;

	if (std::isalpha(c)) {
		s = parseAlphaString();

		if (s.size() == 1) {
			return VariableToken(s[0]);
		}
	} else {
		// If a symbol is not alphabetic, just pull the one character.
		s.push_back(nextChar());
	}

	return SymbolToken(std::move(s));
}

std::string FormattingTokenVisitor::operator()(const EndToken& t) {
	return "END";
}

std::string FormattingTokenVisitor::operator()(const LiteralToken& t) {
	auto s = std::format("LITERAL:{}", t.value);
	if (t.type == LiteralType::imag) s.push_back(IMAGINARY_UNIT);
	return s;
}

std::string FormattingTokenVisitor::operator()(const SymbolToken& t) {
	return std::format("SYMBOL:{}", t.s);
}

std::string FormattingTokenVisitor::operator()(const VariableToken& t) {
	return std::format("VAR:{}", t.c);
}

std::string stringFromToken(const Token& t) {
	return std::visit(FormattingTokenVisitor(), t);
}

void tokenizerTest(const std::string& expression, bool parseImaginary) {
	Tokenizer t { expression, parseImaginary };

	std::cout << "Lexer test: " << expression << std::endl;
	try {
		while (!t.atEnd()) {
			auto tok = t.nextToken();
			std::cout << stringFromToken(tok) << std::endl;
		}
	} catch (const std::exception& e) {
		std::cerr << "Tokenize failure. Reason:" << std::endl;
		std::cerr << e.what() << std::endl;
	}
}
}

#include "expression/parse.h"

#include <iostream>

static g3d::ParserSymbolRegistry makeDefaultRegistry() {
	g3d::ParserSymbolRegistry reg;

	reg.registerBinary<g3d::BinaryOperator::add>();
	reg.registerBinary<g3d::BinaryOperator::sub>();
	reg.registerBinary<g3d::BinaryOperator::mul>();
	reg.registerBinary<g3d::BinaryOperator::div>();
	reg.registerBinary<g3d::BinaryOperator::mod>();
	reg.registerBinary<g3d::BinaryOperator::pow>();
	reg.registerBinary<g3d::BinaryOperator::gt>();
	reg.registerBinary<g3d::BinaryOperator::lt>();
	reg.registerBinary<g3d::BinaryOperator::eq>();

	reg.registerUnary<g3d::UnaryOperator::pos>();
	reg.registerUnary<g3d::UnaryOperator::neg>();
	reg.registerUnary<g3d::UnaryOperator::sin>();
	reg.registerUnary<g3d::UnaryOperator::cos>();
	reg.registerUnary<g3d::UnaryOperator::tan>();
	reg.registerUnary<g3d::UnaryOperator::exp>();
	reg.registerUnary<g3d::UnaryOperator::log>();
	reg.registerUnary<g3d::UnaryOperator::abs>();

	return reg;
}

static const g3d::ParserSymbolRegistry __defaultRegistry = makeDefaultRegistry();

namespace g3d {
const ParserSymbolRegistry& getDefaultSymbolRegistry() {
	return __defaultRegistry;
}

bool ParserSymbolRegistry::hasBinary(const std::string& s) const {
	return _binary.contains(s);
}

bool ParserSymbolRegistry::hasUnary(const std::string& s) const {
	return _unary.contains(s);
}

const auto& ParserSymbolRegistry::binary(const std::string& s) const {
	if (hasBinary(s)) return *_binary.at(s);

	throw std::runtime_error(std::format(
		"Symbol \"{}\" cannot be used as a binary operator.", s
	));
}

const auto& ParserSymbolRegistry::unary(const std::string& s) const {
	if (hasUnary(s)) return *_unary.at(s);

	throw std::runtime_error(std::format(
		"Symbol \"{}\" cannot be used as a unary operator.", s
	));
}

unsigned int LbpTokenVisitor::operator()(const SymbolToken& t) {
	// Need these to have 0 LBP so they stop expression parsing
	if (t.s == SYM_LPAREN || t.s == SYM_RPAREN) return 0;

	if (_registry->hasBinary(t.s)) {
		return _registry->binary(t.s).lbp().val;
	} else {
		return _registry->unary(t.s).lbp().val;
	}
}

unsigned int getTokenLbp(const ParserSymbolRegistry& r, const Token& t) {
	return std::visit(LbpTokenVisitor(r), t);
}

std::unique_ptr<ParseNode> NudTokenVisitor::operator()(const EndToken& t) {
	throw std::runtime_error("Unexpected end of expression");
}

std::unique_ptr<ParseNode> NudTokenVisitor::operator()(const LiteralToken& t) {
	return makeUniqueParseNode<LiteralParseNode>(t);
}

std::unique_ptr<ParseNode> NudTokenVisitor::operator()(const VariableToken& t) {
	return makeUniqueParseNode<VariableParseNode>(t);
}

std::unique_ptr<ParseNode> NudTokenVisitor::operator()(const SymbolToken& t) {
	if (t.s == SYM_LPAREN) {
		auto node = _parser->expression();
		_parser->expectSymbol(SYM_RPAREN);
		return node;
	}

	const auto& factory = _parser->registry().unary(t.s);
	const auto& lbp = factory.lbp();
	return factory.make(_parser->expression(lbp.val - lbp.sub));
}

void LedTokenVisitor::throwUnimplemented(const Token& t) {
	throw std::runtime_error(std::format(
		"Token \"{}\" does not support left denotation",
		stringFromToken(t)
	));
}

std::unique_ptr<ParseNode> LedTokenVisitor::operator()(const SymbolToken& t) {
	const auto& factory = _parser->registry().binary(t.s);
	const auto& lbp = factory.lbp();
	return factory.make(
		std::move(_node),
		_parser->expression(lbp.val - lbp.sub)
	);
}

void Parser::nextToken() {
	_prev = _tokenizer.nextToken();
	_prev.swap(_cur);
}

std::unique_ptr<ParseNode> Parser::expression(unsigned int rbp) {
	nextToken();
	auto left = std::visit(NudTokenVisitor(*this), _prev);
	while (rbp < getTokenLbp(*_symbolRegistry, _cur)) {
		nextToken();
		left = std::visit(LedTokenVisitor(*this, std::move(left)), _prev);
	}

	return left;
}

void Parser::expectSymbol(const std::string& s) {
	const auto* curSym = std::get_if<SymbolToken>(&_cur);
	if (!curSym || s != curSym->s) {
		throw std::runtime_error(std::format("Expected symbol \"{}\"", s));
	}
	nextToken();
}

std::unique_ptr<ParseNode> Parser::parse() {
	_cur = _tokenizer.nextToken();
	return expression();
}

std::string FormattingParseNodeVisitor::operator()(const VariableParseNode& n) {
	return std::format("(VAR {})", n.token.c);
}

std::string FormattingParseNodeVisitor::operator()(const LiteralParseNode& n) {
	return std::format(
		"(LITERAL {}{})",
		n.token.value,
		(n.token.type == LiteralType::imag) ? "i" : ""
	);
}

std::string stringFromParseNode(const ParseNode& n) {
	return std::visit(FormattingParseNodeVisitor(), n);
}

void parserTest(const std::string& expression) {
	Parser p { expression };
	std::cout << "Parser test: " << expression << std::endl;
	try {
		auto node = p.parse();
		std::cout << stringFromParseNode(*node) << std::endl;
	} catch (const std::exception& e) {
		std::cerr << "Parse failure. Reason:" << std::endl;
		std::cerr << e.what() << std::endl;
	}
}
}

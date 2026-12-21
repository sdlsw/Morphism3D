#pragma once

#include "expression/lex.h"

#include <memory>
#include <unordered_map>

namespace g3d {
template<BinaryOperator O>
struct BinarySymbolInfo {
	static constexpr unsigned int s {};
	static constexpr unsigned int lbp = 0;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::add> {
	static constexpr std::string s { SYM_ADD };
	static constexpr unsigned int lbp = 20;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::sub> {
	static constexpr std::string s { SYM_SUB };
	static constexpr unsigned int lbp = 20;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::mul> {
	static constexpr std::string s { SYM_MUL };
	static constexpr unsigned int lbp = 30;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::div> {
	static constexpr std::string s { SYM_DIV };
	static constexpr unsigned int lbp = 30;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::mod> {
	static constexpr std::string s { SYM_MOD };
	static constexpr unsigned int lbp = 30;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::pow> {
	static constexpr std::string s { SYM_POW };
	static constexpr unsigned int lbp = 40;
	static constexpr unsigned int lbpSub = 1;
};

template<>
struct BinarySymbolInfo<BinaryOperator::gt> {
	static constexpr std::string s { SYM_GT };
	static constexpr unsigned int lbp = 10;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::lt> {
	static constexpr std::string s { SYM_LT };
	static constexpr unsigned int lbp = 10;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct BinarySymbolInfo<BinaryOperator::eq> {
	static constexpr std::string s { SYM_EQ };
	static constexpr unsigned int lbp = 10;
	static constexpr unsigned int lbpSub = 0;
};

template<UnaryOperator O>
struct UnarySymbolInfo {
	static constexpr std::string s {};
	static constexpr unsigned int lbp = 0;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::pos> {
	static constexpr std::string s { SYM_ADD };
	static constexpr unsigned int lbp = 100;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::neg> {
	static constexpr std::string s { SYM_SUB };
	static constexpr unsigned int lbp = 100;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::sin> {
	static constexpr std::string s { SYM_SIN };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::cos> {
	static constexpr std::string s { SYM_COS };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::tan> {
	static constexpr std::string s { SYM_TAN };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::exp> {
	static constexpr std::string s { SYM_EXP };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::log> {
	static constexpr std::string s { SYM_LOG };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

template<>
struct UnarySymbolInfo<UnaryOperator::abs> {
	static constexpr std::string s { SYM_ABS };
	static constexpr unsigned int lbp = 110;
	static constexpr unsigned int lbpSub = 0;
};

struct Lbp {
	unsigned int val = 0;
	unsigned int sub = 0;
};

struct LiteralParseNode {
	LiteralToken token;
};

struct VariableParseNode {
	VariableToken token;
};

template<BinaryOperator O> struct BinaryOperatorParseNode;
template<UnaryOperator O> struct UnaryOperatorParseNode;

using ParseNode = std::variant<
	LiteralParseNode,
	VariableParseNode,
	BinaryOperatorParseNode<BinaryOperator::add>,
	BinaryOperatorParseNode<BinaryOperator::sub>,
	BinaryOperatorParseNode<BinaryOperator::mul>,
	BinaryOperatorParseNode<BinaryOperator::div>,
	BinaryOperatorParseNode<BinaryOperator::mod>,
	BinaryOperatorParseNode<BinaryOperator::pow>,
	BinaryOperatorParseNode<BinaryOperator::gt>,
	BinaryOperatorParseNode<BinaryOperator::lt>,
	BinaryOperatorParseNode<BinaryOperator::eq>,
	UnaryOperatorParseNode<UnaryOperator::neg>,
	UnaryOperatorParseNode<UnaryOperator::pos>,
	UnaryOperatorParseNode<UnaryOperator::sin>,
	UnaryOperatorParseNode<UnaryOperator::cos>,
	UnaryOperatorParseNode<UnaryOperator::tan>,
	UnaryOperatorParseNode<UnaryOperator::exp>,
	UnaryOperatorParseNode<UnaryOperator::log>,
	UnaryOperatorParseNode<UnaryOperator::abs>
>;

template<BinaryOperator O>
struct BinaryOperatorParseNode {
	std::unique_ptr<ParseNode> left;
	std::unique_ptr<ParseNode> right;
};

template<UnaryOperator O>
struct UnaryOperatorParseNode {
	std::unique_ptr<ParseNode> child;
};

template<typename T, typename... Args>
std::unique_ptr<ParseNode> makeUniqueParseNode(Args&&... args) {
	return std::make_unique<ParseNode>(T(std::forward<Args>(args)...));
}

namespace expression::detail {
	// This nasty construction is required to convert from the one symbol
	// token type to one of many type-safe operator nodes.
	template<typename... Args>
	class AbstractNodeFactory {
	private:
		Lbp _lbp;
	public:
		AbstractNodeFactory(const Lbp& l) : _lbp { l } {}

		const auto& lbp() const { return _lbp; }
		virtual std::unique_ptr<ParseNode> make(Args&&... args) const = 0;
	};

	template<typename T, typename... Args>
	class NodeFactory : public AbstractNodeFactory<Args...> {
	public:
		using AbstractNodeFactory<Args...>::AbstractNodeFactory;

		std::unique_ptr<ParseNode> make(Args&&... args) const override {
			return makeUniqueParseNode<T>(std::forward<Args>(args)...);
		}
	};
}

class ParserSymbolRegistry {
private:
	std::unordered_map<
		std::string,
		std::unique_ptr<expression::detail::AbstractNodeFactory<
			std::unique_ptr<ParseNode>&&,
			std::unique_ptr<ParseNode>&&
		>>
	> _binary;

	std::unordered_map<
		std::string,
		std::unique_ptr<expression::detail::AbstractNodeFactory<
			std::unique_ptr<ParseNode>&&
		>>
	> _unary;

public:
	template<BinaryOperator O>
	void registerBinary() {
		std::string s { BinarySymbolInfo<O>::s };
		auto factory = std::make_unique<expression::detail::NodeFactory<
			BinaryOperatorParseNode<O>,
			std::unique_ptr<ParseNode>&&,
			std::unique_ptr<ParseNode>&&
		>>(Lbp(
			BinarySymbolInfo<O>::lbp,
			BinarySymbolInfo<O>::lbpSub
		));
		_binary.emplace(std::move(s), std::move(factory));
	}

	template<UnaryOperator O>
	void registerUnary() {
		std::string s { UnarySymbolInfo<O>::s };
		auto factory = std::make_unique<expression::detail::NodeFactory<
			UnaryOperatorParseNode<O>,
			std::unique_ptr<ParseNode>&&
		>>(Lbp(
			UnarySymbolInfo<O>::lbp,
			UnarySymbolInfo<O>::lbpSub
		));
		_unary.emplace(std::move(s), std::move(factory));
	}

	bool hasBinary(const std::string& s) const;
	bool hasUnary(const std::string& s) const;

	const auto& binary(const std::string& s) const;
	const auto& unary(const std::string& s) const;
};

const ParserSymbolRegistry& getDefaultSymbolRegistry();

class LbpTokenVisitor {
private:
	const ParserSymbolRegistry* _registry;

public:
	LbpTokenVisitor(const ParserSymbolRegistry& registry)
	: _registry { &registry } {}

	unsigned int operator()(const EndToken&) { return 0; }
	unsigned int operator()(const LiteralToken&) { return 0; }
	unsigned int operator()(const VariableToken&) { return 0; }

	unsigned int operator()(const SymbolToken& t);
};

unsigned int getTokenLbp(const ParserSymbolRegistry& r, bool unary, const Token& t);

class Parser;

class NudTokenVisitor {
private:
	Parser* _parser;

public:
	NudTokenVisitor(Parser& parser) : _parser { &parser } {}

	std::unique_ptr<ParseNode> operator()(const EndToken& t);
	std::unique_ptr<ParseNode> operator()(const LiteralToken& t);
	std::unique_ptr<ParseNode> operator()(const SymbolToken& t);
	std::unique_ptr<ParseNode> operator()(const VariableToken& t);
};

class LedTokenVisitor {
private:
	Parser* _parser;
	std::unique_ptr<ParseNode>&& _node;

	[[noreturn]] static void throwUnimplemented(const Token& t);
public:
	LedTokenVisitor(Parser& parser, std::unique_ptr<ParseNode>&& node)
	: _parser { &parser }, _node { std::move(node) } {}

	std::unique_ptr<ParseNode> operator()(const EndToken& t) { throwUnimplemented(t); }
	std::unique_ptr<ParseNode> operator()(const LiteralToken& t) { throwUnimplemented(t); }
	std::unique_ptr<ParseNode> operator()(const VariableToken& t) { throwUnimplemented(t); }

	std::unique_ptr<ParseNode> operator()(const SymbolToken& t);
};

class Parser {
private:
	const ParserSymbolRegistry* _symbolRegistry;
	Tokenizer2 _tokenizer;

	Token _cur;
	Token _prev;

	void nextToken();
public:
	Parser(
		const std::string& expression,
		bool parseImaginary = false
	)
	: _symbolRegistry { &getDefaultSymbolRegistry() },
	  _tokenizer { expression, parseImaginary }
	{}

	const auto& registry() { return *_symbolRegistry; }

	std::unique_ptr<ParseNode> expression(unsigned int rbp = 0);
	void expectSymbol(const std::string& s);
	std::unique_ptr<ParseNode> parse();
};

struct FormattingParseNodeVisitor {
	std::string operator()(const LiteralParseNode& n);
	std::string operator()(const VariableParseNode& n);

	template<UnaryOperator O>
	std::string operator()(const UnaryOperatorParseNode<O>& n) {
		return std::format(
			"({} {})",
			UnarySymbolInfo<O>::s,
			std::visit(std::move(*this), *n.child)
		);
	}

	template<BinaryOperator O>
	std::string operator()(const BinaryOperatorParseNode<O>& n) {
		return std::format(
			"({} {} {})",
			BinarySymbolInfo<O>::s,
			std::visit(std::move(*this), *n.left),
			std::visit(std::move(*this), *n.right)
		);
	}
};

std::string stringFromParseNode(const ParseNode& n);

void parserTest(const std::string& expression);
}

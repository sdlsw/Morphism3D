#pragma once

#include "expression/parse.h"
#include "expression/varstore.h"

namespace g3d {
template<BinaryOperator O>
struct BinaryOperatorFunc {
	template<number N>
	static inline N run(N left, N right) { return {}; }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::add> {
	template<number N>
	static inline N run(N left, N right) { return left + right; }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::sub> {
	template<number N>
	static inline N run(N left, N right) { return left - right; }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::mul> {
	template<number N>
	static inline N run(N left, N right) { return left * right; }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::div> {
	template<number N>
	static inline N run(N left, N right) { return left / right; }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::mod> {
	static inline real run(real left, real right) { return std::fmod(left, right); }

	// TODO this is dumb, find a decent way to disable certain operators
	// for cpx parsing mode.
	static inline cpx run(cpx left, cpx right) {
		return {
			std::fmod(left.real(), right.real()),
			std::fmod(left.imag(), right.imag())
		};
	}
};

template<>
struct BinaryOperatorFunc<BinaryOperator::pow> {
	template<number N>
	static inline N run(N left, N right) { return std::pow(left, right); }
};

template<>
struct BinaryOperatorFunc<BinaryOperator::gt> {
	static inline real run(real left, real right) {
		return static_cast<float>(left > right);
	}

	// TODO same as above, this is dumb, fix
	static inline cpx run(cpx left, cpx right) {
		return {static_cast<float>(
			left.real() > right.real() &&
			left.imag() > right.imag()
		)};
	}
};

template<>
struct BinaryOperatorFunc<BinaryOperator::lt> {
	static inline real run(real left, real right) {
		return static_cast<float>(left < right);
	}

	// TODO same as above, this is dumb, fix
	static inline cpx run(cpx left, cpx right) {
		return {static_cast<float>(
			left.real() < right.real() &&
			left.imag() < right.imag()
		)};
	}
};

template<>
struct BinaryOperatorFunc<BinaryOperator::eq> {
	template<number N>
	static inline N run(N left, N right) {
		return static_cast<N>(left == right);
	}
};

template<UnaryOperator O>
struct UnaryOperatorFunc {
	template<number N>
	static inline N run(N child) { return {}; }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::pos> {
	template<number N>
	static inline N run(N child) { return child; }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::neg> {
	template<number N>
	static inline N run(N child) { return -child; }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::sin> {
	template<number N>
	static inline N run(N child) { return std::sin(child); }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::cos> {
	template<number N>
	static inline N run(N child) { return std::cos(child); }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::tan> {
	template<number N>
	static inline N run(N child) { return std::tan(child); }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::exp> {
	template<number N>
	static inline N run(N child) { return std::exp(child); }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::log> {
	template<number N>
	static inline N run(N child) { return std::log(child); }
};

template<>
struct UnaryOperatorFunc<UnaryOperator::abs> {
	template<number N>
	static inline N run(N child) { return std::abs(child); }
};

// INode = Interpret Node. Special purpose structure for interpretation, judged
// to be the fastest after a LOT of performance testing. Also implements all of
// the real/complex-specific stuff.
template<number N>
struct INode {
	virtual N eval() = 0;
	virtual bool hasGlobalVar(char c) = 0;
};

template<number N>
struct LiteralINode final : public INode<N> {
	N literal;
	LiteralINode(N _l) : literal { _l } {}
	N eval() override { return literal; }
	bool hasGlobalVar(char c) override { return false; }
};

template<number N>
struct LocalVariableINode final : public INode<N> {
	N* local;
	LocalVariableINode(N* _l) : local { _l } {}
	N eval() override { return *local; }
	bool hasGlobalVar(char c) override { return false; }
};

template<number N>
struct GlobalVariableINode final : public INode<N> {
	VariableStore* vars;
	char var;

	GlobalVariableINode(VariableStore* vars, char var)
	: vars { vars }, var { var } {}
	N eval() override { return vars->get<N>(var); }
	bool hasGlobalVar(char c) override { return var == c; }
};

template<BinaryOperator O, number N>
struct BinaryOperatorINode final : public INode<N> {
	std::unique_ptr<INode<N>> left;
	std::unique_ptr<INode<N>> right;

	BinaryOperatorINode(
		std::unique_ptr<INode<N>>&& left,
		std::unique_ptr<INode<N>>&& right
	)
	: left { std::move(left) },
	  right { std::move(right) }
	{}

	N eval() override { return BinaryOperatorFunc<O>::run(left->eval(), right->eval()); }
	bool hasGlobalVar(char c) override { return left->hasGlobalVar(c) || right->hasGlobalVar(c); }
};

template<UnaryOperator O, number N>
struct UnaryOperatorINode final : public INode<N> {
	std::unique_ptr<INode<N>> child;

	UnaryOperatorINode(
		std::unique_ptr<INode<N>>&& child
	) : child { std::move(child) } {}

	N eval() override { return UnaryOperatorFunc<O>::run(child->eval()); }
	bool hasGlobalVar(char c) override { return child->hasGlobalVar(c); }
};

template<number N>
class CompilingParseNodeVisitor {
private:
	VariableStore* _globals;
	VariableLocalMap<N>* _locals;

public:
	CompilingParseNodeVisitor(
		VariableStore& globals,
		VariableLocalMap<N>& locals
	)
	: _globals { &globals },
	  _locals { &locals }
	{}

	std::unique_ptr<INode<N>> operator()(const LiteralParseNode& n) {
		if constexpr (std::is_same_v<N, real>) {
			return std::make_unique<LiteralINode<N>>(n.token.value);
		} else {
			cpx literal;
			if (n.token.type == LiteralType::real) {
				literal = { n.token.value, 0.0f };
			} else {
				literal = { 0.0f, n.token.value };
			}
			return std::make_unique<LiteralINode<N>>(literal);
		}
	}

	std::unique_ptr<INode<N>> operator()(const VariableParseNode& n) {
		if (_locals->isLocal(n.token.c)) {
			return std::make_unique<LocalVariableINode<N>>(
				_locals->getLocal(n.token.c)
			);
		} else {
			return std::make_unique<GlobalVariableINode<N>>(
				_globals, n.token.c
			);
		}
	}

	template<BinaryOperator O>
	std::unique_ptr<INode<N>> operator()(const BinaryOperatorParseNode<O>& n) {
		return std::make_unique<BinaryOperatorINode<O, N>>(
			std::visit(std::move(*this), *n.left),
			std::visit(std::move(*this), *n.right)
		);
	}

	template<UnaryOperator O>
	std::unique_ptr<INode<N>> operator()(const UnaryOperatorParseNode<O>& n) {
		return std::make_unique<UnaryOperatorINode<O, N>>(
			std::visit(std::move(*this), *n.child)
		);
	}
};

// Convenience function to produce a program that evaluates to 0.
template<number N>
std::unique_ptr<INode<N>> zeroProgram() {
	return std::make_unique<LiteralINode<N>>(static_cast<N>(0.0f));
}

template<number N>
std::unique_ptr<INode<N>> compileExpression(
	VariableStore& globals,
	VariableLocalMap<N>& locals,
	const ParseNode& n
) {
	return std::visit(CompilingParseNodeVisitor(globals, locals), n);
}

template<number N>
std::unique_ptr<INode<N>> compileExpression(
	VariableStore& globals,
	VariableLocalMap<N>& locals,
	const std::string& expression
) {
	bool parseImaginary = false;
	if constexpr (std::is_same_v<N, cpx>) parseImaginary = true;

	Parser p { expression, parseImaginary };
	return compileExpression(globals, locals, *p.parse());
}
}

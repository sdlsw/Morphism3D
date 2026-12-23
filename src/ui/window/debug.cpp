#include "ui/window/debug.h"


namespace g3d {
std::unique_ptr<ParseNode> ExpressionTestPanel::parseBuffer() {
	try {
		Parser p { std::string(_buf.data()), _parseImaginary };
		return p.parse();
	} catch (const std::exception& e) {
		std::cerr << "Parse failure. Reason:" << std::endl;
		std::cerr << e.what() << std::endl;
		return {};
	}
}

template<number N>
void ExpressionTestPanel::interpretTest() {
	auto node = parseBuffer();
	if (!node) return;

	VariableLocalMap<N> locals;

	if constexpr (std::is_same_v<N, real>) {
		locals.setLocal('x', &getRealRefMutable(_localX));
		locals.setLocal('y', &getRealRefMutable(_localY));
	} else {
		locals.setLocal('x', &_localX);
		locals.setLocal('y', &_localY);
	}

	try {
		auto program = compileExpression(_globals, locals, *node);
		std::cout << program->eval() << std::endl;
	} catch (const std::exception& e) {
		std::cerr << "Interpret failure. Reason:" << std::endl;
		std::cerr << e.what() << std::endl;
	}
}

template void ExpressionTestPanel::interpretTest<real>();
template void ExpressionTestPanel::interpretTest<cpx>();

void ExpressionTestPanel::show() {
	_globalsWindow.show();

	ImGui::InputText("Expression", _buf.data(), _buf.size());

	if (ImGui::Button("Lex")) {
		tokenizerTest(_buf.data(), _parseImaginary);
	}

	ImGui::SameLine();
	if (ImGui::Button("Parse")) {
		std::cout << "Parser test: " << _buf.data() << std::endl;
		auto node = parseBuffer();
		if (node) std::cout << stringFromParseNode(*node) << std::endl;
	}

	ImGui::SameLine();
	if (ImGui::Button("Interpret")) {
		std::cout << "Interpret test: " << _buf.data() << std::endl;

		if (_parseImaginary) {
			interpretTest<cpx>();
		} else {
			interpretTest<real>();
		}
	}

	ImGui::Checkbox("Show Test Variable Window", &_globalsWindow.open);
	ImGui::Checkbox("Parse Imaginary", &_parseImaginary);
}

void DebugWindow::drawUi() {
	ImGui::Checkbox("Show Test Object", &_debugSettings->renderTestObject);
	ImGui::Checkbox("Show Graph Debug", &_debugSettings->showGraphDebug);

	ImGui::SeparatorText("Expression Test");
	_expressionPanel.show();
}
}

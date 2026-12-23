#pragma once

#include "expression/all.h"
#include "settings.h"
#include <ui/common.h>
#include "ui/window/varstore.h"

#include <algorithm>
#include <string>

namespace g3d {
class ExpressionTestPanel {
private:
	std::array<char, 512> _buf;
	bool _parseImaginary = false;

	VariableStore _globals;
	VariableStoreWindow _globalsWindow;

	cpx _localX { 1.0f, 10.0f };
	cpx _localY { 2.0f, 20.0f };

	std::unique_ptr<ParseNode> parseBuffer();

	template<number N>
	void interpretTest();
public:
	ExpressionTestPanel() : _globalsWindow { this->_globals } {
		std::fill(_buf.begin(), _buf.end(), '\0');
	}

	void show();
};

class DebugWindow : public UiWindow {
private:
	const std::string _title { "Debug" };

	ExpressionTestPanel _expressionPanel;

	DebugSettings* _debugSettings;

public:
	const std::string& title() const override { return _title; }
	void drawUi() override;

	DebugWindow(DebugSettings& debugSettings)
	: _debugSettings { &debugSettings }
	{
		open = false;
	}
};
}

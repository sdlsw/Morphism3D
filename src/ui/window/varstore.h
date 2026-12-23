#pragma once

#include "expression/varstore.h"
#include "ui/common.h"

namespace g3d {
class VariableStoreWindow : public UiWindow {
private:
	const std::string _title { "Variables" };

	VariableIndexedArray<DiscriminatedStringMap> _guiIds;
	VariableStore* _vars;

	void variableEntry(char c);
public:
	const std::string& title() const override { return _title; }
	void drawUi() override;

	VariableStoreWindow() = delete;
	VariableStoreWindow(VariableStore& vars)
	: _vars { &vars } {
		char c;
		for (c = 'a'; c <= 'z'; c++) {
			_guiIds[c] = DiscriminatedStringMap({c});
		}

		for (c = 'A'; c <= 'Z'; c++) {
			_guiIds[c] = DiscriminatedStringMap({c});
		}

		open = false;
	}
};
}

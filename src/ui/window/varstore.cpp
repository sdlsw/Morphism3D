#include "ui/window/varstore.h"

namespace g3d {
void VariableStoreWindow::variableEntry(char c) {
	ImGui::AlignTextToFramePadding();
	
	char txt[] { c, ':', '\0' };
	ImGui::Text(txt);

	cpx& ref = _vars->get<cpx>(c);

	ImGui::SameLine();
	ImGui::PushItemWidth(80);
	bool realChanged = ImGui::InputFloat(_guiIds[c].c_str("##real"), &getRealRefMutable(ref));
	ImGui::SameLine();
	ImGui::Text("+");
	ImGui::SameLine();
	bool imagChanged = ImGui::InputFloat(_guiIds[c].c_str("##imag"), &getImagRefMutable(ref));
	ImGui::SameLine();
	ImGui::Text("i");
	ImGui::PopItemWidth();

	if (imagChanged) {
		_vars->notify<cpx>(c, ref);
	} else if (realChanged) {
		_vars->notify<real>(c, ref.real());
	}
}

void VariableStoreWindow::drawUi() {
	char c;
	for (c = 'a'; c <= 'z'; c++) {
		variableEntry(c);
	}

	for (c = 'A'; c <= 'Z'; c++) {
		variableEntry(c);
	}
}
}

#include "figure/common.h"

#include <cctype>

namespace g3d {
bool VariableRange::varValid(char c) {
	return std::isalpha(c) && c != 'x' && c != 'y';
}
}

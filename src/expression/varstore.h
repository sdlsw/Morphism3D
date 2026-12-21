#pragma once

#include "event.h"
#include "expression/types.h"

#include <algorithm>
#include <array>
#include <unordered_map>

namespace g3d {
enum class VariableChangeType {
	real,
	cpx
};

template<number T>
VariableChangeType getVariableChangedType();

struct VariableChangedEvent {
	VariableChangeType type;
	char c;
	cpx val;

	template<number T>
	void init(char c, T val);
};

class VariableStore {
private:
	std::unordered_map<char, cpx> _vars;
	EventRouter* _eventRouter = nullptr;
public:
	template<number T>
	void setWithoutNotify(char c, T val);

	template<number T>
	void set(char c, T val);

	template<number T>
	T& get(char c);

	EventRouter& eventRouter() { return *_eventRouter; }

	VariableStore() = default;
	VariableStore(EventRouter& eventRouter) : _eventRouter { &eventRouter } {}
};

class ArrayVariableStore {
private:
	std::array<cpx, 52> _vars;

public:
	static unsigned int idx(char c);

	template<number T>
	void set(char c, T val);

	template<number T>
	T& get(char c);

	ArrayVariableStore() {
		std::fill(_vars.begin(), _vars.end(), 0);
	}
};

template<number N>
class VariableLocalMap {
private:
	std::unordered_map<char, N*> _map;

public:
	void setLocal(char c, N* n) { _map[c] = n; }
	bool isLocal(char c) const { return _map.contains(c); }
	N* getLocal(char c) const { return _map.at(c); }
};
}

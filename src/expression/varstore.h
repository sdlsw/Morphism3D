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
	void notify(char c, const T& val);

	template<number T>
	void set(char c, T val);

	template<number T>
	T& get(char c);

	EventRouter& eventRouter() { return *_eventRouter; }

	VariableStore() = default;
	VariableStore(EventRouter& eventRouter) : _eventRouter { &eventRouter } {}
};

unsigned int variableIndex(char c);

template<typename T>
class VariableIndexedArray {
private:
	std::array<T, 52> _items;
public:
	T& operator[](char c) {
		return _items[variableIndex(c)];
	}

	const T& operator[](char c) const {
		return _items[variableIndex(c)];
	}

	void fill(const T& x) {
		std::fill(_items.begin(), _items.end(), x);
	}

	auto begin() { return _items.begin(); }
	auto begin() const { return _items.begin(); }
	auto end() { return _items.end(); }
	auto end() const { return _items.end(); }

	size_t size() const { return _items.size(); }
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

#include "expression/varstore.h"

namespace g3d {
template<>
VariableChangeType getVariableChangedType<real>() {
	return VariableChangeType::real;
}

template<>
VariableChangeType getVariableChangedType<cpx>() {
	return VariableChangeType::cpx;
}

template<>
void VariableChangedEvent::init<real>(char _c, real _val) {
	type = VariableChangeType::real;
	c = _c;
	val = cpx(_val, 0);
}

template<>
void VariableChangedEvent::init<cpx>(char _c, cpx _val) {
	type = VariableChangeType::cpx;
	c = _c;
	val = _val;
}

template<>
void VariableStore::setWithoutNotify<real>(char c, real val) {
	setReal(_vars[c], val);
}

template<>
void VariableStore::setWithoutNotify<cpx>(char c, cpx val) {
	_vars[c] = val;
}

template<number T>
void VariableStore::set(char c, T val) {
	setWithoutNotify(c, val);

	if (_eventRouter != nullptr) {
		VariableChangedEvent e;
		e.init(c, val);
		_eventRouter->routeEvent(e);
	}
}

template void VariableStore::set<real>(char c, real val);
template void VariableStore::set<cpx>(char c, cpx val);

template<>
real& VariableStore::get<real>(char c) {
	return getRealRefMutable(_vars[c]);
}

template<>
cpx& VariableStore::get<cpx>(char c) {
	return _vars[c];
}

unsigned int ArrayVariableStore::idx(char c) {
	if (c >= 'a') {
		return static_cast<unsigned int>(c - 'a');
	}

	return static_cast<unsigned int>(c - 'A') + 26;
}

template<>
void ArrayVariableStore::set<real>(char c, real val) {
	setReal(_vars[idx(c)], val);
}

template<>
void ArrayVariableStore::set<cpx>(char c, cpx val) {
	_vars[idx(c)] = val;
}

template<>
real& ArrayVariableStore::get<real>(char c) {
	return getRealRefMutable(_vars[idx(c)]);
}

template<>
cpx& ArrayVariableStore::get<cpx>(char c) {
	return _vars[idx(c)];
}
}

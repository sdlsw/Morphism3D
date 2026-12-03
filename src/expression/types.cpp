#include "expression/types.h"

namespace g3d {
const real& getRealRef(const cpx& z) {
	return reinterpret_cast<const real(&)[2]>(z)[0];
}

const real& getImagRef(const cpx& z) {
	return reinterpret_cast<const real(&)[2]>(z)[1];
}

real& getRealRefMutable(cpx& z) {
	return reinterpret_cast<real(&)[2]>(z)[0];
}

real& getImagRefMutable(cpx& z) {
	return reinterpret_cast<real(&)[2]>(z)[1];
}

void setReal(cpx& z, real r) {
	auto& rref = getRealRefMutable(z);
	rref = r;
}

void setImag(cpx& z, real i) {
	auto& iref = getImagRefMutable(z);
	iref = i;
}
}

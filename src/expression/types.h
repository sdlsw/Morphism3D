#pragma once

#include <concepts>
#include <complex>

namespace g3d {
	using real = float;

	template<typename T>
	using cpx__template = std::complex<T>;

	using cpx = cpx__template<real>;

	// For now, only allow float and complex<float>
	template<typename T>
	concept number = std::same_as<T, real> || std::same_as<T, cpx>;

	const real& getRealRef(const cpx& z);
	const real& getImagRef(const cpx& z);

	real& getRealRefMutable(cpx& z);
	real& getImagRefMutable(cpx& z);

	void setReal(cpx& z, real r);
	void setImag(cpx& z, real i);
}

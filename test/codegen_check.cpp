// Small functions for codegen_check.sh. Each one is one typical use of units.hpp.

#include "../units.hpp"

namespace U = units::units;
template<typename T> using F = units::value<float, T>;
using msc  = units::compose<U::m, units::pow<U::s, -1> >;
using kgps = units::compose<U::kg, units::pow<U::s, -1> >;
using fpm  = units::compose<U::foot, units::pow<U::minute, -1> >;

extern "C" float hand_written_ft_to_m(float x)        { return x * 0.3048f; }
extern "C" float same_unit_add(float a, float b)      { return (F<U::m>(a) + F<U::m>(b)).get(); }
extern "C" float si_product(float mdot, float t)      { return F<U::kg>(F<kgps>(mdot) * F<U::s>(t)).get(); }
extern "C" float ft_to_m(float x)                     { return F<U::m>(F<U::foot>(x)).get(); }
extern "C" float kt_to_msc(float x)                   { return F<msc>(F<U::knot>(x)).get(); }
extern "C" float fpm_times_s_to_ft(float v, float t)  { return F<U::foot>(F<fpm>(v) * F<U::s>(t)).get(); }
extern "C" float lb_to_kg(float x)                    { return F<U::kg>(F<U::lb>(x)).get(); }
using radps = units::compose<U::rad, units::pow<U::s, -1> >;
using Nm   = units::compose<U::N, U::m>;
extern "C" float tip_speed(float w, float r)       { return F<msc>(F<radps>(w) * F<U::m>(r) * units::per_rad<float>).get(); }
extern "C" float shaft_power_rpm(float q, float n) { return F<U::W>(F<Nm>(q) * F<radps>(F<U::rpm>(n)) * units::per_rad<float>).get(); }
extern "C" float c_to_f(float x)                      { return F<U::Fahrenheit>(F<U::Celsius>(x)).get(); }

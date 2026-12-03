// Each CASE must NOT compile. run_tests.sh builds this file once per case.

#include "../units.hpp"

namespace U = units::units;
template<typename T> using F = units::value<float, T>;

void cases()
{
#if CASE == 1   // metres are not seconds
    F<U::m> a = F<U::s>(1.0f);
#endif
#if CASE == 2   // a double value does not narrow into a float value
    F<U::m> b = units::value<double, U::m>(1.0);
#endif
#if CASE == 3   // two temperatures cannot be added
    F<U::Celsius> c = F<U::Celsius>(1) + F<U::Celsius>(2);
#endif
#if CASE == 4   // a temperature difference is not a temperature (implicit)
    F<U::Celsius> d = F<U::Celsius>(30) - F<U::Celsius>(20);
#endif
#if CASE == 5   // a temperature difference is not a temperature (explicit cast)
    F<U::Fahrenheit> e = F<U::Fahrenheit>(F<U::Celsius>(30) - F<U::Celsius>(20));
#endif
#if CASE == 6   // an amount in K does not silently become a Celsius temperature
    F<U::Celsius> f = F<U::K>(10);
#endif
#if CASE == 7   // a temperature with an offset cannot be scaled
    F<U::Celsius> g = F<U::Celsius>(10) * 2.0f;
#endif
#if CASE == 8   // a -= b with two temperatures gives a difference, not a temperature
    F<U::Celsius> h(10); h -= F<U::Celsius>(5);
#endif
#if CASE == 9   // an angle is not a plain number
    F<U::unit> i = F<U::degree>(90);
#endif
#if CASE == 10  // an angular rate is not a frequency (2*pi)
    F<units::compose<U::rad, units::pow<U::s, -1>>> j = F<U::Hz>(1);
#endif
#if CASE == 11  // a ratio is not an angle
    F<U::rad> k = F<U::percent>(50);
#endif
#if CASE == 12  // an angle does not convert to a raw float implicitly
    float l = F<U::rad>(1);
#endif
#if CASE == 13  // rad/s times m is not m/s without per_rad
    F<units::compose<U::m, units::pow<U::s, -1>>> m = F<units::compose<U::rad, units::pow<U::s, -1>>>(1) * F<U::m>(1);
#endif
}

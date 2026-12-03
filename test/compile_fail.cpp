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
}

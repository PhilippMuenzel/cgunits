// Runtime checks for units.hpp. Build and run with run_tests.sh.

#include "../units.hpp"

#include <cmath>
#include <cstdio>

namespace U = units::units;
template<typename T> using F = units::value<float, T>;
template<typename T> using D = units::value<double, T>;
using msc = units::compose<U::m, units::pow<U::s, -1>>;   // metres per second

static int g_failures = 0;

static void check_near(const char * what, double got, double want, double rel_tol)
{
    const double err = std::fabs(got - want);
    const double lim = rel_tol * std::fmax(std::fabs(want), 1e-300);
    if (err > lim)
    {
        std::printf("FAIL %s: got %.17g, want %.17g\n", what, got, want);
        ++g_failures;
    }
}

#define CHECK_NEAR(expr, want, tol) check_near(#expr, double(expr), double(want), tol)

int main()
{
    // Length and speed (exact definitions)
    CHECK_NEAR( D<U::m>(D<U::foot>(1)).get(),                   0.3048,         1e-15 );
    CHECK_NEAR( D<U::m>(D<U::nautical_mile>(1)).get(),          1852.0,         1e-15 );
    CHECK_NEAR( D<msc>(D<U::knot>(1)).get(), 1852.0 / 3600.0, 1e-15 );

    // Exact definitions of non-SI units
    CHECK_NEAR( D<U::kg>(D<U::lb>(1)).get(),                    0.45359237,     1e-15 );
    CHECK_NEAR( D<U::lb>(D<U::kg>(1)).get(),                    1.0 / 0.45359237, 1e-15 );
    CHECK_NEAR( D<U::liter>(D<U::gallon>(1)).get(),             3.785411784,    1e-15 );
    CHECK_NEAR( D<U::N>(D<U::pound_force>(1)).get(),            4.4482216152605, 1e-14 );
    CHECK_NEAR( D<U::Pa>(D<U::psi>(1)).get(),                   6894.757293168361, 1e-14 );
    CHECK_NEAR( D<U::W>(D<U::hp>(1)).get(),                     745.69987158227022, 1e-14 );
    CHECK_NEAR( D<U::Pa>(D<U::Torr>(760)).get(),                101325.0,       1e-15 );

    // One factor per conversion: the same float result as a hand-written constant
    {
        bool same = true;
        for (float x : { 0.1f, 1.0f, 3.0f, 1234.5f, 35000.0f, -7.25f })
            same = same && F<U::m>(F<U::foot>(x)).get() == x * 0.3048f;
        CHECK_NEAR( same ? 1 : 0,                                1,              0 );
    }
    CHECK_NEAR( D<U::m>(units::sqrt(D<U::m2>(16))).get(),       4.0,            1e-15 );   // half power factor
    CHECK_NEAR( D<U::Celsius>(D<U::Fahrenheit>(-40)).get(),     -40.0,          1e-12 );   // chain with an offset

    // Temperature points
    CHECK_NEAR( D<U::Fahrenheit>(D<U::Celsius>(100)).get(),     212.0,          1e-12 );
    CHECK_NEAR( D<U::Celsius>(D<U::Fahrenheit>(32)).get(),      0.0,            1e-12 );
    CHECK_NEAR( D<U::K>(D<U::Celsius>(0)).get(),                273.15,         1e-12 );
    CHECK_NEAR( D<U::K>(D<U::Rankine>(491.67)).get(),           273.15,         1e-12 );
    CHECK_NEAR( D<U::Fahrenheit>(D<U::Rankine>(0)).get(),       -459.67,        1e-12 );
    CHECK_NEAR( D<U::Rankine>(D<U::K>(100)).get(),              180.0,          1e-12 );

    // Fixed powers (raise<4> returned a reference to a temporary)
    CHECK_NEAR( (units::raise<4, 1>(D<U::m>(2)).get()),            16.0,           0 );
    CHECK_NEAR( (units::raise<4, 1>(F<U::m>(3)).get()),            81.0,           0 );

    // Temperature differences
    using Cd = D<U::Celsius>;
    using Kd = D<U::K>;
    using dFd = D<units::delta_unit<units::detail::delta_of<U::Fahrenheit>::type>>;
    CHECK_NEAR( Kd(Cd(30) - Cd(20)).get(),                      10.0,           1e-12 );   // C - C is a difference in K
    CHECK_NEAR( dFd(Cd(30) - Cd(20)).get(),                     18.0,           1e-12 );   // the same difference in F degrees
    CHECK_NEAR( (Cd(30) + (Cd(30) - Cd(20))).get(),             40.0,           1e-12 );   // C + difference
    CHECK_NEAR( (Cd(20) + Kd(10)).get(),                        30.0,           1e-12 );   // C + K is C + difference
    CHECK_NEAR( (Cd(20) - Kd(10)).get(),                        10.0,           1e-12 );
    {
        Cd t(20);
        t += Kd(5);
        t -= Kd(2);
        CHECK_NEAR( t.get(),                                    23.0,           1e-12 );
    }
    CHECK_NEAR( Cd(Kd(293.15)).get(),                           20.0,           1e-12 );   // explicit absolute K -> C
    CHECK_NEAR( (Kd(Cd(20)) * 2.0).get(),                       586.3,          1e-12 );   // scale in K, not in C

    // Angles and angular rates
    using radps = units::compose<U::rad, units::pow<U::s, -1>>;
    CHECK_NEAR( D<U::rad>(D<U::degree>(180)).get(),             3.141592653589793, 1e-15 );
    CHECK_NEAR( D<radps>(D<U::rpm>(60)).get(),                  2.0 * 3.141592653589793, 1e-15 );
    CHECK_NEAR( D<U::degree>(D<U::rev>(1)).get(),               360.0,          1e-15 );
    CHECK_NEAR( units::sin(D<U::degree>(30)),                   0.5,            1e-15 );
    CHECK_NEAR( D<msc>(D<radps>(10) * D<U::m>(2) * units::per_rad<double>).get(),   20.0,   1e-15 );
    CHECK_NEAR( D<U::W>(D<units::compose<U::N, U::m>>(100) * D<radps>(D<U::rpm>(60)) * units::per_rad<double>).get(), 628.3185307179587, 1e-14 );
    CHECK_NEAR( D<U::Hz>(D<radps>(2.0 * 3.141592653589793) * units::per_rev<double>).get(), 1.0, 1e-15 );
    CHECK_NEAR( double(D<units::compose<U::rad, units::pow<U::rad, -1>>>(2.5)), 2.5, 0 );          // rad/rad is a pure number

    // angle/distance conversions:
    F<U::foot> altitude_change(2000);
    F<U::nautical_mile> distance(5);
    F<U::degree> fpa = atan2(altitude_change, distance);    // flight path angle
    CHECK_NEAR( fpa.get(), 3.7664344310760498, 1e-15);
    F<U::fpm> vsr = F<U::knot>(90) * tan(fpa);              // vertical speed required
    CHECK_NEAR( vsr.get(), 600, 1e-15);
    F<U::nautical_mile> dis_req = F<U::foot>(3000)/tan(atan2(F<U::fpm>(500), F<U::knot>(100)));
    CHECK_NEAR( dis_req.get(), 10, 1e-15);

    if (g_failures == 0)
        std::printf("All checks passed\n");
    return g_failures == 0 ? 0 : 1;
}

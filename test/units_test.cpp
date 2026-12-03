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

    // Fixed powers (raise<4> returned a reference to a temporary)
    CHECK_NEAR( (units::raise<4, 1>(D<U::m>(2)).get()),            16.0,           0 );
    CHECK_NEAR( (units::raise<4, 1>(F<U::m>(3)).get()),            81.0,           0 );

    if (g_failures == 0)
        std::printf("All checks passed\n");
    return g_failures == 0 ? 0 : 1;
}

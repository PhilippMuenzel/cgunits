#!/bin/sh
# Build and run the units.hpp tests.
# Usage: BOOST_INCLUDE=/path/to/boost/include ./run_tests.sh   (CXX defaults to clang++)
set -e
cd "$(dirname "$0")"
CXX=${CXX:-clang++}
FLAGS="-std=c++20 -Wall -Wextra -Werror -I${BOOST_INCLUDE:-/usr/local/include}"
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT

$CXX $FLAGS -O2 units_test.cpp -o "$OUT/units_test"
"$OUT/units_test"

n=$(grep -c '^#if CASE == ' compile_fail.cpp)
fail=0
i=1
while [ $i -le $n ]; do
    if $CXX $FLAGS -fsyntax-only -DCASE=$i compile_fail.cpp 2>/dev/null; then
        echo "FAIL compile_fail.cpp CASE $i compiled, but it must not"
        fail=1
    fi
    i=$((i+1))
done
[ $fail -eq 0 ] && echo "All $n compile-failure cases were rejected"
exit $fail

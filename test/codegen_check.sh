#!/bin/sh
# Print the floating-point multiply, divide, add and call instructions of each function in
# codegen_check.cpp at -O2, for arm64 and x86_64 (Apple clang; set ARCHS to change).
# Usage: BOOST_INCLUDE=/path/to/boost/include ./codegen_check.sh
cd "$(dirname "$0")"
CXX=${CXX:-clang++}

if [[ "$(uname -s)" == "Darwin" ]]; then
    ARCHS=${ARCHS:-"arm64 x86_64"}
else
    ARCHS=${ARCHS:-"$(uname -m)"}
fi

for arch in $ARCHS; do
    ARCH_FLAG=()
    [[ "$(uname -s)" == "Darwin" ]] && ARCH_FLAG=(-arch "$arch")

    echo "== $arch -O2"
    $CXX -std=c++20 -O2 "${ARCH_FLAG[@]}" -I"${BOOST_INCLUDE:-/usr/local/include}" -S codegen_check.cpp -o - |
    awk '/^_[a-z_]+:/ { if (n) printf "%-22s %s\n", n, ops; n = substr($1, 2, length($1) - 2); ops = "" }
         /^[ \t]+(fmul|fdiv|fadd|fsub|fmadd|mulss|divss|addss|subss|mulsd|divsd|bl|call|callq)[ \t]/ { ops = ops " " $1 }
         END { if (n) printf "%-22s %s\n", n, ops }'
done

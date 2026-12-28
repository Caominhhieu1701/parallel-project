#!/bin/bash
cd "$(dirname "$0")/.."
mkdir -p build
g++ -O2 -std=c++17 src/dot_seq.cpp -o build/dot_seq || exit 1
g++ -O2 -std=c++17 -fopenmp src/dot_omp.cpp -o build/dot_omp || exit 1
pass=0; fail=0
check() {
    want=$1; shift
    got=$("$@" | sed 's/result=\([0-9]*\).*/\1/')
    if [ "$got" = "$want" ]; then pass=$((pass+1)); else fail=$((fail+1)); echo "SAI: $* -> $got"; fi
}
for c in 0:0 1:0 2:2 10:90 13:96 1000:9000 1000000:9000000; do
    n=${c%:*}; want=${c#*:}
    check $want ./build/dot_seq $n
    for t in 1 2 4 8; do check $want ./build/dot_omp $n $t; done
done
echo "Dat: $pass, Sai: $fail"
[ $fail -eq 0 ]

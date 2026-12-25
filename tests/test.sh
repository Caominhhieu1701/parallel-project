#!/bin/bash
cd "$(dirname "$0")/.."
mkdir -p build
export OMP_SCHEDULE=static
g++ -O2 -std=c++17 src/sieve_seq.cpp -o build/sieve_seq || exit 1
g++ -O2 -std=c++17 src/sieve_seg.cpp -o build/sieve_seg || exit 1
g++ -O2 -std=c++17 -fopenmp src/sieve_omp.cpp -o build/sieve_omp || exit 1

pass=0
fail=0

# check ten ket_qua_dung lenh...
check() {
    name=$1; want=$2; shift 2
    got=$("$@" | sed 's/count=\([0-9]*\).*/\1/')
    if [ "$got" = "$want" ]; then
        pass=$((pass+1))
    else
        fail=$((fail+1))
        echo "SAI: $name $* -> $got (dung: $want)"
    fi
}

for c in 2:1 3:2 4:2 10:4 30:10 49:15 100:25 121:30 1000:168 1000000:78498; do
    N=${c%:*}; want=${c#*:}
    check seq $want ./build/sieve_seq $N
    for S in 1 7 32768; do
        check seg $want ./build/sieve_seg $N $S
        for t in 1 2 4; do
            check omp $want ./build/sieve_omp $N $S $t
        done
    done
done

echo "Dat: $pass, Sai: $fail"
[ $fail -eq 0 ]

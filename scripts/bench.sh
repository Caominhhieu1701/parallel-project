#!/bin/bash
set -e
cd "$(dirname "$0")/.."
mkdir -p build results
g++ -O2 -std=c++17 src/sieve_seq.cpp -o build/sieve_seq
g++ -O2 -std=c++17 src/sieve_seg.cpp -o build/sieve_seg
g++ -O2 -std=c++17 -fopenmp src/sieve_omp.cpp -o build/sieve_omp

OUT=results/bench.csv
echo "exp,prog,N,S,threads,schedule,run,count,init,compute" > $OUT

# run exp prog N S threads schedule
run() {
    case $2 in
        seq) args="$3" ;;
        seg) args="$3 $4" ;;
        omp) args="$3 $4 $5" ;;
    esac
    for r in 1 2 3 4 5; do
        res=$(OMP_SCHEDULE="$6" ./build/sieve_$2 $args | sed 's/[a-z]*=//g; s/ /,/g')
        echo "$1,$2,$3,$4,$5,${6/,/:},$r,$res" >> $OUT
    done
    echo "xong: $*"
}

S=32768
for N in 10000000 100000000 1000000000; do
    run scale seq $N 0 1 static
    run scale seg $N $S 1 static
    for t in 1 2 4; do run scale omp $N $S $t static; done
done

for s in 4096 16384 32768 65536 262144 1048576 4194304; do
    run segment omp 1000000000 $s 4 static
done

for sch in static static,1 dynamic,1 dynamic,8 guided; do
    run schedule omp 1000000000 $S 4 $sch
done

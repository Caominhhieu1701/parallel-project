#!/bin/bash
set -e
cd "$(dirname "$0")/.."
bash tests/test_dot.sh
mkdir -p results
OUT=results/dot.csv
echo "prog,n,threads,run,result,init,compute" > $OUT
for n in 1000000 10000000 50000000; do
    for cfg in seq:1 omp:1 omp:2 omp:4; do
        p=${cfg%:*}; t=${cfg#*:}
        for r in 1 2 3 4 5; do
            if [ $p = seq ]; then res=$(./build/dot_seq $n); else res=$(./build/dot_omp $n $t); fi
            echo "$p,$n,$t,$r,$(echo $res | sed 's/[a-z]*=//g; s/ /,/g')" >> $OUT
        done
        echo "xong n=$n $p $t"
    done
done
python3 scripts/report_dot.py

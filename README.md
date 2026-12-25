# Sàng số nguyên tố phân đoạn song song (OpenMP)

Đếm số nguyên tố không vượt quá N.

## Yêu cầu
Ubuntu (hoặc WSL), g++ hỗ trợ C++17 và OpenMP, python3-pandas, python3-matplotlib.

## Cấu trúc
- src/sieve_seq.cpp: sàng Eratosthenes cơ sở (tuần tự)
- src/sieve_seg.cpp: sàng phân đoạn tuần tự
- src/sieve_omp.cpp: sàng phân đoạn song song
- tests/test.sh: kiểm thử
- scripts/bench.sh, scripts/plot.py: đo và vẽ biểu đồ
- results/: số liệu và biểu đồ

## Build và kiểm thử
    bash tests/test.sh

## Chạy (sau khi kiểm thử đã build)
    ./build/sieve_seq N
    ./build/sieve_seg N S
    ./build/sieve_omp N S so_thread

S là kích thước đoạn. Cách chia việc đặt qua biến OMP_SCHEDULE, ví dụ:

    OMP_SCHEDULE=static ./build/sieve_omp 1000000000 32768 4

## Đo hiệu năng
    bash scripts/bench.sh
    python3 scripts/plot.py

// Tich vo huong hai vector - ban song song OpenMP
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <omp.h>

int main(int argc, char* argv[]) {
    if (argc != 3) { std::fprintf(stderr, "Cach dung: %s n threads\n", argv[0]); return 1; }
    long long n = std::atoll(argv[1]);
    int T = std::atoi(argv[2]);
    if (n < 0 || T < 1) return 1;

    double t0 = omp_get_wtime();
    std::unique_ptr<double[]> a(new double[n]), b(new double[n]);
    #pragma omp parallel for num_threads(T) schedule(static)
    for (long long i = 0; i < n; i++) { a[i] = i % 10; b[i] = 2.0; }
    double t1 = omp_get_wtime();

    double sum = 0.0;
    #pragma omp parallel for num_threads(T) schedule(static) reduction(+:sum)
    for (long long i = 0; i < n; i++) sum += a[i] * b[i];
    double t2 = omp_get_wtime();

    std::printf("result=%.0f init=%.9f compute=%.9f\n", sum, t1 - t0, t2 - t1);
}

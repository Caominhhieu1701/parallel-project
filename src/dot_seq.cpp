// Tich vo huong hai vector - ban tuan tu
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 2) { std::fprintf(stderr, "Cach dung: %s n\n", argv[0]); return 1; }
    long long n = std::atoll(argv[1]);
    if (n < 0) return 1;

    auto t0 = std::chrono::steady_clock::now();
    std::vector<double> a(n), b(n);
    for (long long i = 0; i < n; i++) { a[i] = i % 10; b[i] = 2.0; }
    auto t1 = std::chrono::steady_clock::now();

    double sum = 0.0;
    for (long long i = 0; i < n; i++) sum += a[i] * b[i];
    auto t2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> init = t1 - t0, compute = t2 - t1;
    std::printf("result=%.0f init=%.9f compute=%.9f\n", sum, init.count(), compute.count());
}

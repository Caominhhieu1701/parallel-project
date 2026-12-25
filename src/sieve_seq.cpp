#include <chrono>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Cach dung: " << argv[0] << " N\n";
        return 1;
    }
    long long N = std::stoll(argv[1]);
    if (N < 2) {
        std::cout << "count=0\n";
        return 0;
    }

    auto t0 = std::chrono::steady_clock::now();
    std::vector<char> mark(N + 1, 1);
    auto t1 = std::chrono::steady_clock::now();

    for (long long p = 2; p * p <= N; p++)
        if (mark[p])
            for (long long j = p * p; j <= N; j += p)
                mark[j] = 0;

    long long count = 0;
    for (long long i = 2; i <= N; i++)
        count += mark[i];
    auto t2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> init = t1 - t0, compute = t2 - t1;
    std::cout << "count=" << count
              << " init=" << init.count()
              << " compute=" << compute.count() << "\n";
}

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Cach dung: " << argv[0] << " N S\n";
        return 1;
    }
    long long N = std::stoll(argv[1]);
    long long S = std::stoll(argv[2]);
    if (N < 2 || S < 1) {
        std::cerr << "Can N >= 2 va S >= 1\n";
        return 1;
    }

    auto t0 = std::chrono::steady_clock::now();
    long long limit = std::sqrt((double)N);
    std::vector<char> small(limit + 1, 1);
    std::vector<long long> base;
    for (long long p = 2; p <= limit; p++)
        if (small[p]) {
            base.push_back(p);
            for (long long j = p * p; j <= limit; j += p)
                small[j] = 0;
        }
    std::vector<char> mark(S);
    auto t1 = std::chrono::steady_clock::now();

    long long count = 0;
    for (long long L = 2; L <= N; L += S) {
        long long R = std::min(L + S - 1, N);
        std::fill(mark.begin(), mark.end(), 1);
        for (long long p : base) {
            if (p * p > R) break;
            long long start = std::max(p * p, (L + p - 1) / p * p);
            for (long long j = start; j <= R; j += p)
                mark[j - L] = 0;
        }
        for (long long i = 0; i <= R - L; i++)
            count += mark[i];
    }
    auto t2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> init = t1 - t0, compute = t2 - t1;
    std::cout << "count=" << count
              << " init=" << init.count()
              << " compute=" << compute.count() << "\n";
}

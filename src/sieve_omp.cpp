#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <omp.h>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Cach dung: " << argv[0] << " N S threads\n";
        return 1;
    }
    long long N = std::stoll(argv[1]);
    long long S = std::stoll(argv[2]);
    int T = std::stoi(argv[3]);
    if (N < 2 || S < 1 || T < 1) return 1;

    double t0 = omp_get_wtime();
    long long limit = std::sqrt((double)N);
    std::vector<char> small(limit + 1, 1);
    std::vector<long long> base;
    for (long long p = 2; p <= limit; p++)
        if (small[p]) {
            base.push_back(p);
            for (long long j = p * p; j <= limit; j += p)
                small[j] = 0;
        }
    double t1 = omp_get_wtime();

    long long nseg = (N - 2) / S + 1;
    long long count = 0;
    #pragma omp parallel num_threads(T) reduction(+:count)
    {
        std::vector<char> mark(S);
        #pragma omp for schedule(runtime)
        for (long long k = 0; k < nseg; k++) {
            long long L = 2 + k * S;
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
    }
    double t2 = omp_get_wtime();

    std::cout << "count=" << count << " init=" << t1 - t0
              << " compute=" << t2 - t1 << "\n";
}

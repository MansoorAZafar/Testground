#include "algorithms.hpp"

namespace Test {

    void print(size_t* arr, const size_t N) {
        for(size_t i = 0; i < 10; ++i) {
            std::cout << arr[i] << ", ";
        }

        std::cout << "\n\nRandom Values: \n";
        int t = omp_get_max_threads();
        size_t boundary = N / t;

        std::cout << arr[boundary - 1] << "\n";
        std::cout << arr[boundary] << "\n";
        std::cout << arr[boundary + 1] << "\n";

        std::cout << "\n\n";
    }

    void sequential(size_t* arr, const size_t N) {
        for(size_t i = 1; i < N; ++i) {
            arr[i] += arr[i - 1];
        }
    }

    void optimized_parallel_padded(size_t* arr, const size_t N) {
        const int nthreads { omp_get_max_threads() };
        const int PAD { CACHE_LINE_SIZE / sizeof(size_t) };

        size_t** block_sums { new size_t*[nthreads] };
        size_t** offsets { new size_t*[nthreads] };

        for(int i = 0; i < nthreads; ++i) {
            block_sums[i] = new size_t[PAD]();
            offsets[i] = new size_t[PAD]();
        }

        #pragma omp parallel 
        {
            const int threadID { omp_get_thread_num() };

            const size_t start = threadID * N / nthreads;
            const size_t end = (threadID + 1) * N / nthreads;

            for(size_t i = start + 1; i < end; ++i) arr[i] += arr[i-1];        
            block_sums[threadID][0] = arr[end - 1];
            
            #pragma omp barrier
            #pragma omp single
            {
                for(int i = 1; i < nthreads; ++i) {
                    offsets[i][0] = offsets[i - 1][0] + block_sums[i - 1][0];
                }
            }

            const size_t offset = offsets[threadID][0];
            if(offset != 0) {
                for(size_t i = start; i < end; ++i) {
                    arr[i] += offset;
                }
            }
        }

        for(int i = 0; i < nthreads; ++i) {
            delete[] block_sums[i];
            delete[] offsets[i];
        }

        delete[] block_sums;
        delete[] offsets;
    }

    void optimized_parallel_not_padded(size_t* arr, const size_t N) {
        const int nthreads { omp_get_max_threads() };

        size_t* block_sums { new size_t[nthreads]() };
        size_t* offsets { new size_t[nthreads]() };

        #pragma omp parallel 
        {
            const int threadID { omp_get_thread_num() };

            const size_t start = threadID * N / nthreads;
            const size_t end = (threadID + 1) * N / nthreads;

            for(size_t i = start + 1; i < end; ++i) arr[i] += arr[i-1];        
            block_sums[threadID] = arr[end - 1];
            
            #pragma omp barrier
            #pragma omp single
            {
                for(int i = 1; i < nthreads; ++i) {
                    offsets[i] = offsets[i - 1] + block_sums[i - 1];
                }
            }

            const size_t offset = offsets[threadID];
            if(offset != 0) {
                for(size_t i = start; i < end; ++i) {
                    arr[i] += offset;
                }
            }
        }

        delete[] block_sums;
        delete[] offsets;
    }

    void omp_sol(size_t* arr, const size_t N){
        size_t sum{};
        #pragma omp parallel for reduction(inscan, +:sum)
        for (size_t i = 0; i < N; i++) {
            sum += arr[i];
            #pragma omp scan inclusive(sum)
            arr[i] = sum;
        }
    }

    long long reportTime(
        const std::function<void(size_t* arr, const size_t N)>& benchmark, 
        const size_t N, 
        bool printToConsole
    ) {
        size_t* arr = new size_t[N];

        #pragma omp parallel for 
        for(size_t i = 0; i < N; ++i) {
            arr[i] = i;
        }

        const auto start = std::chrono::steady_clock::now();
        benchmark(arr, N);        
        const auto end = std::chrono::steady_clock::now();
        
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        if(printToConsole) {
            std::cout << "Execution time: " << duration << " ms\n";
            std::cout << "Result: \n";
            print(arr, N);
        }

        delete[] arr;
        return duration;
    }


};
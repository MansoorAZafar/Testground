#ifndef TEST_ALGORITHMS_HPP
#define TEST_ALGORITHMS_HPP

#include <chrono>
#include <omp.h>
#include <iostream>
#include <functional>

namespace Test {
    #define CACHE_LINE_SIZE 64

    void print(size_t* arr, const size_t N);
    void sequential(size_t* arr, const size_t N);
    void optimized_parallel_padded(size_t* arr, const size_t N);
    void optimized_parallel_not_padded(size_t* arr, const size_t N);
    void omp_sol(size_t* arr, const size_t N);

    long long reportTime(
        const std::function<void(size_t* arr, const size_t N)>& benchmark, 
        const size_t N,
        bool printToConsole=true
    );
};


#endif
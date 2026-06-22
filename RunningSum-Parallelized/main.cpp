#include <omp.h>
#include <string>
#include <iomanip>
#include <iostream>
#include <functional>
#include "algorithms.hpp"

#define DEFAULT_INPUT_SIZE 100000000
#define DEFAULT_NUMBER_OF_TESTS 10
using namespace Test;

namespace Test {
    enum class OPERATIONS {
        ALL = 'a',
        AVG_TEST = 't',
        ONE_TEST = 'o'
    };
};

struct Args {
    size_t INPUT_SIZE;
    OPERATIONS operation;
    size_t numberOfTests;
};

Args init(int argc, char** argv) {
    const size_t INPUT_SIZE { argc > 1 ? std::stoull(argv[1]) : DEFAULT_INPUT_SIZE };
    OPERATIONS operation { argc > 2 ? static_cast<OPERATIONS>(argv[2][0]) : OPERATIONS::ALL };
    
    switch (operation) {
        case OPERATIONS::ALL:
        case OPERATIONS::AVG_TEST:
        case OPERATIONS::ONE_TEST:
            break;
        default:
            std::cout << "Invalid Operation\n\ta = all\n\tt = average tests\n\to = one test"
                    << "\nDefaulting to: a (all)\n";
            
            operation = OPERATIONS::ALL;
    } 

    const size_t number_of_tests { argc > 3 ? std::stoull(argv[3]) : DEFAULT_NUMBER_OF_TESTS };
    return { INPUT_SIZE, operation, number_of_tests };
}

void average_test(const size_t N, const size_t numberOfTests) {
    std::cout << "\n\033[31m-------- AVG RUN --------\033[0m\n\n";
    constexpr int nFunctions { 4 };
    constexpr int PAD        { CACHE_LINE_SIZE / sizeof(int) };

    size_t** results = new size_t*[nFunctions];
    for(int i = 0; i < nFunctions; ++i) results[i] = new size_t[PAD]();

    const std::function<void(size_t*arr, const size_t N)> funcs[nFunctions] { 
        sequential, 
        optimized_parallel_padded, 
        optimized_parallel_not_padded,
        omp_sol
    };

    for(size_t test = 0; test < numberOfTests; ++test) {
        for(int func = 0; func < nFunctions; ++func) {
            results[func][0] += reportTime(funcs[func], N, false);
        }
    }

    #pragma omp parallel for
    for(int i = 0; i < nFunctions; ++i) {
        results[i][0] /= numberOfTests;
    }

    std::cout << "Sequential:                         " << results[0][0] << " ms\n"
        << "Optimized Paralel Padded:           " << results[1][0] << " ms\n"
        << "Optimized Parallel Not Padded:      " << results[2][0] << " ms\n"
        << "OMP 5.0 Solution:                   " << results[3][0] << " ms\n";
}

void one_test(const size_t N) {
    std::cout << "\n\033[31m-------- BASIC RUN --------\033[0m\n\n";
    std::cout << "---------- Sequential ----------\n";
    reportTime(sequential, N);

    std::cout << "---------- Optimized Parallel PADDED ----------\n";
    reportTime(optimized_parallel_padded, N);

    std::cout << "---------- Optimized Parallel NOT-PADDED ----------\n";
    reportTime(optimized_parallel_not_padded, N);

    std::cout << "---------- OMP 5.0 Sol ----------\n";
    reportTime(omp_sol, N);

}

/**
 * CLI Args:
 *  1. INPUT_SIZE (defaults to DEFAULT_INPUT_SIZE (100000000) if not specified)
 *  2. Operation (defaults to all)
 *      a = all
 *      t = avg tests
 *      o = one test 
 * 3. number of tests (defaults to NUMBER_OF_TESTS (10) if not specified)
 */
int main(int argc, char** argv) {
    const auto [INPUT_SIZE, operation, numberOfTests] = init(argc, argv);
    const char* operationStr = 
        operation == OPERATIONS::ALL ? "all" : operation == OPERATIONS::AVG_TEST ? "Average" : "One Run";
    
    std::cout << "\033[32m" << std::left
        << std::setw(20) << "[Input Size]:"      << INPUT_SIZE
        << '\n'
        << std::setw(20) << "[Operation]:"       << operationStr
        << '\n'
        << std::setw(20) << "[Number of Tests]:" << numberOfTests
    << "\033[0m\n\n";

    switch(operation) {
        case OPERATIONS::AVG_TEST:
            average_test(INPUT_SIZE, numberOfTests);
            break;
        case OPERATIONS::ONE_TEST:
            one_test(INPUT_SIZE);
            break;
        default:
            one_test(INPUT_SIZE);
            average_test(INPUT_SIZE, numberOfTests); 
    }
}
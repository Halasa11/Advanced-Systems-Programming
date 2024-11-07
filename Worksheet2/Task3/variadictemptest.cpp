#include "benchmark.hpp"
#include <iostream>
#include <string>

// Sample functions with different argument types and counts
void simpleFunction() {
    // Simulate some work
    for (volatile int i = 0; i < 1000; ++i);
}

void functionWithOneArg(int n) {
    for (volatile int i = 0; i < n; ++i);
}

void functionWithTwoArgs(int n, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) {
        result += i * factor;
    }
}

void functionWithMixedArgs(int n, std::string message, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) {
        result += i * factor;
    }
    std::cout << "Message: " << message << " | Computed Result: " << result << "\n";
}

int main() {
    // Test the Benchmark class with different functions to see variadic template working
    Benchmark::printBenchmark("Simple function test", simpleFunction);
    Benchmark::printBenchmark("Function with one argument", functionWithOneArg, 5000);
    Benchmark::printBenchmark("Function with two arguments", functionWithTwoArgs, 5000, 1.5);
    Benchmark::printBenchmark("Function with mixed arguments", functionWithMixedArgs, 5000, "Testing variadic templates", 2.5);
}
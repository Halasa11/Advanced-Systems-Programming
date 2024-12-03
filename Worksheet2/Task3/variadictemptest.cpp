#include "benchmark.hpp"
#include <iostream>
#include <string>

// Sample functions with different argument types and counts
// Zero arguments
void simpleFunction() {
    // Simulate some work for loop does 1000 itterations
    for (volatile int i = 0; i < 1000; ++i); // Volatile is used to prevent the loop from being optimized away
}

// One argument of type int
void functionWithOneArg(int n) {
    for (volatile int i = 0; i < n; ++i); // For loop does user specified itterations
}

// Two arguments of different types (int, double)
void functionWithTwoArgs(int n, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) { // For loop does user specified itterations
        result += i * factor; // Factor specified by user
    }
}

// Three arguments of different types (int, string, double)
void functionWithMixedArgs(int n, std::string message, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) { // For loop does user specified itterations
        result += i * factor; // Factor specified by user
    }
    std::cout << "Message: " << message << " | Computed Result: " << result << "\n"; // Message specified by the user
}

int main() {
    // Test the Benchmark class with different functions to see variadic template working
    Benchmark::printBenchmark("Simple function test", simpleFunction);
    Benchmark::printBenchmark("Function with one argument", functionWithOneArg, 5000); // Specification of user
    Benchmark::printBenchmark("Function with two arguments", functionWithTwoArgs, 5000, 1.5); // Specification of user
    Benchmark::printBenchmark("Function with mixed arguments", functionWithMixedArgs, 5000, "Testing variadic templates", 2.5); // Specification of user
}

// cd ~/asp-year3/Worksheet2/Task3
// clang++ -o testTEMP variadictemptest.cpp
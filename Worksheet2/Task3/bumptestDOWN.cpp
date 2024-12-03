#include "benchmark.hpp"
#include "bumpallocatorDOWN.hpp"
#include <iostream>
#include <vector>

void test1() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB

    // Test 1: Lots of small allocations (e.g., allocating 1 int at a time)
    for (int i = 0; i < 1000; ++i) { // 1000 itterations 1 integer a time
        allocator.alloc<int>(1); // Allocate space for a single int
    }
}

void test2() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB

    // Test 2: Fewer, larger allocations (e.g., allocating 100 ints at a time)
    for (int i = 0; i < 1000; ++i) { // 1000 itterations 100 integers a time
        allocator.alloc<int>(100); // Allocate space for 100 ints
    }
}

void test3(){
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB

    // Test 3: Mixed allocation sizes
    for (int i = 0; i < 1000; ++i) { // 1000 itterations
        if (i % 2 == 0) { // first itteration 50 integers in one allocation, second 1 integer allocated
            allocator.alloc<int>(50); // Allocate 50 ints
        } else {
            allocator.alloc<int>(1);  // Allocate 1 int
        }
    }
}

void test4() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB

    // Test 4: Large single allocation
    int* largeAlloc = allocator.alloc<int>(1024 * 256); // Allocate a large block of 262144 ints which are 262144 * 4 = 1024 * 1024 bytes, ie. 1MB
}

int main() {
    // Benchmark small allocations
    Benchmark::printBenchmark("Downward Allocator, Test 1 small allocations", test1);

    // Benchmark medium allocations
    Benchmark::printBenchmark("Downward Allocator, Test 2 larger allocations", test2);

    // Benchmark mixed allocations
    Benchmark::printBenchmark("Downward Allocator, Test 3 mixed allocations", test3);

    // Benchmark large allocation
    Benchmark::printBenchmark("Downward Allocator, Test 4 large allocation", test4);

    return 0;
}

// cd ~/asp-year3/Worksheet2/Task3
// clang++ -o3 -std=c++17 -o testDOWN bumpallocatorDOWN.cpp  bumptestDOWN.cpp -I.
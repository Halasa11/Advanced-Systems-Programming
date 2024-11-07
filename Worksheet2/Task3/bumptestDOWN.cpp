#include "benchmark.hpp"
#include "bumpallocator.hpp"
#include <iostream>
#include <vector>

void test1() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024, true); // 1 MB bumpDown = true

    // Test 1: Lots of small allocations (e.g., allocating 1 int at a time)
    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(1); // Allocate space for a single int
    }
    allocator.dealloc(); // Reset allocator
}

void test2() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024, true); // 1 MB bumpDown = true

    // Test 2: Fewer, larger allocations (e.g., allocating 100 ints at a time)
    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(100); // Allocate space for 100 ints
    }
    allocator.dealloc(); // Reset allocator
}

void test3(){
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024, true); // 1 MB bumpDown = true

    // Test 3: Mixed allocation sizes
    for (int i = 0; i < 1000; ++i) {
        if (i % 2 == 0) {
            allocator.alloc<int>(50); // Allocate 50 ints
        } else {
            allocator.alloc<int>(1);  // Allocate 1 int
        }
    }
    allocator.dealloc(); // Reset allocator
}

void test4() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024, true); // 1 MB bumpDown = true

    // Test 4: Large single allocation
    int* largeAlloc = allocator.alloc<int>(1024 * 256); // Allocate a large block of 256k ints
    allocator.dealloc(); // Reset allocator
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
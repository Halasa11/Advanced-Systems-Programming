#include "bumpallocator.hpp"
#include <chrono>
#include <iostream>
#include <thread>

void some_function() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB

    // Test 1: Lots of small allocations (e.g., allocating 1 int at a time)
    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(1); // Allocate space for a single int
    }
    allocator.dealloc(); // Reset allocator

    // Test 2: Fewer, larger allocations (e.g., allocating 100 ints at a time)
    for (int i = 0; i < 100; ++i) {
        allocator.alloc<int>(100); // Allocate space for 100 ints
    }
    allocator.dealloc(); // Reset allocator

    // Test 3: Mixed allocation sizes
    for (int i = 0; i < 500; ++i) {
        if (i % 2 == 0) {
            allocator.alloc<int>(50); // Allocate 50 ints
        } else {
            allocator.alloc<int>(1);  // Allocate 1 int
        }
    }
    allocator.dealloc(); // Reset allocator

    // Test 4: Large single allocation
    int* largeAlloc = allocator.alloc<int>(1024 * 256); // Allocate a large block of 256k ints
    if (largeAlloc == nullptr) {
        std::cout << "Failed to allocate large block\n";
    }
    allocator.dealloc();
}

int main() {
    using std::chrono::high_resolution_clock;
    using std::chrono::duration_cast;
    using std::chrono::duration;
    using std::chrono::milliseconds;

    auto t1 = high_resolution_clock::now();
    some_function();
    auto t2 = high_resolution_clock::now();

    /* Getting number of milliseconds as an integer. */
    auto ms_int = duration_cast<milliseconds>(t2 - t1);

    /* Getting number of milliseconds as a double. */
    duration<double, std::milli> ms_double = t2 - t1;

    std::cout << ms_int.count() << "ms\n";
    std::cout << ms_double.count() << "ms\n";

    return 0;
}
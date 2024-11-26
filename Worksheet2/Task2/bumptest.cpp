#include "bumpallocator.hpp"

#include "simpletest/simpletest.h"

using namespace std;

char const * groups [] = {
    "Bump"
};

// Check edge cases using (int), allocating exactly the remaining memory
DEFINE_TEST_G(BumpTestl, Bump) {
    BumpAllocator bumper(20 * sizeof(int));

    int * x = bumper.alloc<int> (10);
    TEST_MESSAGE(x != nullptr, "Failed to allocate!!!!");

    int * y = bumper.alloc<int> (10);
    TEST_MESSAGE(y != nullptr, "Failed to allocate!!!!");

    int * z = bumper.alloc<int> (10);
    TEST_MESSAGE(z == nullptr, "Should have failed to allocate!!!!");
}

// Check edge cases using different types (double, char, int), allocating exactly the remaining memory.
DEFINE_TEST_G(BumpBoundaryTest, Bump) {
    BumpAllocator bumper(40); // Allocate a total of 40 bytes

    double* a = bumper.alloc<double>(2); // Allocates 16 bytes (2 doubles * 8 bytes).
    TEST_MESSAGE(a != nullptr, "Failed to allocate 16 bytes!!!!");

    int* b = bumper.alloc<int>(4); // Allocates 16 bytes (4 ints * 4 bytes).
    TEST_MESSAGE(b != nullptr, "Failed to allocate 16 bytes!!!!");

    char* c = bumper.alloc<char>(8); // Allocates the remaining 8 bytes.
    TEST_MESSAGE(c != nullptr, "Failed to allocate exactly remaining memory!!!!");

    char* d = bumper.alloc<char>(1); // Should fail as no memory is left.
    TEST_MESSAGE(d == nullptr, "Should have failed to allocate!!!!");
}

// Test for intializing as int and allocating for char and double
// Test for using deallocator
DEFINE_TEST_G(BumpResetTest, Bump) {
    BumpAllocator bumper(10 * sizeof(int)); // Allocate a total of 40 bytes.

    char* a = bumper.alloc<char>(20);
    TEST_MESSAGE(a != nullptr, "Failed to allocate 20 bytes!!!!");

    bumper.dealloc(); // Reset the allocator.

    double* b = bumper.alloc<double>(5); // Allocate the entire block.
    TEST_MESSAGE(b != nullptr, "Failed to allocate after reset!!!!");
}

// Test with one Large Allocation
DEFINE_TEST_G(BumpLargeAllocationTest, Bump) {
    BumpAllocator bumper(120);

    int* a = bumper.alloc<int>(30); // Requests 120 bytes.
    TEST_MESSAGE(a != nullptr, "Failed to allocate 120 bytes!!!!");
}

// Test Sequential Allocations
DEFINE_TEST_G(BumpSequentialTest, Bump) {
    BumpAllocator bumper(50);

    for (int i = 0; i < 10; ++i) {
        char* c = bumper.alloc<char>(5); // 5 bytes per allocation.
        TEST_MESSAGE(c != nullptr, "Failed to allocate 5 bytes!!!!");
    }

    char* d = bumper.alloc<char>(1); // Should fail as no memory is left.
    TEST_MESSAGE(d == nullptr, "Should have failed to allocate!!!!");
}

int main() {
    bool pass = true;

    for (auto group : groups) {
        pass &= TestFixture::ExecuteTestGroup(group, TestFixture::Verbose);
    }

    return pass ? 0 : 1;
}
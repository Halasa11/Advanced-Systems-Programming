#include "bumpallocator.hpp"
#include <chrono>
/* Only needed for the sake of this example. */
#include <iostream>
#include <thread>

// prototype of function we want to benchmark
void some_function(){
    BumpAllocator allocator(100);
    
    // Allocate memory for 5 integers
    int* intPtr = allocator.alloc<int>(5); // 20 bytes
    if (intPtr) { // Check if intPtr does not equal nullptr
        for (int i = 0; i < 5; ++i) {
            intPtr[i] = i + 1;  // Use the allocated memory
        }

        // Print allocated integers
        std::cout << "Allocated integers: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << intPtr[i] << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate integers." << std::endl;
    }

    allocator.printStatus();

    // Allocate memory for 10 chars
    char* charPtr = allocator.alloc<char>(10); // 10 bytes
    if (charPtr) { // Check if charPtr does not equal nullptr
        std::strcpy(charPtr, "hello");
        std::cout << "Allocated chars: " << charPtr << std::endl;
    } else {
        std::cout << "Not enough memory to allocate chars." << std::endl;
    }

    allocator.printStatus();

    // Attempt to allocate more memory than available
    double* doublePtr = allocator.alloc<double>(10);  // 80 bytes not enough memory
    if (!doublePtr) { // Check if doublePtr == nullptr
        std::cout << "Failed to allocate memory for doubles as expected." << std::endl;
    }

    allocator.printStatus();

    // Deallocate memory
    allocator.dealloc();
    std::cout << "After deallocation:" << std::endl;
    allocator.printStatus();

    // Allocate again after restting the memory to verify successful reuse of memory
    double* _doublePtr = allocator.alloc<double>(12); // 96 bytes
    if (_doublePtr) { // Check if _doublePtr does not equal nullptr
        for (int i = 0; i < 12; ++i){
            _doublePtr[i] = i + 1;
        }

        // Print allocated doubles
        std::cout << "Allocated doubles after reset: ";
        for (int i = 0; i < 12; ++i) {
            std::cout << _doublePtr[i] << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate doubles." << std::endl;
    }

    allocator.printStatus();

    // Allocate memory for an integer to fill up the memory perfectly
    int* _intPtr = allocator.alloc<int>(1); // 4 bytes
    if (_intPtr) { // Check if intPtr does not equal nullptr
        _intPtr[0] = 1;

        // Print allocated integer
        std::cout << "Allocated integer after reset: " << _intPtr[0] << std::endl;
        
    } else {
        std::cout << "Not enough memory to allocate integer." << std::endl;
    }

    allocator.printStatus();

    // Deallocate memory
    allocator.dealloc();
    std::cout << "After deallocation:" << std::endl;
    allocator.printStatus();
};

int main(){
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
};
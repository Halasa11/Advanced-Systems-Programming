#include "bumpallocator.hpp"

int main() {
    // Create bump allocator with 100 bytes of memory
    BumpAllocator allocator(100);
    
    // Allocate memory for 5 integers
    int* intPtr = allocator.alloc<int>(5); // 20 bytes
    if (intPtr) { // Check if intPtr does not equal nullptr
        for (int i = 0; i < 5; ++i) {
            intPtr[i] = i + 1;  // Use the allocated memory to put five integers in it
        }

        // Print allocated integers
        std::cout << "Allocated integers: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << intPtr[i] << " "; // Print them through intPtr
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate integers." << std::endl; // Error message in terminal
    }

    allocator.printStatus(); // Call the print function from the class

    // Allocate memory for 10 chars
    char* charPtr = allocator.alloc<char>(10); // 10 bytes
    if (charPtr) { // Check if charPtr does not equal nullptr
        std::strcpy(charPtr, "helloworld"); // Put the string in the allocated memory
        std::cout << "Allocated chars: " << charPtr << std::endl; // Print the allocated memory
    } else {
        std::cout << "Not enough memory to allocate chars." << std::endl; // Error message in terminal
    }

    allocator.printStatus(); // Call the print function from the class

    // Attempt to allocate more memory than available
    double* doublePtr = allocator.alloc<double>(10);  // 80 bytes not enough memory
    if (!doublePtr) { // Check if doublePtr == nullptr
        std::cout << "Failed to allocate memory for doubles as expected." << std::endl; // Expected error message in terminal
    }

    allocator.printStatus(); // Call the print function from the class

    // Deallocate memory
    allocator.dealloc(); // Decrements the allocation counter by one
    allocator.dealloc(); // Deallocates memory and resets the pointer to the start of memory and the allocated variable to zero
    std::cout << "After two deallocations (reset):" << std::endl;
    allocator.printStatus(); // Call the print function from the class

    // Allocate again after restting the memory to verify successful reuse of memory
    double* _doublePtr = allocator.alloc<double>(12); // 96 bytes
    if (_doublePtr) { // Check if _doublePtr does not equal nullptr
        for (int i = 0; i < 12; ++i){ // Loop 12 times
            _doublePtr[i] = i + 1; // Assign 12 doubles to the allocated space
        }

        // Print allocated doubles
        std::cout << "Allocated doubles after reset: ";
        for (int i = 0; i < 12; ++i) {
            std::cout << _doublePtr[i] << " "; // Print the doubles from the allocated space
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate doubles." << std::endl; // Error message in terminal
    }

    allocator.printStatus(); // Call the print function from the class

    // Allocate memory for an integer to fill up the memory perfectly
    int* _intPtr = allocator.alloc<int>(1); // 4 bytes
    if (_intPtr) { // Check if intPtr does not equal nullptr
        _intPtr[0] = 1; // Put the integer one in the allocated space

        // Print allocated integer
        std::cout << "Allocated integer after reset: " << _intPtr[0] << std::endl;
        
    } else {
        std::cout << "Not enough memory to allocate integer." << std::endl; // Error message in terminal
    }

    allocator.printStatus(); // Call the print function from the class

    // Deallocate memory
    allocator.dealloc(); // Decrements the allocation counter by one
    allocator.dealloc(); // Deallocates memory and resets the pointer to the start of memory and the allocated variable to zero
    std::cout << "After two deallocations (reset):" << std::endl;
    allocator.printStatus(); // Call the print function from the class
    
    return 0;
}

// cd ~/asp-year3/Worksheet2/Task1
// clang++ -o test bumpallocator.cpp bumptest.cpp
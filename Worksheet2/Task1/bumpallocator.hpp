#include <iostream>
#include <new>     // for std::bad_alloc
#include <cstring> // for std::memset

class BumpAllocator {
    char* memoryStart;  // Start of the memory block
    char* currentPtr;   // Current pointer in the block
    size_t totalSize;   // Total size of the block
    size_t allocated;   // Currently allocated memory size

public:
    explicit BumpAllocator(size_t size); // Constructor to allocate a specific block of memory
    ~BumpAllocator(); // Destructor to free the memory block

    // Template function to allocate memory for N objects of type T
    template <typename T>
    T* alloc(size_t count = 1);

    void dealloc();  // Function to reset the allocator (deallocates all memory)
    size_t availableMemory() const; // Helper function to get the remaining memory
    void printStatus() const; // Helper function to print current allocation state
};

#include "bumpallocator.tpp"
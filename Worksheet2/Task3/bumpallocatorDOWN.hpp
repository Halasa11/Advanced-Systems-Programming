#include <iostream>
#include <cstring> // for std::memset

class BumpAllocator {
    char* memoryStart; // Start of the memory block
    char* currentPtr; // Current pointer in the block
    size_t totalSize; // Total size of the block
    size_t allocated; // Currently allocated memory size
    size_t allocationCounter = 0; // Number of active allocations

public:
    explicit BumpAllocator(size_t size); // Constructor to allocate a specific block of memory
    ~BumpAllocator(); // Destructor to free the memory block

    template <typename T> // Template function to allocate memory for N objects of type T
    T* alloc(size_t count = 1){
        size_t requiredSize = count * sizeof(T); // Total size for requested allocation
        size_t alignment = alignof(T); // Alignment requirement for type T

        std::uintptr_t rawAddress = reinterpret_cast<std::uintptr_t>(currentPtr - requiredSize); // Subtract required size from the current pointer
        std::uintptr_t alignedAddress = rawAddress & ~(alignment - 1); // Align the address downward
        size_t padding = rawAddress - alignedAddress; // Calculate the padding added due to alignment

        // Check if there is enough available memory
        if (allocated + requiredSize + padding > totalSize) {
            return nullptr; // Not enough memory
        }

        currentPtr = reinterpret_cast<char*>(alignedAddress); // Move current pointer to alligned address (move downward)
        allocated += requiredSize + padding; // Update the allocated size
        allocationCounter ++; // Increase the counter by one to keep track of allocations made

        return reinterpret_cast<T*>(currentPtr); // Return assigning the current pointer to the requested type
    }

    void dealloc(); // Function to reset the allocator (deallocates all memory)
    size_t availableMemory() const; // Helper function to get the remaining memory
    void printStatus() const; // Helper function to print current allocation state
};
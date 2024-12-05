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
    T* alloc(size_t count = 1) { // Sets default allocation to one
        size_t requiredSize = count * sizeof(T); // Total size for requested allocation, multiply the size of the type of variable the user allocated with how many they allocated
        size_t alignment = alignof(T);

        std::uintptr_t rawAddress = reinterpret_cast<std::uintptr_t>(currentPtr); // Convert current pointer address to integer for calculations
        std::uintptr_t alignedAddress = (rawAddress + alignment - 1) & ~(alignment - 1); // Calculate the aligned address for the required type
        size_t padding = alignedAddress - rawAddress; // Calculate the amount of padding (extra space) needed to align the address correctly. 

        // Check if there is enough available memory for the alligned block
        if (allocated + requiredSize + padding > totalSize) {
            return nullptr; // Not enough memory
        }

        char* alignedPtr = reinterpret_cast<char*>(alignedAddress); // Convert / Assign the aligned address (stored as an integer) back to a pointer of type `char*` so that it behaves like a pointer again
        currentPtr = alignedPtr + requiredSize; // Move pointer forward by required size and the alignment
        allocated += requiredSize + padding; // Update the allocated size
        allocationCounter ++; // Increase the counter by one to keep track of allocations made

        return reinterpret_cast<T*>(alignedPtr); // Return assigning the aligned pointer to the requested type
    }

    void dealloc();  // Function to reset the allocator (deallocates all memory)
    size_t availableMemory() const; // Helper function to get the remaining memory
    void printStatus() const; // Helper function to print current allocation state
};
#include <iostream>
#include <new> // for std::bad_alloc
#include <cstring> // for std::memset

class BumpAllocator {
    char* memoryStart; // Start of the memory block
    char* currentPtr; // Current pointer in the block
    size_t totalSize; // Total size of the block
    size_t allocated; // Currently allocated memory size
    bool bumpDown; // Flag to determine the bumping direction

public:
    explicit BumpAllocator(size_t size, bool bumpDown = false); // Constructor to allocate a specific block of memory with direction
    ~BumpAllocator(); // Destructor to free the memory block

    template <typename T> // Template function to allocate memory for N objects of type T
    T* alloc(size_t count = 1){
        size_t requiredSize = count * sizeof(T); // Total size for requested allocation
        T* result = nullptr; // Declare result here so it’s accessible later

        // Check if bumpDown == true
        if (bumpDown){
            // Check if there is enough available memory in the appropriate direction
            if (allocated + requiredSize > totalSize) {
                return nullptr; // Not enough memory
            }

            result = reinterpret_cast<T*>(currentPtr - requiredSize); // Assign current pointer to the requested type (move downward)
            currentPtr -= requiredSize; // Move pointer backward by required size

        } else {
            // Check if there is enough available memory in the appropriate direction
            if (allocated + requiredSize > totalSize) {
                return nullptr; // Not enough memory
            }

            result = reinterpret_cast<T*>(currentPtr); // Assign current pointer to the requested type (move upward)
            currentPtr += requiredSize; // Move pointer forward by required size
        }
        allocated += requiredSize; // Update the allocated size
        return result;
    }

    void dealloc(); // Function to reset the allocator (deallocates all memory)
    size_t availableMemory() const; // Helper function to get the remaining memory
    void printStatus() const; // Helper function to print current allocation state
};
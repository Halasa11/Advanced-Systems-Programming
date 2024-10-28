#include <iostream>

template <typename T> // Template function to allocate memory for N objects of type T
T* BumpAllocator::alloc(size_t count) {
    size_t requiredSize = count * sizeof(T);  // Total size for requested allocation

    // Check if there is enough available memory
    if (allocated + requiredSize > totalSize) {
        return nullptr;  // Not enough memory
    }

    T* result = reinterpret_cast<T*>(currentPtr);  // Assign current pointer to the requested type
    currentPtr += requiredSize;  // Move pointer forward by required size
    allocated += requiredSize;   // Update the allocated size

    return result;
}
#include "bumpallocatorUP.hpp"

// Constructor implementation
BumpAllocator::BumpAllocator(size_t size) : totalSize(size), allocated(0) {
    memoryStart = new char[size]; // Allocate memory block
    currentPtr = memoryStart; // Intialize pointer at the start of the memory for bumping upwards
    std::memset(memoryStart, 0, size); // Initialize memory to zero
}

// Destructor implementation
BumpAllocator::~BumpAllocator() {
    delete[] memoryStart;
}

// dealloc function implementation
void BumpAllocator::dealloc(){
    // No deallocation for singular blocks as a bump allocator can only free memory at once
    if (allocationCounter > 0) {
            allocationCounter--;
        }
    // Reset when all allocations are freed
    if (allocationCounter == 0) {
        currentPtr = memoryStart; // Reset pointer to the beginning of the block
        allocated = 0; // Reset allocated size to zero
    }
}

// availableMemory function implementation
size_t BumpAllocator::availableMemory() const {
    return totalSize - allocated;
}

// printStatus function implementation
void BumpAllocator::printStatus() const {
    std::cout << "Total Size: " << totalSize 
              << ", Allocated: " << allocated 
              << ", Available: " << availableMemory() 
              << ", Counter: " << allocationCounter << std::endl;
}
#include "bumpallocator.hpp"

// Constructor implementation takes in size of the bumper the user wants to create
BumpAllocator::BumpAllocator(size_t size) : totalSize(size), allocated(0) {
    memoryStart = new char[size]; // Allocate memory block size the user gave is saved in memoryStart
    currentPtr = memoryStart; // Assign the current pointer to the start of the memory
    std::memset(memoryStart, 0, size); // Initialize memory to zero
}

// Destructor implementation
BumpAllocator::~BumpAllocator() {
    delete[] memoryStart; // Delete the bumper
}

// Deallocation function implementation
void BumpAllocator::dealloc(){
    // No deallocation for singular blocks as a bump allocator can only free memory at once
    if (allocationCounter > 0) { // If the allocation counter is more than zero
            allocationCounter--; // Decrements by one
        }
    // Reset when all allocations are freed
    if (allocationCounter == 0) { // If the allocation counter is zero
        currentPtr = memoryStart; // Reset pointer to the beginning of the block
        allocated = 0; // Reset allocated size to zero
    }
}

// availableMemory function implementation
size_t BumpAllocator::availableMemory() const {
    return totalSize - allocated; // returns how much memory is available to be used by subtracting what is used from the whole memory
}

// printStatus function implementation
void BumpAllocator::printStatus() const {
    std::cout << "Total Size: " << totalSize 
              << ", Allocated: " << allocated 
              << ", Available: " << availableMemory() 
              << ", Counter: " << allocationCounter << std::endl;
}
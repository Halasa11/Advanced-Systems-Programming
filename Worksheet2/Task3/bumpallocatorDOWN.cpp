#include "bumpallocator.hpp"

// Constructor implementation
BumpAllocator::BumpAllocator(size_t size, bool bumpDownFlag) : totalSize(size), allocated(0), bumpDown(bumpDownFlag) {
    memoryStart = new char[size]; // Allocate memory block
    currentPtr = memoryStart + size; // Start pointer from the end of the block for downward bump
    std::memset(memoryStart, 0, size); // Initialize memory to zero
}

// Destructor implementation
BumpAllocator::~BumpAllocator() {
    delete[] memoryStart;
}

// dealloc function implementation
void BumpAllocator::dealloc(){
    currentPtr = memoryStart + totalSize; // Reset pointer to the end of the block
    allocated = 0; // Reset allocated size to zero
}

// availableMemory function implementation
size_t BumpAllocator::availableMemory() const {
    return totalSize - allocated;
}

// printStatus function implementation
void BumpAllocator::printStatus() const {
    std::cout << "Total Size: " << totalSize 
              << ", Allocated: " << allocated 
              << ", Available: " << availableMemory() << std::endl;
}
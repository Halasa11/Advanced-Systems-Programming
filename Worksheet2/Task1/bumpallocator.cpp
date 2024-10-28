#include "bumpallocator.hpp"

// Constructor implementation
BumpAllocator::BumpAllocator(size_t size) : totalSize(size), allocated(0) {
    memoryStart = new char[size];  // Allocate memory block
    currentPtr = memoryStart;
    std::memset(memoryStart, 0, size); // Initialize memory to zero
}

// Destructor implementation
BumpAllocator::~BumpAllocator() {
    delete[] memoryStart;
}

// Dealloc function implementation
void BumpAllocator::dealloc(){
    currentPtr = memoryStart;  // Reset pointer to the beginning of the block
    allocated = 0;             // Reset allocated size to zero
}

// availableMemory function implementation
size_t BumpAllocator::availableMemory() const {
    return totalSize - allocated;
}

// printStatus function implementation
void BumpAllocator::printStatus() const {
    std::cout   << "Total Size: " << totalSize 
                << ", Allocated: " << allocated 
                << ", Available: " << availableMemory() << std::endl;
}
#include "bumpallocator.hpp"

// Constructor implementation
BumpAllocator::BumpAllocator(size_t size, bool bumpDownFlag) : totalSize(size), allocated(0), bumpDown(bumpDownFlag) {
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
    currentPtr = memoryStart; // Reset pointer to the beginning of the block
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
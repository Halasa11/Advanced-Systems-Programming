# Worksheet 2 Heap Allocators

### Prerequisites

- C++17 compatible compiler (e.g., g++ or clang++)
- SimpleTest framework (included as a submodule)

### Installation

1. Clone the repository to your local machine:

```bash
git clone https://gitlab.uwe.ac.uk/o2-halasa/asp-year3.git
```
2. Initialize and update the SimpleTest submodule:

```bash
git submodule init
```

```bash
git submodule update
```

### Project Structure

Here is how Worksheet2 file is organized:

```
Worksheet2/
│
├── Task1/
│   ├── bumpallocator.cpp      Implementation file for the BumpAllocator class
│   ├── bumpallocator.hpp      Header file defining the BumpAllocator class for Task 1
│   └── bumptest.cpp           Test file demonstrating Task 1 functionality
│
├── Task2/
│   ├── simpletest/            Simpletest framework file, includes header implementation and Readme.md files
│   ├── bumpallocator.cpp      Implementation file for the BumpAllocator class
│   ├── bumpallocator.hpp      Header file defining the BumpAllocator class for Task 2
│   └── bumptest.cpp           Test file demonstrating Task 2 functionality
│
├── Task3/
│   ├── benchmark.hpp          Header file defining and implementing the Benchmark variadic template class for Task 3
│   ├── bumpallocatorDOWN.cpp  Implementation file for the BumpAllocator class to bump down
│   ├── bumpallocatorDOWN.hpp  Header file defining the BumpAllocator class to bump down for Task 3
│   ├── bumpallocatorUP.cpp    Implementation file for the BumpAllocator class to bump up
│   ├── bumpallocatorUP.hpp    Header file defining the BumpAllocator class to bump up for Task 3
│   ├── bumptestDOWN.cpp       Test file benchmarking the bump down implementation
│   ├── bumptestUP.cpp         Test file benchmarking the bump up implementation
│   └── variadictemptest.cpp   Test file demonstrating the Benchmark variadic template class functionality
│
└── README.md                  Project documentation and reflections
```

## Task 1

This task explores bump allocators (also known as stack allocators) as a type of heap allocator. It allocates memory linearly and only keeps track of the number of allocated bytes and the number of allocations. It is only useful in very specific use cases because it has a severe limitation: it can only free all memory at once.

### Building and running

Go to the directory of worksheet 2 task 1

```bash
cd ~/asp-year3/Worksheet2/Task1
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test bumpallocator.cpp bumptest.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

There are 3 files for this task one header file `bumpallocator.hpp` which has the declaration of the `BumpAllocator` class with its functions, and has a template class in it, it also has all the includes the other files need to make it simpler. The second file which is the same name as the header file but is .cpp `bumpallocator.cpp` has all the functionality (implementation) of the declared functions in the header file. The last file `bumptest.cpp` includes the tests of the class for the task.

I will explain the public functions in the implementation file. The main things added to the header file are 4 private variables.

```c++
class BumpAllocator {
    char* memoryStart; // Start of the memory block
    char* currentPtr; // Current pointer in the block
    size_t totalSize; // Total size of the block
    size_t allocated; // Currently allocated memory size
    size_t allocationCounter = 0; // Number of active allocations
```

- `char* memoryStart;` This is a pointer used to represent the starting address of the memory block allocated for the heap. So it acts as the base of the memory buffer where allocations will be made, this essentialy creates space for the heap

- `char* currentPtr;` This pointer moves along the allocated space to mark where the next allocation will start. Each time an allocation is made, this pointer moves forward by the required size (depending on what the allocation is).

- `size_t totalSize;` This variable holds the total size of the memory block allocated for the bump allocator. It defines the maximum amount of memory available to allocate.

- `size_t allocated;` This variable tracks how much memory has already been allocated from the start of the memory block. Each time an allocation is made, it increases by the size of that allocation. When it exceeds `totalSize` it returns a `nullptr`.

- `size_t allocationCounter = 0;` This variable is intialized to zero and it tracks how many allocations have been made from the start of the block. Each time an allocation is made it is incemented by 1. This is used for deallocation, only when the counter is equal to zero memory is reset.

```c++
// Constructor implementation
BumpAllocator::BumpAllocator(size_t size) : totalSize(size), allocated(0) {
    memoryStart = new char[size]; // Allocate memory block
    currentPtr = memoryStart;
    std::memset(memoryStart, 0, size); // Initialize memory to zero
}
```

This is the constructor to the `BumpAllocator` class it initailizes `totalSize` member to `size` and `allocated` to 0. It takes in one argument which is `size` this basically means when the class is called a size for the allocator has to be given. This size is saved in `memoryStart` which the variable in the private part of the class. `currentPtr` is set to `memoryStart` which means it starts allocating from the start of the allocation. Memory is intialized to zero to ensure that all bytes in the allocated block start as zero, which can prevent unintended behaviors due to residual data.

```c++
// Destructor implementation
BumpAllocator::~BumpAllocator() {
    delete[] memoryStart;
}
```

In the destructor `delete[]` opperator gets called to `memoryStart`, to release the entire block of memory that was initially allocated. This is automatically called when a BumpAllocator instance goes out of scope or is explicitly deleted.

```c++
template <typename T> // Template function to allocate memory for N objects of type T
T* alloc(size_t count = 1) { // Sets default allocation to one
    size_t requiredSize = count * sizeof(T); // Total size for requested allocation, multiply the size of the type of variable the user allocated with how many they allocated
    size_T alignment = alignof(T);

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
```

The template class is created in the header file. The reason a template class is made in this bump allocator is to make it flexible and type-safe, allowing it to allocate memory for any type specified by `T` like `int` , `double` , `char` without modifying the code. At the start `alloc` function is called and it specifies how many instances of type `T` it should allocate, if the user did not specify then a default of `size_t count = 1` (1) is given, the function returns an aligned pointer of type `T`. The function calculates the required memory size based on `T`'s size `(count * sizeof(T))`. Manual alignment is done where `alignof(T) - 1` is added to the raw address of the current pointer to ensure rounding up to the next aligned address and lower bits are cleared. This ensures memory is aligned correctly for the data type being stored, helping prevent misaligned memory accesses. A check is made to see if there is enough memory, by adding the the padding space for alignment (where the raw address is subtracted from the alignment address) and the already allocated memory to the required memory for this call and checking if it is larger than the `totalSize` (which the private variable in the `BumpAllocator` class), if so, it returns `nullptr`; otherwise, the memory block requested by the user gets allocated with respect to alignment space and the pointer moves to the new location after allocation, and `allocationCounter` gets incremented to specify an allocation has been made.

```c++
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
```

This method first checks if any allocations have been made by checking if `allocationCounter` is larger than zero if it is, it get decremented by one. This method also checks if the counter is equal to zero if it is, only then it resets the allocator’s internal state, allowing reuse of the allocated memory. It resets the `currentPtr` to `memoryStart` and sets `allocated` to zero, effectively marking all previous allocations as unused.

```c++
// availableMemory function implementation
size_t BumpAllocator::availableMemory() const {
    return totalSize - allocated;
}
```
This method returns the available memory at any time the user calls it, this is done by returning the value of the subtraction of the `allocated` memory from the `totalSize`.

```c++
// printStatus function implementation
void BumpAllocator::printStatus() const {
    std::cout << "Total Size: " << totalSize 
              << ", Allocated: " << allocated 
              << ", Available: " << availableMemory() 
              << ", Counter: " << allocationCounter << std::endl;
}
```

This is the print function of the class and it outputs the the total size of the allocation and how much of that size is allocated (used) and how much memory is available to be allocated and how many allocations have been made.

### Expected output of task 1

The last file which is the testing file, which looks like this:

```c++
#include "bumpallocator.hpp"

int main() {
    // Create bump allocator with 100 bytes of memory
    BumpAllocator allocator(100);
    
    // Allocate memory for 5 integers
    int* intPtr = allocator.alloc<int>(5); // 20 bytes
    if (intPtr) { // Check if intPtr does not equal nullptr
        for (int i = 0; i < 5; ++i) {
            intPtr[i] = i + 1;  // Use the allocated memory
        }

        // Print allocated integers
        std::cout << "Allocated integers: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << intPtr[i] << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate integers." << std::endl;
    }

    allocator.printStatus();

    // Allocate memory for 10 chars
    char* charPtr = allocator.alloc<char>(10); // 10 bytes
    if (charPtr) { // Check if charPtr does not equal nullptr
        std::strcpy(charPtr, "helloworld");
        std::cout << "Allocated chars: " << charPtr << std::endl;
    } else {
        std::cout << "Not enough memory to allocate chars." << std::endl;
    }

    allocator.printStatus();

    // Attempt to allocate more memory than available
    double* doublePtr = allocator.alloc<double>(10);  // 80 bytes not enough memory
    if (!doublePtr) { // Check if doublePtr == nullptr
        std::cout << "Failed to allocate memory for doubles as expected." << std::endl;
    }

    allocator.printStatus();

    // Deallocate memory
    allocator.dealloc();
    allocator.dealloc();
    std::cout << "After two deallocations (reset):" << std::endl;
    allocator.printStatus();

    // Allocate again after restting the memory to verify successful reuse of memory
    double* _doublePtr = allocator.alloc<double>(12); // 96 bytes
    if (_doublePtr) { // Check if _doublePtr does not equal nullptr
        for (int i = 0; i < 12; ++i){
            _doublePtr[i] = i + 1;
        }

        // Print allocated doubles
        std::cout << "Allocated doubles after reset: ";
        for (int i = 0; i < 12; ++i) {
            std::cout << _doublePtr[i] << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Not enough memory to allocate doubles." << std::endl;
    }

    allocator.printStatus();

    // Allocate memory for an integer to fill up the memory perfectly
    int* _intPtr = allocator.alloc<int>(1); // 4 bytes
    if (_intPtr) { // Check if intPtr does not equal nullptr
        _intPtr[0] = 1;

        // Print allocated integer
        std::cout << "Allocated integer after reset: " << _intPtr[0] << std::endl;
        
    } else {
        std::cout << "Not enough memory to allocate integer." << std::endl;
    }

    allocator.printStatus();

    // Deallocate memory
    allocator.dealloc();
    allocator.dealloc();
    std::cout << "After two deallocations (reset):" << std::endl;
    allocator.printStatus();
    
    return 0;
}
```

In this test file a bump allocator of size 100 bytes is created and the I allocated 5 integers to it and printed the integers and printed the status of the allocator then I allocated 10 charecters and printed them and printed the status of the allocator then I allocated 10 doubles which do not fit in the allocation with all of the previous allocations so it prints a fail message and I printed the status of the allocator then I called the deallocator function twice to decrement the counter by two and reset the bumper, then I try to allocate memory again to the bump to see if the deallocator function worked so I allocate 12 doubles and then print the status of the allocator and after that I allocate 1 integer and print the status which should be that the allocator is full all 100 bytes of storage are used. Finally, I dealocate twice to reset the memory and print the status of the allocator.

Here is the output of the file:

![Task 1 output](task1.png)

### Reflection on the test results

1. Initial Memory Allocation and Status Tracking:

The first allocation of five integers (20 bytes) confirmed that the allocator correctly allocates memory and tracks usage. Printing the allocated integers verified that the allocated memory could be successfully accessed and used. The status function correctly reported the total size, allocated memory, and available space, reinforcing confidence in the allocator's internal tracking logic.

2. Handling of Different Data Types:

Next, 10 characters (10 bytes) were allocated. The successful allocation and correct printing of the characters demonstrated the allocator's versatility in handling different data types. This test also reaffirmed that the allocator can manage varying sizes of memory chunks without fragmentation issues.

3. Attempting to Allocate Beyond Capacity:

The test intentionally attempted to allocate memory for 10 doubles (80 bytes), which exceeded the available space (70 bytes). As expected, the allocation failed, and the program printed an appropriate failure message. This result is significant as it verifies that the allocator robustly handles over-allocation scenarios by refusing the request rather than corrupting memory or producing undefined behavior.

4. Memory Deallocation and Reusability:

After the initial set of allocations, the deallocation function was called twice to reset the allocator’s memory. The successful reallocation of 12 doubles (96 bytes) after resetting demonstrated that memory was properly cleared and available for reuse. This test highlights the bump allocator’s ability to provide efficient memory reuse, making it suitable for scenarios requiring temporary memory pools.

5. Perfect Memory Fill and Boundary Handling:

Allocating a single integer (4 bytes) to perfectly fill the remaining memory confirmed that the allocator correctly handles boundary conditions. The allocator reported a full state with 100 bytes allocated, showcasing precise memory accounting without leaks or excess reservations.

6. Final Deallocation and Cleanup:

The final deallocation and status printing verified that all memory was successfully cleared, ensuring there were no residual allocations or leaks. This provides further assurance of the allocator's robustness and stability over multiple allocation-deallocation cycles.

## Task 2

This task uses a framework called SimpleTest to further test the Bump Allocator class. This framework is simple and easy to use for implementing unit tests, not only that it gives if the test passed or not it also gives how much time it took to compile and run (perfom the test).

### Building and running

Go to the directory of task 2

```bash
cd ~/asp-year3/Worksheet2/Task2
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test bumpallocator.cpp simpletest/simpletest.cpp  bumptest.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

Minor changes were made in this task they were all done in the test file `bumptest.cpp`, here is the file:

```c++
// Destructor
char const * groups [] = {
    "Bump"
};
```

First thing done here is `groups[]` is defined as an array of constant character pointers, and `Bump` is intialised as an element of the array where all tests will belong to the Bump group.

```c++
DEFINE_TEST_G(BumpTestl, Bump) {
    BumpAllocator bumper(20 * sizeof(int));
```

To test the bump allocator class, a test is defined `BumpTestl` under the Bump group. And a size of 80 bytes in specific 20 integers is allocated.

```c++
int * x = bumper.alloc<int> (10);
TEST_MESSAGE(x != nullptr, "Failed to allocate!!!!");

int * y = bumper.alloc<int> (10);
TEST_MESSAGE(y != nullptr, "Failed to allocate!!!!");

int * z = bumper.alloc<int> (10);
TEST_MESSAGE(z == nullptr, "Should have failed to allocate!!!!");
```

3 assertions are run, first one `x` where 10 integers are allocated, `x` should not return a `nullptr` if it did then a message saying "Failed to allocate!!!!" would print in the terminal. Second assertion is the same as the first one where `y` allocates space for 10 more integers. Third assertion is also the same as the previous assertions where `z` atempts to allocate space for 10 integers but since the whole space is 20 integers this assertion should return a `nullptr`.

```c++
DEFINE_TEST_G(BumpBoundaryTest, Bump) {
    BumpAllocator bumper(40); // Allocate a total of 40 bytes

    double* a = bumper.alloc<double>(2); // Allocates 16 bytes (2 doubles * 8 bytes).
    TEST_MESSAGE(a != nullptr, "Failed to allocate 16 bytes!!!!");

    int* b = bumper.alloc<int>(4); // Allocates 16 bytes (4 ints * 4 bytes).
    TEST_MESSAGE(b != nullptr, "Failed to allocate 16 bytes!!!!");

    char* c = bumper.alloc<char>(8); // Allocates the remaining 8 bytes.
    TEST_MESSAGE(c != nullptr, "Failed to allocate exactly remaining memory!!!!");

    char* d = bumper.alloc<char>(1); // Should fail as no memory is left.
    TEST_MESSAGE(d == nullptr, "Should have failed to allocate!!!!");
}
```

Another test is defined `BumpBoundaryTest` under the Bump group with the size of 40 bytes. 4 assertions are run, first one `a` where 2 doubles are allocated, `a` should not return a `nullptr` if it did then a message saying "Failed to allocate 16 bytes!!!!" would print in the terminal. Second assertion `b` 4 integers are allocated, `b` should not return `nullptr` if it did then a message saying "Failed to allocate 16 bytes!!!!" would print in the terminal. Third assertion `c` allocates 8 charecters, `c` should not return a `nullptr` if it did then a message saying "Failed to allocate exactly remaining memory!!!!" would print in the terminal. Fourth assertion `d` attempt to allocate one charecter to make sure the bumper would not allow it so it should return a `nullptr` if it did not then "Should have failed to allocate!!!!" would print in the terminal.

```c++
DEFINE_TEST_G(BumpResetTest, Bump) {
    BumpAllocator bumper(10 * sizeof(int)); // Allocate a total of 40 bytes.

    char* a = bumper.alloc<char>(20);
    TEST_MESSAGE(a != nullptr, "Failed to allocate 20 bytes!!!!");

    bumper.dealloc(); // Reset the allocator.

    double* b = bumper.alloc<double>(5); // Allocate the entire block.
    TEST_MESSAGE(b != nullptr, "Failed to allocate after reset!!!!");
}
```

A third test is created `BumpResetTest` under the Bump group with the size of 10 integers which are 40 bytes. Two assertions are created, first one 20 charecters are allocated through `a` a `nullptr` check is also done here, to make sure the allocation works. Then deallocator is called, then the second assertion is called where 5 doubles are allocated through `d` and a `nullptr` check is done to make sure the allocation passes.

```c++
DEFINE_TEST_G(BumpLargeAllocationTest, Bump) {
    BumpAllocator bumper(120);

    int* a = bumper.alloc<int>(30); // Requests 120 bytes.
    TEST_MESSAGE(a != nullptr, "Failed to allocate 120 bytes!!!!");
}
```

This test `BumpLargeAllocationTest` is created under Bump group with size 120 bytes. One assertion is made `a` which attempts to allocate 30 integers and a `nullptr` check is made to make sure the allocation passes.

```c++
DEFINE_TEST_G(BumpSequentialTest, Bump) {
    BumpAllocator bumper(50);

    for (int i = 0; i < 10; ++i) {
        char* c = bumper.alloc<char>(5); // 5 bytes per allocation.
        TEST_MESSAGE(c != nullptr, "Failed to allocate 5 bytes!!!!");
    }

    char* d = bumper.alloc<char>(1); // Should fail as no memory is left.
    TEST_MESSAGE(d == nullptr, "Should have failed to allocate!!!!");
}
```

Last test `BumpSequentialTest` is created under Bump group with size 50 bytes. Two assertions are created, first one a for loop with 10 itterations is created where in each itteration 5 charecters are allocated through `c` and a `nullptr` check is made to make sure the allocation passes. Second assertion, one charecter is allocated, to make sure the bumper is full, through `d` where it should equal to `nullptr`.

```c++
int main() {
    bool pass = true;

    for (auto group : groups) {
        pass &= TestFixture::ExecuteTestGroup(group, TestFixture::Verbose);
    }

    return pass ? 0 : 1;
}
```

This part is where the tests are run. First, a boolean named `pass` is declared and instatiated with `true`. A for loop iterates over each group in `groups` `TestFixture::ExecuteTestGroup` runs all tests in the specified group, logging detailed output in verbose mode, and `pass &=` stores whether all tests in all groups pass, so `pass` is true only if all tests succeed.

Finally 0 is returned if pass is true and 1 is returned if pass is not true.

### Expected output of task 2

Here is the expected output:

![Task 2 output](task2.png)

### Reflection on the test results

The test suite for the `BumpAllocator` class demonstrates both its functional correctness and its reliability across various scenarios. Below is a detailed analysis of the results and the rationale behind the tests:

Each test is created to verify a functionality for the class to verify that all intended functionalities function correctly.

1. `BumpTestl` checks edge cases using integers, allocating exactly the remaining memory. where the first two assertions allocate all the memory of the allocator and then the third one `z` allocates extra memory on purpose to make sure if fails and returns `nullptr`. This is crucial for robust memory management in real-world applications where exceeding limits must be gracefully handled.

2. `BumpBoundryTest` this test validates that the allocator can handle allocations that precisely utilize its total memory capacity in other words checking edge cases. By allocating memory of varying sizes (double, int, char) and filling the memory completely, it ensures no memory is wasted or improperly used. The final assertion `d` ensures the allocator properly denies requests when no space remains.

3. `BumpResetTest` the deallocation functionality is tested to confirm the allocator resets its internal state and can reuse memory effectively. Where half the memory is allocated then deallocated and the whole memory is allocated to make sure the test works. This test simulates a common use case where an allocator must be reused multiple times without restarting the application.

4. `BumpLargeAllocationTest` tests the allocator's ability to handle a single large allocation. By ensuring the allocation succeeds, this test demonstrates that the allocator is suitable for contiguous memory allocation, a common requirement in scenarios like buffer creation.

5. `BumpSequentialTest` this test evaluates the allocator's behavior under repeated small allocations, which is typical in scenarios such as memory pooling for small objects. The final allocation `d` ensures the allocator correctly reports a failure when fully utilized.

**Analysis of Results**

The results indicate that all 21 assertions passed successfully, confirming the following:

1. Correct Functionality: The allocator behaves as expected under all tested scenarios, adhering to its specifications.

2. Memory Safety: By returning `nullptr` for failed allocations, the allocator ensures no undefined behavior occurs due to out-of-bounds memory access.

3. Efficiency: The allocator handles both small and large allocations efficiently, demonstrating its versatility.

4. Reusability: The reset functionality works as intended, allowing the allocator to be reused, which is critical in memory-constrained environments.

## Task 3

This task extends on task 2 to benchmark the bump allocator function and compare it with another bump allocator function that bumps down using \<chorono\>. The bump down function means that the `currentPtr` starts from the end of the memory instead of the start.

### Building and running

Go to the directory of task 3

```bash
cd ~/asp-year3/Worksheet2/Task3
```

Build the runs (i gave it the name "testUP" and "testDOWN" you can change it)

```bash
clang++ -O3 -std=c++17 -o testUP bumpallocatorUP.cpp  bumptestUP.cpp -I.
```

```bash
clang++ -O3 -std=c++17 -o testDOWN bumpallocatorDOWN.cpp  bumptestDOWN.cpp -I.
```

Build this file giving it the name "testTEMP" since it is testing the variadic template benchmark class:

```bash
clang++ -o testTEMP variadictemptest.cpp
```

Run the builds (in this case "testUP" and "testDOWN" and "testTemp")

```bash
./testUP
```

```bash
./testDOWN
```

```bash
./testTEMP
```

### Implementation Details

A new variadic template class was created in the file `benchmark.hpp`

```c++
class Benchmark {
public:
    // Variadic template to benchmark any function with any number of arguments
    template <typename Func, typename... Args>
    static double benchmark(Func&& func, Args&&... args) {
        using namespace std::chrono;

        // Capture start time
        auto start = high_resolution_clock::now();

        // Execute the function with the provided arguments
        std::forward<Func>(func)(std::forward<Args>(args)...);

        // Capture end time
        auto end = high_resolution_clock::now();

        // Calculate duration in nanoseconds
        auto duration = duration_cast<nanoseconds>(end - start).count();
        return static_cast<double>(duration);  // Return duration in nanoseconds
    }

    // Utility function to print benchmark results
    template <typename Func, typename... Args>
    static void printBenchmark(const std::string& description, Func&& func, Args&&... args) {
        double duration = benchmark(std::forward<Func>(func), std::forward<Args>(args)...);
        std::cout << description << " took " << duration << " ns.\n";
    }
};
```

This class is done in a variadic template form so it can handle functions with different argument numbers and types, this makes the class more flexible and reusable. `template <typename Func` this part specifies that it can take as many types as the user wants and then `typename... Args>` this is called a template parameter pack which basically means it accepts as many number of arguments (hence the name "Args") the user wants. `Func&& func` is a function to benchmark, which can be any callable object. `Args&&... args` is a function parameter pack which means it is a variadic list of arguments (zero or more) to be passed to the function. The reson for using \<chrono\> and not \<ctime\> is `ctime` is a C-style header, it's old, not type safe and not as accurate as `chrono`. `chrono` follows C++ logic.

Start time is saved in variable `start`. The function `func` is called with the provided arguments `args...` using `std::forward` to perfectly forward each argument, preserving its original value category. End time is saved in variable `end`. `start` is subtracted from `end` to calculate duration using `duration_cast` to convert the duration into nanoseconds and the value is stored in `duration`  variable which is integer because `count()` is called but then it is converted to `double` using `static_cast`.

Another static function template is declared `printBenchmark` to print the result it takes in a string `description` and the function with its arguments `Func&& func` `Args&&... args`. `duration` calls the `benchmark` function with `func` and `args...` to get the execution time. Lastly, it prints the description and duration of the function execution in nanoseconds.

**Downward Bump Allocator**

I took 2 approaches to doing this task the first approach was using a `bool` flag in the header file to know if it should bump up or down but ultimatly the second approach is best which is this:

I created a new bump allocator header file `bumpallocatorDOWN.hpp` for bumping down and I renamed the header and implimentation file that I used for the previous tasks to be `bumpallocatorUP.hpp` and `bumpallocatorUP.cpp`.

The new bump allocator header file `bumpallocatorDOWN.hpp` is essentialy the same as the upward (original) allocator but, has some changes in specific the template class within the file. When handling the alignment first the raw addres is not extracted from only the current pointer but it is the current pointer minus the required size and the aligned address only clears lower bits. Also the padding is calculated the opposite way where aligned address is subtracted from raw address since it bumps down so the raw adress would be the bigger number. To add on,  some changes happened when allocating so the current pointer gets moved to the aligned address, so the current pointer get assigned to the requested type in the return.

```c++
std::uintptr_t rawAddress = reinterpret_cast<std::uintptr_t>(currentPtr - requiredSize); // Subtract required size from the current pointer
std::uintptr_t alignedAddress = rawAddress & ~(alignment - 1); // Align the address downward
size_t padding = rawAddress - alignedAddress; // Calculate the padding added due to alignment
```

```c++
currentPtr = reinterpret_cast<char*>(alignedAddress); // Move current pointer to alligned address (move downward)
allocated += requiredSize + padding; // Update the allocated size
allocationCounter ++; // Increase the counter by one to keep track of allocations made

return reinterpret_cast<T*>(currentPtr); // Return assigning the current pointer to the requested type
```

The implementation file `bumpallocatorDOWN.cpp` has some minor changes as well. The first change is in the constructor where `currentPtr` is assigned to the end of the size block so that it starts from the end bumping down `currentPtr = memoryStart + size;`. The second change is in the deallocation function where when the `currentPtr` is reset it is set to the end of the size block instead of the start `currentPtr = memoryStart + totalSize;`.

```c++
currentPtr = memoryStart + size; // Start pointer from the end of the block for downward bump
```
```c++
currentPtr = memoryStart + totalSize; // Reset pointer to the end of the block
```

### Expected output of task 3

There are 2 test files one for benchmarking the upwards bump allocator and the other for the downwards bump allocator, both allocators have the same exact tests to ensure the tests are fair. The tests consist of 4 tests and they are:

1. Lots of small allocations (allocating 1000 times 1 integer a time)
2. Fewer, larger allocations (allocating 1000 times 100 integers a time)
3. Mixed allocation sizes (allocating 1000 times each even number 50 integers a time and each odd number 1 integer a time)
4. Large single allocation (allocating 1024 * 256 integers at once which take up the full memory block (1024 * 1024))

```c++
void test1() {
    BumpAllocator allocator(1024 * 1024);

    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(1);
    }
}

void test2() {
    BumpAllocator allocator(1024 * 1024);

    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(100);
    }
}

void test3(){
    BumpAllocator allocator(1024 * 1024);

    for (int i = 0; i < 1000; ++i) {
        if (i % 2 == 0) {
            allocator.alloc<int>(50);
        } else {
            allocator.alloc<int>(1);
        }
    }
}

void test4() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024); // 1 MB bumpDown = false

    // Test 4: Large single allocation
    int* largeAlloc = allocator.alloc<int>(1024 * 256); // Allocate a large block of 256k ints
}
```

Each test is called in the `main()` like this for the upward allocator `Benchmark::printBenchmark("Upward Allocator, Test 1 small allocations", test1);` and like this for the downward allocator `Benchmark::printBenchmark("Downward Allocator, Test 1 small allocations", test1);`

Here is the expected output for the upward allocator:

![Task 3 upward allocator output](task3UP.png)

Here is the expected output for the downward allocator:

![Task 3 downward allocator output](task3DOWN.png)

#### Variadic Template test

A final test is made to check the functionality of variadic template benchmark class this test containts 4 tests and they are:

1. Function with 0 arguments (does 1000 recursions)
2. Function with 1 argument (int `n`, does `n` recursions)
3. Function with 2 arguments (int `n`, double `factor`, does `n` recursions multiplying `n` by `factor`)
4. Function with mixed arguments (int `n`, string `message`, double `factor`, does `n` recursions multiplying `n` by `factor` printing result in `message`)

```c++
void simpleFunction() {
    // Simulate some work
    for (volatile int i = 0; i < 1000; ++i);
}

void functionWithOneArg(int n) {
    for (volatile int i = 0; i < n; ++i);
}

void functionWithTwoArgs(int n, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) {
        result += i * factor;
    }
}

void functionWithMixedArgs(int n, std::string message, double factor) {
    double result = 0.0;
    for (volatile int i = 0; i < n; ++i) {
        result += i * factor;
    }
    std::cout << "Message: " << message << " | Computed Result: " << result << "\n";
}
```

The functions are called in the main and each function takes in the respective amount of arguments.

```c++
Benchmark::printBenchmark("Simple function test", simpleFunction);
Benchmark::printBenchmark("Function with one argument", functionWithOneArg, 5000);
Benchmark::printBenchmark("Function with two arguments", functionWithTwoArgs, 5000, 1.5);
Benchmark::printBenchmark("Function with mixed arguments", functionWithMixedArgs, 5000, "Testing variadic templates", 2.5);
```

Here is the expected output of the file:

![Task 3 variadic template benchmark class output](task3TEMP.png)

### Reflection on the test results

The benchmarking tests for the upward and downward bump allocators, as well as the variadic template benchmarks, provide critical insights into the performance, functionality, and applicability of the implemented allocators and benchmarking framework. Below is a detailed analysis of the results and their implications:

**Upward vs. Downward Allocators**

The benchmark tests for the upward and downward bump allocators reveal critical insights into their performance under various allocation scenarios:

- Small Allocations (Test 1): Both allocators performed consistently with negligible performance differences, averaging around 480,000–490,000 ns, where the downward allocator showed faster allocation times. This result demonstrates the efficiency of the bump allocator in handling frequent, small memory requests, as the linear memory allocation strategy minimizes overhead.

- Larger Allocations (Test 2): Allocating larger memory blocks led to a performance improvement compared to small allocations, averaging 360,000–380,000 ns, where the downward allocator showed faster allocation times. This is expected because fewer allocations reduce the overall management overhead. The downward allocator showed a slightly slower average, likely due to implementation nuances in memory traversal.

- Mixed Allocations (Test 3): Mixed allocation sizes produced significantly lower allocation times (23,000–26,000 ns), where the downward allocator showed faster allocation times. This test highlights the strength of bump allocators in managing varied memory demands, demonstrating their adaptability and robustness.

- Large Single Allocation (Test 4): The allocators performed fastest in this scenario, with allocation times around 19,000–22,000 ns. This validates that bump allocators are well-suited for handling large, contiguous memory requests due to their straightforward memory block reservation.

Overall, both allocators showcased similar performance trends, but the downward allocator was marginally faster in the majority of tests, suggesting potential optimization in its implementation.

**Variadic Template Benchmark**

The variadic template benchmark further evaluates the versatility and efficiency of the benchmarking system:

- Simple Function Test: The overhead for a simple operation was minimal, taking only 761 ns, highlighting the low latency of the benchmarking framework itself.

- Function with One Argument: Adding a single argument increased execution time to approximately 4,700 ns, showing a slight increase in computational overhead due to argument handling.

- Function with Two Arguments: The inclusion of a computation-intensive operation increased execution time significantly to around 18,000 ns. This reflects the impact of mathematical operations on performance.

- Function with Mixed Arguments: The most complex test, which included argument parsing, mathematical computation, and I/O operations, took about 25,000 ns. The printed message validates the correctness of the output, emphasizing the framework's ability to handle complex function evaluations seamlessly.

**Analysis of Results**

- The results demonstrate the efficiency of the bump allocator in scenarios requiring rapid, contiguous memory allocations. The slight performance variation between upward and downward allocators shows that the downward allocator is more optimized.

- The variadic template benchmark framework proved highly effective for evaluating a diverse range of functions. The scalability of the framework, even for complex operations, showcases its utility in broader performance analysis contexts.

- The tests collectively underline the strength of the bump allocator's simplicity, its deterministic allocation time, and the flexibility of the benchmarking framework in assessing function performance.
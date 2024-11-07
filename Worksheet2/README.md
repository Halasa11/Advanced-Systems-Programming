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
```

- `char* memoryStart;` This is a pointer used to represent the starting address of the memory block allocated for the heap. So it acts as the base of the memory buffer where allocations will be made, this essentialy creates space for the heap

- `char* currentPtr;` This pointer moves along the allocated space to mark where the next allocation will start. Each time an allocation is made, this pointer moves forward by the required size (depending on what the allocation is).

- `size_t totalSize;` This variable holds the total size of the memory block allocated for the bump allocator. It defines the maximum amount of memory available to allocate.

- `size_t allocated;` This variable tracks how much memory has already been allocated from the start of the memory block. Each time an allocation is made, it increases by the size of that allocation. When it exceeds `totalSize` it returns a `nullptr`.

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
T* alloc(size_t count = 1) {
    size_t requiredSize = count * sizeof(T); // Total size for requested allocation

    // Check if there is enough available memory
    if (allocated + requiredSize > totalSize) {
        return nullptr; // Not enough memory
    }

    T* result = reinterpret_cast<T*>(currentPtr); // Assign current pointer to the requested type
    currentPtr += requiredSize; // Move pointer forward by required size
    allocated += requiredSize; // Update the allocated size

    return result;
}
```

The template class is created in the header file. The reason a template class is made in this bump allocator is to make it flexible and type-safe, allowing it to allocate memory for any type specified by `T` like `int` , `double` , `char` without modifying the code. At the start `alloc` function is called and it specifies how many instances of type `T` it should allocate, if the user did not specify then a default of `size_t count = 1` (1) is given, the function returns a pointer of type `T`. The function calculates the required memory size based on `T`'s size `(count * sizeof(T))`. This ensures memory is aligned correctly for the data type being stored, helping prevent misaligned memory accesses. A check is made to see if there is enough memory, by adding the already allocated memory to the required memory for this call and checking if it is larger that the `totalSize` (which the private variable in the `BumpAllocator` class), if so, it returns `nullptr`; otherwise, it returns a pointer to the allocated memory.

```c++
// dealloc function implementation
void BumpAllocator::dealloc(){
    currentPtr = memoryStart; // Reset pointer to the beginning of the block
    allocated = 0; // Reset allocated size to zero
}
```

This method resets the allocator’s internal state, allowing reuse of the allocated memory. It resets the `currentPtr` to `memoryStart` and sets `allocated` to zero, effectively marking all previous allocations as unused.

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
              << ", Available: " << availableMemory() << std::endl;
}
```

This is the print function of the class and it outputs the the total size of the allocation and how much of that size is allocated (used) and how much memory is available to be allocated.

### Expected output of task 1

The last file which is the testing file, which looks like this:

![test file screenshot of the code](testfile1.png)
![test file screenshot of the code](testfile2.png)
![test file screenshot of the code](testfile3.png)

In this test file a bump allocator of size 100 bytes is created and the I allocated 5 integers to it and printed the integers and printed the status of the allocator then I allocated 10 charecters and printed them and printed the status of the allocator then I allocated 10 doubles which do not fit in the allocation with all of the previous allocations so it prints a fail message and I printed the status of the allocator then I called the deallocator function then I try to allocate memory again to the bump to see if the deallocator function worked so I allocate 12 doubles and then print the status of the allocator and after that I allocate 1 integer and print the status which should be that the allocator is full all 100 bytes of storage are used. Finally, I dealocate the memory and print the status of the allocator.

Here is the output of the file:

![Task 1 output](task1.png)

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

3 tests are run, first one `x` where 10 integers are allocated, `x` should not return a `nullptr` if it did then a message saying "Failed to allocate!!!!" would print in the terminal. Second test is the same as the first one where `y` allocates space for 10 more integers. Third test is also the same as the previous tests where `z` atempts to allocate space for 10 integers but since the whole space is 20 integers this test should return a `nullptr`.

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

## Task 3

This task extends on task 2 to benchmark the bump allocator function and compare it with another bump allocator function that bumps down using \<chorono\>. The bump down function means that the `currentPtr` starts from the end of the memory instead of the start.

### Building and running

Go to the directory of task 3

```bash
cd ~/asp-year3/Worksheet2/Task3
```

Build the runs (i gave it the name "testUP" and "testDOWN" you can change it)

```bash
clang++ -o testUP bumpallocatorUP.cpp  bumptestUP.cpp
```

```bash
clang++ -o testDOWN bumpallocatorDOWN.cpp  bumptestDOWN.cpp
```

Run the builds (in this case "testUP" and "testDOWN")

```bash
./testUP
```

```bash
./testDOWN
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

The bump allocator header file has some minor changes to support the new bump down class.

```c++
bool bumpDown;
```

A new boolean `bumpDown` in the private area of the class. This flag is used to determine the bumping direction.

```c++
explicit BumpAllocator(size_t size, bool bumpDown = false);
```

The constructor now takes in the boolean `bumpDown`, so  that when testing you can choose which bumper class to use.

```c++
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
```

The template class had some changes in specific it does a check on the `bumpDown` flag and if it is true then the `requiredSize` is subtracted from the `currentPtr` so that the pointer moves downwards since it would be at the end of the allocated size instead of at the start. in the else block nothing changed for the bumping upwards class. `allocated += requiredSize;` is done outside the if statment because in all cases the allocated would have too increment to show how much memory has been used from the available memory, it does not matter if the pointer moves downward or upward. `T* result = nullptr;` is declared before the if statment so that it is not declared twice inside each block and so that it can be returned outside the block once.

As for the upwards bump allocator the constructor call had some minor changes to comply with the change in the header file. Basically, the constructor call now calls a bool `bumpDownFlag` and assigns it `bumpDown`. This is also done in the downwards bump allocator file.

```c++
BumpAllocator::BumpAllocator(size_t size, bool bumpDownFlag) : totalSize(size), allocated(0), bumpDown(bumpDownFlag)
```

The downwards bump allocator file had some minor changes as well. The first change is in the constructor where `currentPtr` is assigned to the end of the size block so that it starts from the end bumping down `currentPtr = memoryStart + size;`. The second change is in the deallocation function where when the `currentPtr` is reset it is set to the end of the size block instead of the start `currentPtr = memoryStart + totalSize;`.

### Expected output of task 3

There are 2 test files one for benchmarking the upwards bump allocator and the other for the downwards bump allocator they have one difference which is when allocating memory `BumpAllocator allocator(1024 * 1024)` ither false or true is put after the memory allocation to set the `bumpDown` flag, test 1 shows a bump up test and test 2 shows a bump down test, both allocators have the same exact tests to ensure the tests are fair. The tests consist of 4 tests and they are:

1. Lots of small allocations (allocating 1000 times 1 integer a time)
2. Fewer, larger allocations (allocating 1000 times 100 integers a time)
3. Mixed allocation sizes (allocating 1000 times each even number 50 integers a time and each odd number 1 integer a time)
4. Large single allocation (allocating 1024 * 256 integers at once which take up the full memory block (1024 * 1024))

```c++
void test1() {
    BumpAllocator allocator(1024 * 1024, false);

    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(1);
    }
    allocator.dealloc();
}

void test2() {
    BumpAllocator allocator(1024 * 1024, true);

    for (int i = 0; i < 1000; ++i) {
        allocator.alloc<int>(100);
    }
    allocator.dealloc();
}

void test3(){
    BumpAllocator allocator(1024 * 1024, false);

    for (int i = 0; i < 1000; ++i) {
        if (i % 2 == 0) {
            allocator.alloc<int>(50);
        } else {
            allocator.alloc<int>(1);
        }
    }
    allocator.dealloc(); // Reset allocator
}

void test4() {
    // Initialize a BumpAllocator with a sizable memory block
    BumpAllocator allocator(1024 * 1024, false); // 1 MB bumpDown = false

    // Test 4: Large single allocation
    int* largeAlloc = allocator.alloc<int>(1024 * 256); // Allocate a large block of 256k ints
    allocator.dealloc(); // Reset allocator
}
```

Each test is called in the `main()` like this for the upward allocator `Benchmark::printBenchmark("Upward Allocator, Test 1 small allocations", test1);` and like this for the downward allocator `Benchmark::printBenchmark("Downward Allocator, Test 1 small allocations", test1);`

Here is the expected output for the upward allocator:

![Task 3 upward allocator output](task3UP.png)

Here is the expected output for the downward allocator:

![Task 3 downward allocator output](task3DOWN.png)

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

While inside the directory of task 3 which should look like:

```bash
cd ~/asp-year3/Worksheet2/Task3
```

Build this file giving it the name "testTEMP" since it is testing the variadic template benchmark class:

```bash
clang++ -o testTEMP variadictemptest.cpp
```

Run the build "testTEMP"

```bash
./testTEMP
```

Here is the expected output of the file:

![Task 3 variadic template benchmark class output](task3TEMP.png)
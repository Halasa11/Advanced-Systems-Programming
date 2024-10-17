# Worksheet 1 An echo of c++

## Task 1

This task explores the idea of reference counting, copy constructors, overloading the assignment operator. It uses dynamic memory allocation to do that

### Prerequisites

- C++17 compatible compiler (e.g., g++ or clang++)

### Installation

1. Clone the repository to your local machine:

```bash
git clone https://gitlab.uwe.ac.uk/o2-halasa/asp-year3.git
```

### Building and running

Go to the directory of task 1

```bash
cd Worksheet1/Task1
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implimentation Details

There are 3 files for this task one header file `my_string.hpp` which has the declaration of the class and its functions, it also has all the includes the other files need to make it simpler. The second file which is the same name as the header file but is .cpp `my_string.cpp` has all the functionality of the declared files in the header file. The last file `filetest_string.cpp` includes the tests of the for the task.

I will explain the public functions in the implementation file. The main things added to the header file are 2 private variables and 2 functions.

```c++
private:
    char* data; // Pointer to the dynamically allocated string data
    int* ref_count; // Pointer to the reference count

    void initString(const char* str); // Initialize string with a C-string
    void cleanup(); // Clean up memory
```

- `char* data;` This pointer is used to store the dynamically allocated string. It is private so that the users of the class don't directly access the memory where the string is stored. This allows correct handling of dynamic memory allocation and deallocation.

- `int* ref_count` This is a pointer to an integer that stores the reference count. It's private to prevent direct manipulation of the reference count from outside the class, which could cause errors in memory management, esspetialy when calling manipulative functions like the copy function.

- `void initString(const char* str);` This function intializes the string by allocating memory and copying the passed string, and intializes a reference count for it. It mainly done to be called in the constructor, keeps the code neater (the things it does can be writen in the constructor but I did it to reduce redundency since it would also be called in the cstring arguments constructor as well)

- `cleanup();` This function checks if reference count is zero and deletes the string as well as the reference count. It encapsulates the logic for cleaning up resources safely. This function is private to make sure memory release happens automatically and correctly.


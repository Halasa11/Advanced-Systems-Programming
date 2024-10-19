# Worksheet 1 An echo of c++

## Task 1

This task explores the idea of reference counting, copy constructors, overloading the assignment operator. It uses dynamic memory allocation to do that.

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

- `void initString(const char* str);` This function intializes the string by allocating memory and copying the passed string, and intializes a reference count for it. It mainly done to be called in the constructor, keeps the code neater (the things it does can be writen in the constructor but I did it to reduce redundency since it would also be called in the cstring arguments constructor as well).

- `cleanup();` This function checks if reference count is zero and deletes the string as well as the reference count. It encapsulates the logic for cleaning up resources safely. This function is private to make sure memory release happens automatically and correctly.

```c++
// Default constructor
my_string::my_string() : data(nullptr), ref_count(nullptr) {
    initString("");
}

// Constructor with a C-string argument
my_string::my_string(const char* str) : data(nullptr), ref_count(nullptr) {
    initString(str);
}
```

Both constructors set the `data` and `ref_count` to `nullptr`, this ensures that the member variables are in a known, safe state before calling `initString(str)` function. Both constructors allow users to create a `my_string` object either with no initial value (which defaults to an empty string) or with a specific string. This gives flexibility and makes the class easier to use in different scenarios.

```c++
// Copy constructor
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    if (ref_count) {
        (*ref_count)++;  // Increment reference count
    }
}
```

This copy constructor will not make a deep copy instead it will share the same string data through `data(s.data)` this means the new object will point to the same string data as the existing data. No new memory is allocated here; both objects share the same memory for the string. Also here `ref_count(s.ref_count)` the new object also shares the same reference count as the original object. The `if` statment checks if the `ref_count` is not a `nullptr` in other words it is already tracking `data` then it increments.

```c++
// Assignment operator
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) {
        cleanup();  // Clean up current data if needed

        // Assign new data
        data = s.data;
        ref_count = s.ref_count;

        if (ref_count) {
            (*ref_count)++;  // Increment reference count
        }
    }
    return *this;
}
```

The assignment opperator main purpose is instead of copying the string data, the assignment operator shares the memory between objects by managing the reference count. First it checks if it the object is being assigned to itself through `if (this != &s)` if it is then nothing happens if not, first `cleanup()` function is called to make everything `nullptr` then the new clean `data` gets assigned as well as the `ref_count`, the `ref_count` gets incremented as well.

```c++
// Get a character at a specific index
char my_string::getChar(const int& i) const {
    if (i >= 0 && i < std::strlen(data)) {
        return data[i];
    }
    throw std::out_of_range("Index out of bounds");
}
```

This get character function is a basic function that returns the specified charecter by number from 0 (the first character) to the string length. If the number the user gave is out of bounds (under zero or over the string length) then the function returns an error message.

```c++
// Set a character at a specific index
void my_string::setChar(const int& i, const char& c) {
    if (i >= 0 && i < std::strlen(data)) {
        // Copy-on-write: if ref_count > 1, we need to make a new copy
        if (ref_count && *ref_count > 1) {
            char* new_data = new char[std::strlen(data) + 1];
            std::strcpy(new_data, data);

            cleanup(); // Clean up old data

            data = new_data;
            ref_count = new int(1);
        }

        // Now set the character
        data[i] = c;
    } else {
        throw std::out_of_range("Index out of bounds");
    }
}
```

This function changes a charecter in a string, first it does a bounds check to make sure the user gave a correct number. Then it checks if the string is shared by checking if the `ref_count` is greater than 1 if it is then a copy on write logic has to be implemented (if it was not implemented then all strings linked to the main string will change charecter). First, A new block of memory is allocated to hold a copy of the current string `+1` is writen to account for the `nullptr`, then the current string is coppied to the new memory. `cleanup()` function is called to keep the `ref_count` in check. `data` is pointed to the new memory allocated and the `ref_count` is intialized. After the copy on write logic is handelled (if necessary), the character at index i is set to the new character c.

```c++
// Print the string
void my_string::print() const {
    if (data) {
        std::cout << data << std::endl;
    }
}
```

The print function checks if `data` is not null and prints the `data`.


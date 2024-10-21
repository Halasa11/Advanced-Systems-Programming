# Worksheet 1 An echo of c++

### Prerequisites

- C++17 compatible compiler (e.g., g++ or clang++)

### Installation

1. Clone the repository to your local machine:

```bash
git clone https://gitlab.uwe.ac.uk/o2-halasa/asp-year3.git
```

## Task 1

This task explores the idea of reference counting, copy constructors, overloading the assignment operator. It uses dynamic memory allocation to do that.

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

### Implementation Details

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

### Expected output of task 1

The last file which is the testing file, which looks like this:

```c++
int main() {
    my_string s("Hello world");
    s.print();
    {
        my_string t = s;
        s.print();
        t.print();
        std::cout << s.getChar(1) << std::endl;
        s.print();
        t.print();
    } 
    s.setChar(1,'E');
    s.print();
}
```

First `s` is printed using the print opperator then a new scope is added and `t = s` the assignment opperator function is called in the new scope, multiple prints happen. The `getChar()` function is called in the scope as well and some prints happen. Outside the scope the `setChar()` function is called and a print happens. Here is the expected output of this file:

```bash
Hello world
Hello world
Hello world
e
Hello world
Hello world
HEllo world
```

## Task 2

This task extends on task 1 to support automatic reference counting.

### Building and running

Go to the directory of task 2

```bash
cd Worksheet1/Task2
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

Minor changes were made in this task, here they are:

```c++
// Deconstructor
my_string::~my_string() {
    // Only clean up if ref_count is not null and is zero
    cleanup();
}
```

In this task the deconstructor is called to support automatic reference counting. `cleanup()` is called in it to remove any ponters and free up the allocated memory, it also sets the memory and the reference count to null `data = nullptr;` `ref_count = nullptr;`. So the `cleanup()` function looks like this:

```c++
void my_string::cleanup() {
    if (ref_count && --(*ref_count) == 0) {
        delete[] data; // Free the string memory
        delete ref_count; // Free the reference count
        data = nullptr; // Avoid dangling pointer
        ref_count = nullptr; // Avoid dangling pointer
    }
}
```

The print function now print the reference count beside the output for testing purposes. Here is how it looks:

```c++
void my_string::print() const {
    if (data) {
        std::cout << data << " [" << (ref_count ? *ref_count : 0) << "]" << std::endl;
    }
}
```

### Expected output of task 2

The testing file did not have any changes but the output changed since the print function had some changes. Here is the expected output:

```bash
Hello world [1]
Hello world [2]
Hello world [2]
e
Hello world [2]
Hello world [2]
HEllo world [1]
```

## Task 3

This task extends on task 2 to demostrate the reference count of 0.

### Building and running

Go to the directory of task 3

```bash
cd Worksheet1/Task3
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

Minor changes were made in this task, here they are:

```c++
void my_string::cleanup() {
    if (ref_count && --(*ref_count) == 0) {
        print();
        delete[] data;     // Free the string memory
        delete ref_count;  // Free the reference count
        data = nullptr;    // Avoid dangling pointer
        ref_count = nullptr; // Avoid dangling pointer
    }
}
```

I added the `print()` function before the deleting the data in the `cleanup()` function, this would demonstrate the reference count of 0.

### Expected output of task 3

The testing file changed a bit the first change is there is a new scope in the scope which would give out the reference count of 3, this is done to make sure the reference count behaves as expected. The `getChar()` and the `setchar()` functions are not tested since that would make the output very long, and they have already been tested before.

```c++
int main() {
    my_string s("Hello world"); // [1]
    s.print(); // [1]
    {
        my_string t = s; // [2]
        s.print(); // [2]
        t.print(); // [2]
        {
            my_string u = t; // [3]
            s.print(); // [3]
            t.print(); // [3]
            u.print(); // [3]
        }
    } 
    s.print(); // [1]
} // deconstructor gets called here and the `ref_count` should be [0]
```

Here is the expected output:

```bash
Hello world [1]
Hello world [2]
Hello world [2]
Hello world [3]
Hello world [3]
Hello world [3]
Hello world [1]
Hello world [0]
```

## Task 4

This task explores the use of template classes that handle reference counting.

### Building and running

Go to the directory of task 4

```bash
cd Worksheet1/Task4
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

This task involved creting a file for the template class that handles refence counting `referencecount.hpp`. The for it being a template class is it allows you to write generic code that works with any data type. Therefor, it would work with `my_string` class and others like the `Point` class defined and tested in another file.

in the private section of the template reference counting class 2 variables are declared and tha same `cleanup()` function is declared as well. The variables are the same ones declared but the data variable is no longer a char pointer it is `T*` because the typename of the template class is `T` this means `data` will not only work with charecters but with any type presented to it.

![](image.png)

In the public section the constructor is first called and it sets the `T*` to nullptr and it gives the reference count value 1, then the copy constructor is called it is the exact same as before just the name of the constant variable is `other` instead of being `s` as well as the assignment operator, then the destructor get called with the function `cleanup()` in it.

This function accesses the object by returning the actual `data` by the pointer to `get()`.

```c++
T* get() const { return data; }
```

A get reference count function is created so that it can be called later on.

```c++
int getRefCount() const {
        return *ref_count;
    }
```

`my_string` class changed a bit by not dealing with the reference count but only dealing with the actual function call so it still does the same functionality with the difference that it is through the template class. Therefore the private section changed a bit, here is how it looks:

```c++
private:
    RefCounted<char> data;
```

This basicaly just called the template class and sets the type for data to char.

Here is the public section:

```c++
public:

    // Default constructor
    my_string() : data(new char[1]{'\0'}) {}

    // Constructor with a C-string argument
    my_string(const char* input) : data(new char[strlen(input) + 1]) {
        strcpy(data.get(), input);
    }

    // Copy constructor (managed by data)
    my_string(const my_string& s) : data(s.data) {}

    // Assingment operator (managed by data)
    my_string& operator=(const my_string& s) {
        if (this != &s) {
            data = s.data;
        }
        return *this;
    }
    
    // Get a character at a specific index
    char getChar(const int& i) const {
        if (i >= 0 && i < std::strlen(data.get())) {
            return data.get()[i];
        } else {
            throw std::out_of_range("Index out of bounds");
        }
    }

    // Set a character at a specific index
    void setChar(const int& i, const char& c) {
        if (i >= 0 && i < std::strlen(data.get())) {
            data.get()[i] = c;
        } else {
            throw std::out_of_range("Index out of bounds");
        }
    }

    // Print the string
    void print() const {
        if (data.get()) {
            std::cout << data.get() << " [" << data.getRefCount() << "]" << std::endl;
        }
    }
```

### Expected output of task 4

As for the testing file I added a small class (for testing purposes) called Point it prints out graphical points.

```c++
class Point {
public:
    int x, y;

    Point(int x = 0, int y = 0) : x(x), y(y) {}

    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};
```

I tested the reference counting template class with a lot of type of variables first one is an integer.

```c++
RefCounted<int> intRef(new int(10));
std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;

{
    RefCounted<int> intRef2 = intRef;  // Copy constructor
    std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;
    std::cout << "int value: " << *intRef2.get() << " [" << intRef2.getRefCount() << "]" << std::endl;
}  // intRef2 goes out of scope

std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;
```

Second one is double.

```c++
 RefCounted<double> doubleRef(new double(3.14159));
std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;

{
    RefCounted<double> doubleRef2 = doubleRef;  // Copy constructor
    std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;
    std::cout << "double value: " << *doubleRef2.get() << " [" << doubleRef2.getRefCount() << "]" << std::endl;
}  // doubleRef2 goes out of scope

std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;
```

Third with the Point class.

```c++
RefCounted<Point> pointRef(new Point(5, 10));
pointRef.get()->print();
std::cout << " [" << pointRef.getRefCount() << "]" << std::endl;

{
    RefCounted<Point> pointRef2 = pointRef;  // Copy constructor
    pointRef.get()->print();
    std::cout << " [" << pointRef.getRefCount() << "]" << std::endl;
    pointRef2.get()->print();
    std::cout << " [" << pointRef.getRefCount() << "]" << std::endl;
}  // pointRef2 goes out of scope

pointRef.get()->print();
std::cout << " [" << pointRef.getRefCount() << "]" << std::endl;
```

Fourth with the my_string class.

```c++
my_string s("Hello, Template");
s.print();

{
    my_string t = s;  // Copy constructor
    t.print();
    s.print();
}  // t goes out of scope

s.setChar(1, 'E');
s.print();
```

Here is the output of the file:

```bash
int value: 10 [1]
int value: 10 [2]
int value: 10 [2]
int value: 10 [1]
double value: 3.14159 [1]
double value: 3.14159 [2]
double value: 3.14159 [2]
double value: 3.14159 [1]
(5, 10) [1]
(5, 10) [2]
(5, 10) [2]
(5, 10) [1]
Hello, Template [1]
Hello, Template [2]
Hello, Template [2]
HEllo, Template [1]
```
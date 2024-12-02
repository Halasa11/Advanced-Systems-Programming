# Worksheet 1 An echo of c++

### Prerequisites

- C++17 compatible compiler (e.g., g++ or clang++)

### Installation

1. Clone the repository to your local machine:

```bash
git clone https://gitlab.uwe.ac.uk/o2-halasa/asp-year3.git
```

### Project Structure

Here is how Worksheet1 file is organized:

```
Worksheet1/
│
├── Task1/
│   ├── filetest_string.cpp    Test file demonstrating Task 1 functionality
│   ├── my_string.cpp          Implementation file for the my_string class
│   └── my_string.hpp          Header file defining the my_string class for Task 1
│
├── Task2/
│   ├── filetest_string.cpp    Test file demonstrating Task 2 functionality
│   ├── my_string.cpp          Implementation file for the my_string class
│   └── my_string.hpp          Header file defining the my_string class for Task 2
│
├── Task3/
│   ├── filetest_string.cpp    Test file demonstrating Task 3 functionality
│   ├── my_string.cpp          Implementation file for the my_string class
│   └── my_string.hpp          Header file defining the my_string class for Task 3
│
├── Task4/
│   ├── filetest_string.cpp    Test file demonstrating Task 4 functionality
│   ├── my_string.hpp          Header file defining and implementing the my_string class for Task 4
│   └── referencecount.hpp     Header file defining and implementing the RefCounted template class for Task4
│
└── README.md                  Project documentation and reflections
```

## Task 1

This task explores the idea of reference counting, copy constructors, overloading the assignment operator. It uses dynamic memory allocation to do that.

### Building and running

Go to the directory of worksheet 1 task 1

```bash
cd ~/asp-year3/Worksheet1/Task1
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test my_string.cpp filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

There are 3 files for this task one header file `my_string.hpp` which has the declaration of the `my_string` class and its functions, it also has all the includes the other files need to make it simpler. The second file which is the same name as the header file but is .cpp `my_string.cpp` has all the functionality (implementation) of the declared functions in the header file. The last file `filetest_string.cpp` includes the tests of the class for the task.

I will explain the public functions in the implementation file. The main things added to the header file are 2 private variables and 2 functions.

```c++
private:
    char* data; // Pointer to the dynamically allocated string data
    int* ref_count; // Pointer to the reference count

    void initString(const char* str); // Initialize string with a C-string
    void cleanup(); // Clean up memory
```

- `char* data;` This pointer is used to store the dynamically allocated string. It is private so that the users of the class don't directly access the memory where the string is stored. This allows correct handling of dynamic memory allocation and deallocation.

- `int* ref_count` This is a pointer to an integer that stores the reference count. It's private to prevent direct manipulation of the reference count from outside the class, which could cause errors in memory management, especially when calling manipulative functions like the copy function.

- `void initString(const char* str);` This function intializes the string by allocating memory and copying the passed string, and intializes a reference count for it. It is mainly done to be called in the constructor, keeps the code neater (the things it does can be writen in the constructor but I did it to reduce redundency since it would also be called in the cstring arguments constructor as well).

- `cleanup();` This function checks if reference count is zero and deletes the string as well as the reference count. It encapsulates the logic for cleaning up resources safely. This function is private to make sure memory release happens automatically and correctly.

```c++
// Default constructor allows flexibelity can initialize object without any content
my_string::my_string() : data(nullptr), ref_count(nullptr) {
    initString("");
}

// Constructor with a C-string argument initialize object with content
my_string::my_string(const char* str) : data(nullptr), ref_count(nullptr) {
    initString(str);
}
```

Both constructors set the `data` and `ref_count` to `nullptr`, this ensures that the member variables are in a known, safe state before calling `initString(str)` function. Both constructors allow users to create a `my_string` object either with no initial value (which defaults to an empty string) or with a specific string. This gives flexibility and makes the class easier to use in different scenarios.

```c++
// Copy constructor share the same data create another instance of the class and share the data and reference count
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    if (ref_count) { // If reference count not null pointer
        (*ref_count)++; // Increment reference count
    }
}
```

This copy constructor will not make a deep copy instead it will share the same string data through `data(s.data)` this means the new object will point to the same string data as the existing data. No new memory is allocated here; both objects share the same memory for the string. Also here `ref_count(s.ref_count)` the new object also shares the same reference count as the original object. The `if` statment checks if the `ref_count` is not a `nullptr` in other words it is already tracking `data` then it increments.

```c++
// Assignment operator 
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { // Checks for self assignment if this and s are the same no need to assign them to each other
        cleanup();  // Clean up current data in `this`

        // Assign new data, make this share data and reference count of s
        data = s.data;
        ref_count = s.ref_count;

        if (ref_count) { // If reference count not null pointer
            (*ref_count)++; // Increment reference count
        }
    }
    return *this;
}
```

The assignment opperator main purpose is instead of copying the string data, the assignment operator shares the memory between objects by managing the reference count. First it checks if it the object is being assigned to itself through `if (this != &s)` if it is then nothing happens if not, first `cleanup()` function is called to make everything `nullptr` then the new clean `data` gets assigned as well as the `ref_count`, the `ref_count` gets incremented as well.

```c++
// Get a character at a specific index
char my_string::getChar(const int& i) const {
    if (i >= 0 && i < std::strlen(data)) { // If the user inputed a correct number, bounds checking
        return data[i]; // Make data be whatever the user requested / inputed
    }
    throw std::out_of_range("Index out of bounds"); // If the number is not within the bounds of the string then error message
}
```

This get character function is a basic function that returns the specified charecter by number from 0 (the first character) to the string length. If the number the user gave is out of bounds (under zero or over the string length) then the function returns an error message.

```c++
// Set a character at a specific index
void my_string::setChar(const int& i, const char& c) {
    if (i >= 0 && i < std::strlen(data)) { // If the user inputed a correct number, bounds checking
        // Copy-on-write: if ref_count > 1, we need to make a new copy
        if (ref_count && *ref_count > 1) {
            char* new_data = new char[std::strlen(data) + 1]; // Allocate memory to new_data by giving it the string length of data and adding one for the null pointer
            std::strcpy(new_data, data); // Copy data into new_data

            cleanup(); // Clean up old data

            data = new_data; // Put back whatever was in data again
            ref_count = new int(1); // Make the reference count to be one
        }

        // Now set the character
        data[i] = c; // Change the charecter in index i of data to the charecter c
    } else {
        throw std::out_of_range("Index out of bounds"); // If the number is not within the bounds of the string then error message
    }
}
```

This function changes a charecter in a string, first it does a bounds check to make sure the user gave a correct number. Then it checks if the string is shared by checking if the `ref_count` is greater than 1 if it is then a copy on write logic has to be implemented (if it was not implemented then all strings linked to the main string will change charecter). First, A new block of memory is allocated to hold a copy of the current string `+1` is writen to account for the `nullptr`, then the current string is coppied to the new memory. `cleanup()` function is called to keep the `ref_count` in check. `data` is pointed to the new memory allocated and the `ref_count` is intialized. After the copy on write logic is handelled (if necessary), the character at index i is set to the new character c.

```c++
// Print the string
void my_string::print() const {
    if (data) { // If data is not null pointer
        std::cout << data << std::endl; // Print data on its own line in the terminal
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

![Task 1 output](task1.png)

### Reflection on the test results

The expected output for Task 1 demonstrates all the functions working correctly and as expected in the `my_string` class.

1. Initial State and print Functionality:

The first call to `s.print()` correctly outputs "Hello world". This verifies that the string initialization ie: constructor function and print function are functioning as expected.

2. Assignment Operator Behavior:

Upon entering the new scope, `my_string t = s;` triggers the assignment operator function. This step demonstrates the functionality of sharing memory as designed, without making a copy of the string data. The subsequent calls to `s.print()` and `t.print()` both output "Hello world", confirming that both `s` and `t` refer to the same underlying data. This also hints at successful reference counting, indicating proper handling of shared memory (in the next task reference counting will be tested more thoroughly).

3. `getChar()` Function Call:

The output of `s.getChar(1)` is 'e', demonstrating the `getChar()` function functioning correctly ie: correct indexing and data retrieval within the string. This reinforces confidence in the string's data structure and indexing logic.

4. Character Modification with `setChar()`:

The call to `s.setChar(1, 'E')` outside the scope modifies the second character of s and the output is "HEllo world". This indicates that the `setChar()` function is functioning correctly ie: the modification correctly updates the shared string data, reinforcing the idea that memory sharing was preserved through the assignment operation.

The result here also showcases the ability of the class to handle string mutation as designed, which is critical for broader use cases.

Conclusion: The results align perfectly with the expected behavior, confirming that the `my_string` class handles memory sharing, character access, and mutation correctly. The output sequence not only demonstrates functionality but also highlights key aspects of resource management, like memory sharing and scoping behavior, essential for understanding dynamic memory handling in C++.

## Task 2

This task extends on task 1 to support automatic reference counting.

### Building and running

Go to the directory of task 2

```bash
cd ~/asp-year3/Worksheet1/Task2
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test my_string.cpp filetest_string.cpp
```

Run the build (in this case "test")

```bash
./test
```

### Implementation Details

Minor changes were made in this task, here they are:

```c++
// Destructor
my_string::~my_string() {
    // Only clean up if ref_count is not null and is zero
    cleanup();
}
```

In this task the destructor is called to support automatic reference counting. `cleanup()` is called in it to remove any ponters and free up the allocated memory, it also sets the memory and the reference count to null `data = nullptr;` `ref_count = nullptr;`. So the `cleanup()` function looks like this:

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

![Task 2 output](task2.png)

### Reflection on the test results

In this task we can confirm that reference counting is working by seeing it printed correctly. This provides valuable insights into the internal state and memory management mechanisms of the `my_string` class.

1. Initial Output with Reference Count:

The first call to `s.print()` produces "Hello world [1]". This indicates that the string `s` is correctly initialized with a reference count of 1. The addition of the reference count display offers real-time feedback on how many objects share the same underlying data, which is critical for understanding memory management and potential optimizations.

2. Assignment Operation and Reference Count Update:

When the scope is entered, the assignment operation `my_string t = s;` increases the reference count. This is confirmed by the subsequent outputs "Hello world [2]" for both `s` and `t`. The reference count accurately reflects that two objects share the same data, demonstrating the correct functioning of reference counting during assignments.

This result verifies that the `my_string` class manages resource sharing in an efficient manner, which is essential to minimize unnecessary memory usage and copying.

3. Behavior of `getChar()`:

The `getChar(1)` call does not alter the reference count. The output remains "Hello world [2]", signifying that read-only access to string data does not modify internal reference tracking. This behavior aligns with the expected immutability of the `getChar()` operation.

4. Scope Exit and Reference Count Decrement:

Upon exiting the scope, `t` is destroyed, reducing the reference count to 1 for `s`. This change is confirmed by the final `s.print()` call, which outputs "HEllo world [1]". This demonstrates proper cleanup and memory management by the `my_string` class, ensuring that resources are deallocated as expected when no longer in use.

5. Modification with `setChar()`:

The call to `s.setChar(1, 'E')` after the scope exit modifies the string, with the reference count correctly reflecting "HEllo world [1]". This verifies that modifications to the string occur correctly when the object is the sole reference holder, preventing unintended changes to other objects.

Conclusion: The output of the modified print function shows successful implementation of reference counting within the `my_string` class. The accurate reference count values provide insights into the memory-sharing behavior of objects, ensuring optimal memory usage and minimizing redundant operations. This reflection confirms that resource sharing and reference tracking mechanisms are working as intended, contributing to the overall robustness and efficiency of the string class implementation.

## Task 3

This task extends on task 2 to demostrate the reference count of 0.

### Building and running

Go to the directory of task 3

```bash
cd ~/asp-year3/Worksheet1/Task3
```

Build the run (i gave it the name "test" you can change it)

```bash
clang++ -o test my_string.cpp filetest_string.cpp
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

The testing file changed a bit the first change is there is a new scope in the scope which would give out the reference count of 3, this is done to make sure the reference count behaves as expected. The `getChar()` and `setchar()` functions are intentionally excluded from this test to keep the output focused and concise. These functions have already been thoroughly tested in previous tasks, and their omission does not detract from the purpose of Task 3, which is primarily focused on verifying reference count behavior across nested scopes.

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
} // destructor gets called here and the `ref_count` should be [0]
```

Here is the expected output:

![Task 3 output](task3.png)

### Reflection on the test results

The testing file was modified to introduce a deeper level of scope nesting. This change was implemented to further validate the behavior of the `my_string` class’s reference counting mechanism, ensuring it handles multiple levels of object references correctly.

1. Initial State and Reference Count:

When the string `s` is created, the reference count is initialized to 1, as reflected by the first output: "Hello world [1]". This confirms that the my_string constructor sets the initial reference count correctly.

2. First Level of Scope - Reference Count Increment:

Within the first scope, `my_string t = s;` increases the reference count to 2, demonstrated by the subsequent outputs: "Hello world [2]" for both `s` and `t`. This behavior verifies that the assignment operator correctly shares the memory and updates the reference count, indicating that two objects are now pointing to the same data.

3. Second Level of Scope - Further Increment:

The introduction of a second nested scope, with `my_string u = t;`, further increases the reference count to 3. This is confirmed by the outputs: "Hello world [3]" for `s`, `t`, and `u`. This result emphasizes that the reference counting mechanism accurately tracks the number of objects sharing the same memory, even in complex nested scopes.

4. Scope Exit and Reference Count Decrement:

Upon exiting the innermost scope, `u` is destroyed, reducing the reference count from 3 to 2. Similarly, when the outer scope ends, `t` is destroyed, reducing the count from 2 to 1. This gradual decrement confirms that the destructor correctly handles the cleanup of objects, maintaining consistent and predictable reference count updates throughout the program's execution.

The final `s.print()` outside of all scopes displays "Hello world [1]", indicating that only one object `s` still refers to the string data.

5. Completion and Destructor Call:

Upon the program's completion, `s` is destroyed, resulting in a reference count of 0, as indicated by the final expected output "Hello world [0]". This demonstrates proper resource cleanup and confirms that memory is correctly deallocated when no objects reference the shared data.

Conclusion: The results of Task 3 confirm that the `my_string` class handles reference counting and memory management correctly, even under nested scoping conditions. This thorough test validates that the class maintains consistent state transitions for the reference count, ensuring efficient and predictable memory usage without leaks or improper sharing behavior. The nested scope test serves as an excellent stress test for the reference counting system, demonstrating its correctness and reliability.

## Task 4

This task explores the use of template classes that handle reference counting.

### Building and running

Go to the directory of task 4

```bash
cd ~/asp-year3/Worksheet1/Task4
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

![Template class](template.png)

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

I tested the reference counting template class with a lot of types of variables first one is an integer.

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
    std::cout << " [" << pointRef2.getRefCount() << "]" << std::endl;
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

![Task 4 output](task4.png)

### Reflection on the test results

Task 4 tested the RefCounted template class with different data types, including primitive data types (int and double), user-defined classes (Point), and a custom string class (my_string). The expected output was observed, confirming the generality and correctness of the template class in handling reference counting for diverse types.

1. Testing with int:

The initial creation of a `RefCounted<int>` object correctly sets the reference count to 1, as seen in the output: "int value: 10 [1]".

The assignment of `intRef2 = intRef` increases the reference count to 2, demonstrating that the copy constructor correctly increments the reference count for shared resources.

When the scope containing `intRef2` ends, the reference count decrements back to 1, confirming that resource cleanup occurs properly.

This test confirms that the RefCounted class effectively handles basic types while maintaining accurate reference counting through different scopes.

2. Testing with double:

Similar behavior was observed with `RefCounted<double>`, indicating the consistent application of reference counting for primitive types.

The output "double value: 3.14159 [1]" followed by increments and decrements during scope transitions validates that the template works correctly with floating-point values, ensuring consistent memory management.

3. Testing with the Point Class:

The `RefCounted<Point>` test demonstrated that the template supports user-defined objects. The Point object, initialized with (5, 10), correctly showed the initial reference count of 1.

Assigning `pointRef2 = pointRef` increased the reference count to 2, verified by the output "[(5, 10) [2]]." This confirms that reference counting extends to objects with non-trivial constructors and custom behavior.

The reference count returned to 1 upon exiting the inner scope, indicating proper cleanup and consistent behavior for objects with complex structures.

4. Testing with the my_string Class:

Testing with my_string further validated the RefCounted template’s ability to integrate seamlessly with more complex custom types.

The initial output "Hello, Template [1]" confirmed correct initialization. When my_string `t = s` was assigned, the reference count increased to 2, demonstrating correct reference sharing behavior.

As `t` went out of scope, the reference count decremented to 1. The `setChar()` call modified the original string and confirmed that `my_string` still correctly functioned under the reference counting mechanism.

#### Overall Insights:

The consistent behavior across different data types validates the versatility and correctness of the RefCounted template class.

Reference counting was accurately maintained throughout all tests, indicating robust memory management and proper handling of object lifetimes.

This versatility confirms that the RefCounted template is not only generalizable across various data types but also efficient and safe in managing dynamic memory, reducing potential memory leaks and unnecessary copying.

Conclusion: The results from testing different types demonstrate that the RefCounted template class successfully manages resource sharing while maintaining accurate reference counts. This indicates that the template is capable of handling both primitive and complex data types, ensuring consistent and predictable memory management across different scenarios. This robustness makes it suitable for broader applications where efficient memory handling is critical, providing a strong foundation for managing shared resources in C++ programs.
#include <iostream>
#include <cstring>
#include "referencecount.hpp"

class my_string {
public:

    // Default constructor
    my_string() : data(new char[1]{'\0'}) {} // Allocate memory space of char with one byte and put null pointer in the one byte

    // Constructor with a C-string argument
    my_string(const char* input) : data(new char[strlen(input) + 1]) { // Allocate memory for data, the memory is the string length of the input from the user plus one for the null pointer
        strcpy(data.get(), input); // Copy what the user inputed and save in the private variable in the template class by calling the get function for the variable data
    }

    // Copy constructor (managed by data)
    my_string(const my_string& s) : data(s.data) {} // Make the data share the same memory

    // Assignment operator (managed by data)
    my_string& operator=(const my_string& s) {
        if (this != &s) { // Check for self assignment if s and this are same no need to assign them to each other
            data = s.data; // share the same data between the two variables `this` and `s`
        }
        return *this;
    }
    
    // Get a character at a specific index
    char getChar(const int& i) const {
        if (i >= 0 && i < std::strlen(data.get())) { // Bounds check
            return data.get()[i]; // Call data through the get function and get the index i from the string
        } else {
            throw std::out_of_range("Index out of bounds"); // Error message
        }
    }

    // Set a character at a specific index
    void setChar(const int& i, const char& c) { // takes in the index i and the ne charecter c
        if (i >= 0 && i < std::strlen(data.get())) { // Bounds check
            data.get()[i] = c; // Call data through the get function and change the index i of the string to the charecter c
        } else {
            throw std::out_of_range("Index out of bounds"); // Error message
        }
    }

    // Print the string
    void print() const {
        if (data.get()) { // Check if data is not null pointer through the get function
            std::cout << data.get() << " [" << data.getRefCount() << "]" << std::endl; // Print data through the get function and the reference count through the get reference count function 
        }
    }

private:
    RefCounted<char> data; // Call the template class and set the typename T to char and data
};

#include <iostream>
#include <cstring>
#include "referencecount.hpp"

class my_string {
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

private:
    RefCounted<char> data;
};

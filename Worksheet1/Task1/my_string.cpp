#include "my_string.hpp"

// Default constructor
my_string::my_string() : data(nullptr), ref_count(nullptr) {
    initString("");
}

// Constructor with a C-string argument
my_string::my_string(const char* str) : data(nullptr), ref_count(nullptr) {
    initString(str);
}

// Copy constructor
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    if (ref_count) {
        (*ref_count)++;  // Increment reference count
    }
}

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

// Get a character at a specific index
char my_string::getChar(const int& i) const {
    if (i >= 0 && i < std::strlen(data)) {
        return data[i];
    }
    throw std::out_of_range("Index out of bounds");
}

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

// Print the string
void my_string::print() const {
    if (data) {
        std::cout << data << std::endl;
    }
}

// Initialize the string with a C-string
void my_string::initString(const char* str) {
    data = new char[std::strlen(str) + 1];  // Allocate memory for string
    std::strcpy(data, str);                  // Copy string into data
    ref_count = new int(1);                  // Initialize reference count
}

// Clean up the memory
void my_string::cleanup() {
    if (ref_count && --(*ref_count) == 0) {
        delete[] data;     // Free the string memory
        delete ref_count;  // Free the reference count
    }
}
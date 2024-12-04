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
        (*ref_count)++; // Increment reference count
    }
}

// Assignment operator
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) {
        // Clean up current data if needed
        cleanup();

        // Assign new data
        data = s.data;
        ref_count = s.ref_count;

        if (ref_count) {
            (*ref_count)++; // Increment reference count
        }
    }
    return *this;
}

// Destructor
my_string::~my_string() {
    // Only clean up if ref_count is not null and is zero
    cleanup();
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
            ref_count = new int(1); // Reset reference count for the new data
        }

        // Now set the character
        data[i] = c;
    } else {
        throw std::out_of_range("Index out of bounds");
    }
}

// Print the string and its reference count
void my_string::print() const {
    if (data) {
        std::cout << data << " [" << (ref_count ? *ref_count : 0) << "]" << std::endl; // Printing the reference count safely through the ternary operator
    }
}

// Initialize the string with a C-string
void my_string::initString(const char* str) {
    data = new char[std::strlen(str) + 1]; // Allocate memory for string
    std::strcpy(data, str); // Copy string into data
    ref_count = new int(1); // Initialize reference count
}

// Clean up the memory (used by destructor and assignment operator)
void my_string::cleanup() {
    if (ref_count && --(*ref_count) == 0) {
        delete[] data; // Free the string memory
        delete ref_count; // Free the reference count
        data = nullptr; // Avoid dangling pointer
        ref_count = nullptr; // Avoid dangling pointer
    }
}
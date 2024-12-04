#include "my_string.hpp"

// Default constructor allows flexibelity can initialize object without any content
my_string::my_string() : data(nullptr), ref_count(nullptr) {
    initString("");
}

// Constructor with a C-string argument initialize object with content
my_string::my_string(const char* str) : data(nullptr), ref_count(nullptr) {
    initString(str);
}

// Copy constructor share the same data create another instance of the class and share the data and reference count
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    if (ref_count) { // If reference count not null pointer
        (*ref_count)++; // Increment reference count
    }
}

// Assignment operator
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { // Checks for self assignment if this and s are the same no need to assign them to each other
        cleanup(); // Clean up current data in `this`

        // Assign new data, make this share data and reference count of s
        data = s.data;
        ref_count = s.ref_count;

        if (ref_count) { // If reference count not null pointer
            (*ref_count)++; // Increment reference count
        }
    }
    return *this;
}

my_string::~my_string(){}; // Destructor does nothing in this task, left empty as requested

// Get a character at a specific index
char my_string::getChar(const int& i) const {
    if (i >= 0 && i < std::strlen(data)) { // If the user inputed a correct number, bounds checking
        return data[i]; // Make data be whatever the user requested / inputed
    }
    throw std::out_of_range("Index out of bounds"); // If the number is not within the bounds of the string then error message
}

// Set a character at a specific index
void my_string::setChar(const int& i, const char& c) {
    if (i >= 0 && i < std::strlen(data)) { // If the user inputed a correct number, bounds checking
        // Copy-on-write: if ref_count > 1, we need to make a new copy
        if (ref_count && *ref_count > 1) { // Check if refernce count is not null pointer and if the pointer to refernce count is more than one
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

// Print the string
void my_string::print() const {
    if (data) { // If data is not null pointer
        std::cout << data << std::endl; // Print data on its own line in the terminal
    }
}

// Initialize the string with a C-string
void my_string::initString(const char* str) {
    data = new char[std::strlen(str) + 1]; // Allocate memory for data by giving it the string length of str and adding one for the null pointer
    std::strcpy(data, str); // Copy string into data
    ref_count = new int(1); // Initialize reference count
}

// Clean up the memory
void my_string::cleanup() {
    if (ref_count && --(*ref_count) == 0) { // Check if reference count is not null pointer and if the the minus one of reference count equals zero which means there is no remaning references to the shared memory
        delete[] data; // Free the string memory
        delete ref_count; // Free the reference count
    }
}
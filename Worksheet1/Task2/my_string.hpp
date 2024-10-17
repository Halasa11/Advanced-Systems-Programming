#include <iostream>
#include <cstring>

class my_string {
public:
    my_string(); // Default constructor
    my_string(const char* str); // Constructor with a C-string argument 

    my_string(const my_string& s); // Copy constructor
    my_string& operator=(const my_string& s); // Assignment operator
    ~my_string(); // Destructor

    char getChar(const int& i) const; // Get character at index
    void setChar(const int& i, const char& c); // Set a character at index    
    void print() const; // Print the string and its reference count

private:
    char* data; // Pointer to the dynamically allocated string data
    int* ref_count; // Pointer to the reference count

    void initString(const char* str); // Initialize the string with a C-string
    void cleanup(); // Clean up the memory (used by destructor and assignment operator)
};
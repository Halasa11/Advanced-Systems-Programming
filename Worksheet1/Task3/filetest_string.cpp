#include "my_string.hpp"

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

// cd ~/asp-year3/Worksheet1/Task3
// clang++ -o test my_string.cpp filetest_string.cpp
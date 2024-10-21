#include "my_string.cpp"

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
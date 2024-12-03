#include "my_string.hpp"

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

// cd ~/asp-year3/Worksheet1/Task2
// clang++ -o test my_string.cpp filetest_string.cpp
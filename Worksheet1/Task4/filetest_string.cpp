#include "my_string.hpp"

class Point {
public:
    int x, y;

    Point(int x = 0, int y = 0) : x(x), y(y) {}

    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

int main() {
    // Test with int
    RefCounted<int> intRef(new int(10));
    std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;

    {
        RefCounted<int> intRef2 = intRef;  // Copy constructor
        std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;
        std::cout << "int value: " << *intRef2.get() << " [" << intRef2.getRefCount() << "]" << std::endl;
    }  // intRef2 goes out of scope

    std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;

    // Test with double
    RefCounted<double> doubleRef(new double(3.14159));
    std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;

    {
        RefCounted<double> doubleRef2 = doubleRef;  // Copy constructor
        std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;
        std::cout << "double value: " << *doubleRef2.get() << " [" << doubleRef2.getRefCount() << "]" << std::endl;
    }  // doubleRef2 goes out of scope

    std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;

    // Test with custom class point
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

    // Test with my_string
    my_string s("Hello, Template");
    s.print();

    {
        my_string t = s;  // Copy constructor
        t.print();
        s.print();
    }  // t goes out of scope

    s.setChar(1, 'E');
    s.print();

    return 0;
}

// cd ~/asp-year3/Worksheet1/Task4
// clang++ -o test filetest_string.cpp
#include "my_string.hpp"

class Point {
public:
    int x, y;

    Point(int x = 0, int y = 0) : x(x), y(y) {}

    void print() const {
        std::cout << "(" << x << ", " << y << ")" << " [" << data.getRefCount() << "]" << std::endl;
    }

private:
    RefCounted<char> data;
};

int main() {
    // Test with int
    RefCounted<int> intRef(new int(10));
    std::cout << "int value: " << *intRef.get() << " [" << intRef.getRefCount() << "]" << std::endl;

    {
        RefCounted<int> intRef2 = intRef;  // Copy constructor
    }  // intRef2 goes out of scope

    // Test with double
    RefCounted<double> doubleRef(new double(3.14159));
    std::cout << "double value: " << *doubleRef.get() << " [" << doubleRef.getRefCount() << "]" << std::endl;

    {
        RefCounted<double> doubleRef2 = doubleRef;  // Copy constructor
    }  // doubleRef2 goes out of scope

    // Test with custom class point
    RefCounted<Point> pointRef(new Point(5, 10));
    pointRef.get()->print();

    {
        RefCounted<Point> pointRef2 = pointRef;  // Copy constructor
        pointRef2.get()->print();
    }  // pointRef2 goes out of scope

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
/*
Q20. Constructor Overloading
Create a class with:
- Default constructor.
- Parameterized constructor.
- Copy constructor.
Demonstrate when each constructor is called.
*/

#include <iostream>

class Rectangle
{
private:
    double length;
    double width;

public:
    // 1. Default constructor
    Rectangle() : length(1.0), width(1.0)
    {
        std::cout << "Default constructor called!\n";
    }

    // 2. Parameterized constructor (length and width)
    Rectangle(double l, double w) : length(l), width(w)
    {
        std::cout << "Parameterized constructor (2 args) called!\n";
    }

    // 3. Single-value constructor (square)
    Rectangle(double side) : length(side), width(side)
    {
        std::cout << "Single-value constructor (1 arg) called!\n";
    }

    // 4. Copy constructor
    Rectangle(const Rectangle &other) : length(other.length), width(other.width)
    {
        std::cout << "Copy constructor called!\n";
    }

    // Calculate and return area
    double getArea() const
    {
        return length * width;
    }

    // Display dimensions and area
    void display() const
    {
        std::cout << "<-------- Area of Rectangle -------->\n"
                  << "Length : " << length << "\n"
                  << "Width  : " << width << "\n"
                  << "Area   : " << getArea() << "\n\n";
    }
};

int main()
{
    // Calls default constructor (no parentheses!)
    Rectangle a1;
    a1.display();

    // Calls two-parameter constructor
    Rectangle a2(5.0, 4.0);
    a2.display();

    // Calls single-parameter constructor
    Rectangle a3(5.0);
    a3.display();

    // 3. Invokes copy constructor (copy-initialization of a new object)
    Rectangle copied = a2;
    copied.display();

    return 0;
}

/*
1.) Constructor overloading allows a class to define multiple constructors with the same name (Rectangle) but different parameter lists (differing in number or types of arguments). Based on the arguments passed when creating an object, the C++ compiler automatically selects the matching constructor at compile time—allowing objects to be initialized in multiple ways (default dimensions, custom length and width, or a single side length).


2.) A copy constructor initializes a new object using an existing object of the same class. It typically accepts a const reference to the source object. In this example, Rectangle copied = a2; creates a new object by copying the dimensions of a2.
*/
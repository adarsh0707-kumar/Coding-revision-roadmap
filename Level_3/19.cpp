/*
Q19. Student Management Class
Create a Student class containing name, roll number and marks. Implement constructors, getters, setters and display functions.
*/

#include <iostream>
#include <string>
class Student
{

private:
    std::string name;
    int roll_number;
    int marks;

public:
    // Default Constructor
    Student() : name("Unknown"), roll_number(0), marks(0)
    {
        std::cout << "Student object created!\n";
    }

    Student(std::string name, int roll_number, int marks) : name("Unknown"), roll_number(0), marks(0)
    {

        setName(name);
        setRollNumber(roll_number);
        setMarks(marks);
        std::cout << "Student object created!\n";
    }

    // Getter functions;
    const std::string &getName() const
    {
        return name;
    }

    int getRollNumber() const
    {
        return roll_number;
    }

    int getMarks() const
    {
        return marks;
    }

    // Setter Functions;

    void setName(const std::string &n)
    {
        if (!n.empty())
        {
            name = n;
        }
    }

    void setRollNumber(int roll)
    {
        if (roll > 0)
        {
            roll_number = roll;
        }
    }

    void setMarks(int m)
    {
        if (m >= 0 && m <= 100)
        {
            marks = m;
        }
    }

    void display() const
    {
        std::cout << "--- Student Details ---\n"
                  << "Name        : " << getName() << "\n"
                  << "Roll Number : " << getRollNumber() << "\n"
                  << "Marks       : " << getMarks() << "\n\n";
    }

    ~Student()
    {
        std::cout << "Student object (" << name << ") Destructed\n";
    }
};

int main()
{
    Student s1("Aarav", 20, 89);
    s1.display();

    Student s2("Adarsh", -20, -89);
    s2.display();

    s2.setRollNumber(21);
    s2.setMarks(95);
    s2.display();
    return 0;
}
/*
Q22. Static Data Members

Create an Employee class with a static counter that tracks the total number of objects created.

Requirements:
1. Create an Employee class.
2. Add a static data member to count objects.
3. Increment the counter whenever an object is created.
4. Provide a static member function to display the total object count.
5. Create multiple objects and demonstrate that they share the same static counter.
6. Demonstrate what happens when objects go out of scope.
Interview focus:
- Static data members.
- Static member functions.
- Class-level versus object-level data.
- C++17 static member initialization.
*/


#include<iostream>
#include<string>
#include<utility>

class Employee{
public:
    explicit Employee(std::string name): name_(std::move(name)){
        ++total_created_;
        std::cout << "[Construct] " << name_
                  << " | Total created: " << total_created_ << '\n';

    }

    ~Employee(){
        std::cout << "[Destruct] " << name_
                  << " | Total created (unchanged): " << total_created_ << '\n';
    }

    Employee(const Employee &) = delete;
    Employee &operator=(const Employee &) = delete;

    static int total_created() noexcept{
        return total_created_;
    }

    private:
        std::string name_;
        inline static int total_created_ = 0;
};

int main(){
    std::cout << "Initail count: " << Employee::total_created() << '\n';

    Employee e1("Ak");

    {
        std::cout << "--- Entering nested scope ---\n";
        Employee e2("Bob");
        Employee e3("Charlie");
        std::cout << "Count inside nested scope: " << Employee::total_created() << '\n';
        std::cout << "--- Exiting nested scope ---\n";
    }
    std::cout << "Count after nested scope: " << Employee::total_created() << '\n';
    Employee e4("Diana");
    std::cout << "Final cout in main(): " << Employee::total_created() << '\n';

    return 0;
}

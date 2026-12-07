/*
Q21.
Constructor and Destructor Order

Create multiple objects and demonstrate the order in which constructors and destructors execute.

Requirements:
1. Create a class with a constructor and destructor.
2. Create multiple objects in main().
3. Use a nested scope to demonstrate when an object's destructor executes.
4. Print messages from constructors and destructors to show their execution order.
5. Explain why destructors execute in that order.
Use C++17. Submit your complete program and explanation.
*/

#include <iostream>
#include <string>
#include <utility>

class Tracker
{
public:
    explicit Tracker(std::string name) : name_(std::move(name))
    {
        std::cout << "[Construct] " << name_ << "\n";
    }

    ~Tracker()
    {
        std::cout << "[Destruct] " << name_ << '\n';
    }

    Tracker(const Tracker &) = delete;
    Tracker &operator=(const Tracker &) = delete;

private:
    std::string name_;
};

int main()
{
    std::cout << "--- Entering main() ---\n";
    Tracker obj1("obj1");

    {
        std::cout << "--- Entering nested block ---\n";
        Tracker obj2("obj2");
        Tracker obj3("obj3");
        std::cout << "--- Exiting nested block ---\n";
    }

    std::cout << "--- Back in main() ---\n";
    Tracker obj4("obj4");
    std::cout << "--- Exiting main() ---\n";
    return 0;
}
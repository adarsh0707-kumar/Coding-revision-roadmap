/*
Q25.
Composition vs Inheritance

Implement a Car class containing an Engine object.

Requirements:
1. Create an Engine class.
2. Create a Car class containing an Engine object.
3. Demonstrate composition between the two classes.
4. Implement suitable constructors and member functions.
5. Demonstrate the relationship between Car and Engine.
6. Explain composition and how it differs from inheritance.
Interview focus:
- Composition.
- Has-a relationship.
- Object containment.
- Constructor initialization.
- Object lifetime and ownership.

*/

#include <iostream>
#include <string>
#include <string_view>
#include <utility>

class Engine
{
public:
    Engine(std::string model, int horsepower)
        : model_(std::move(model)), horsepower_(horsepower), running_(false)
    {
        std::cout << "[Engine] Constructed (" << model_ << ", "
                  << horsepower_ << " HP)\n";
    }

    ~Engine()
    {
        std::cout << "[Engine] Destroyed (" << model_ << ")\n";
    }

    // Non-copyable or copyable as needed; default copy is safe here for value members
    Engine(const Engine &) = default;
    Engine &operator=(const Engine &) = default;
    Engine(Engine &&) noexcept = default;
    Engine &operator=(Engine &&) noexcept = default;

    void start()
    {
        if (!running_)
        {
            running_ = true;
            std::cout << "[Engine] " << model_ << " started (" << horsepower_ << " HP).\n";
        }
        else
        {
            std::cout << "[Engine] " << model_ << " is already running.\n";
        }
    }

    void stop()
    {
        if (running_)
        {
            running_ = false;
            std::cout << "[Engine] " << model_ << " stopped.\n";
        }
        else
        {
            std::cout << "[Engine] " << model_ << " is already off.\n";
        }
    }

    [[nodiscard]] bool isRunning() const noexcept { return running_; }
    [[nodiscard]] int horsepower() const noexcept { return horsepower_; }
    [[nodiscard]] std::string_view model() const noexcept { return model_; }

private:
    std::string model_;
    int horsepower_;
    bool running_;
};

class Car
{
public:
    // Member initializer list constructs `engine_` directly with its arguments
    Car(std::string make, std::string model, std::string engineModel, int horsepower)
        : make_(std::move(make)),
          model_(std::move(model)),
          engine_(std::move(engineModel), horsepower)
    {
        std::cout << "[Car] Constructed (" << make_ << " " << model_ << ")\n";
    }

    ~Car()
    {
        std::cout << "[Car] Destroyed (" << make_ << " " << model_ << ")\n";
    }

    void startTrip()
    {
        std::cout << "[Car] Preparing trip in " << make_ << " " << model_ << "...\n";
        engine_.start();
        if (engine_.isRunning())
        {
            std::cout << "[Car] Ready to drive.\n";
        }
    }

    void endTrip()
    {
        std::cout << "[Car] Ending trip in " << make_ << " " << model_ << "...\n";
        engine_.stop();
    }

    void printSpecs() const
    {
        std::cout << "[Car] " << make_ << " " << model_
                  << " | Engine: " << engine_.model()
                  << " (" << engine_.horsepower() << " HP)"
                  << " | Status: " << (engine_.isRunning() ? "Running" : "Off")
                  << "\n";
    }

private:
    std::string make_;
    std::string model_;
    Engine engine_; // Composition: Car owns an Engine subobject by value
};

int main()
{
    std::cout << "--- Entering scope ---\n";
    {
        Car sedan("Toyota", "Camry", "2.5L Dynamic Force I4", 203);
        sedan.printSpecs();
        sedan.startTrip();
        sedan.printSpecs();
        sedan.endTrip();
        std::cout << "--- Leaving inner scope ---\n";
    }
    std::cout << "--- Exited inner scope ---\n";
    return 0;
}

/*
Composition vs. Inheritance in C++17

** Composition models a has-a relationship (a Car has an Engine) by embedding a member object directly inside a containing class. Inheritance models an is-a relationship (a SportsCar is a Car) by deriving one class from another.


Key Differences for Interviews


Composition ("Has-A")

1. Loose coupling: Car interacts with Engine through its public interface, hiding internal engine mechanics.

2. High: You can swap or configure components (e.g., different horsepower or fuel types) or reuse Engine in other classes (like a Boat or Generator).

3. In direct object containment (Engine engine_;), the member's lifetime is bound to the enclosing object: constructed before Car's body runs and destroyed when Car is destroyed.

4. Preserves encapsulation; Car exposes only the vehicle operations it chooses to provide.


Inheritance ("Is-A")

1. Tight coupling: A derived class depends heavily on base-class internals, protected members, and implementation details.


2. Rigid: Inheritance hierarchies are fixed at compile time; changing behavior often requires restructuring the class hierarchy.

3. Base subobject is constructed before the derived class body and destroyed after the derived class body.

4. Can expose base-class interfaces unintentionally and encourages fragile base-class problems.
*/

/*
Interview Focus Points


1. Composition & Object Containment: Embedding Engine engine_; as a private data member inside Car means Engine is a subobject of Car, stored directly within Car's memory footprint (no heap allocation or raw pointer management required).

2. Constructor Initialization: C++ initializes member subobjects in the member initializer list before the enclosing constructor's body executes. Passing Engine parameters from Car's constructor avoids default-constructing an Engine first and reassigning it later.

3. Object Lifetime and Ownership: Because Car owns Engine by value, Engine's constructor runs before Car's constructor body, and Engine's destructor runs automatically when Car goes out of scope or is deleted—following RAII (Resource Acquisition Is Initialization).
*/

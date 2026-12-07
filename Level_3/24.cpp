/*
Q24.
Friend Function

Create two classes and use a friend function to access their private data.

Requirements:
1. Create two separate classes.
2. Give each class at least one private data member.
3. Declare a common friend function in both classes.
4. Implement the friend function outside the classes.
5. Use that function to access and display private data from both objects.
6. Explain why a friend function is not a member function.
Interview focus:
- friend keyword.
- Private data access.
- Friend function declaration and definition.
- Encapsulation and controlled access.
*/

#include <iostream>
#include <string>
#include <utility>

class ShippingOrder; // Forward declaration so Warehouse can name it in a friend declaration.
class Warehouse
{

public:
    explicit Warehouse(std::string code, int available_units) : code_(std::move(code)), available_units_(available_units) {}

private:
    friend void print_fulfillment_status(const Warehouse &warehouse, const ShippingOrder &order);

    std::string code_;
    int available_units_;
};

class ShippingOrder
{
public:
    ShippingOrder(std::string order_id, int requested_units) : order_id_(std::move(order_id)), requested_units_(requested_units)
    {
    }

private:
    friend void print_fulfillment_status(const Warehouse &warehouse, const ShippingOrder &order);

    std::string order_id_;
    int requested_units_;
};

void print_fulfillment_status(const Warehouse &warehouse, const ShippingOrder &order)
{

    std::cout << "Order " << order.order_id_
              << " needs " << order.requested_units_
              << " units | Warehouse " << warehouse.code_
              << " has " << warehouse.available_units_ << " units\n";
}

int main()
{
    const Warehouse wh("WH-NORTH", 50);
    const ShippingOrder ord("ORD-1042", 20);

    // Called as an ordinary free function, not via wh.print_fulfillment_status(...)
    print_fulfillment_status(wh, ord);

    return 0;
}

/*
## Why a Friend Function Is Not a Member Function

1. No this pointer: A non-static member function belongs to a class and implicitly receives a this pointer of that class type. A friend function is a free (non-member) function—it has no this pointer and no class scope of its own.

2. Symmetric access to multiple types: A member function of Warehouse can read Warehouse privates via this, but cannot be a member of ShippingOrder at the same time. Declaring print_fulfillment_status as a friend in both classes lets one standalone function inspect private members of both Warehouse and ShippingOrder symmetrically.

3. Call syntax and scope: You call print_fulfillment_status(wh, ord) directly rather than through wh. or ord., and it is not inherited or overridden like a virtual member function. (Note: a friend function declared only inside class bodies without an earlier namespace declaration is found via argument-dependent lookup, though declaring it at namespace scope is often cleaner for clarity.)


Interview Focus


1. 'friend' Keyword: Grants a specific function (or class) access to the declaring class's private and protected members. Friendship is not mutual (if A befriends B, B does not automatically befriend A) and not transitive.

2. Private Data Access: print_fulfillment_status directly reads warehouse.code_, warehouse.available_units_, order.order_id_, and order.requested_units_ without needing public getters.

3. Declaration and Definition: You declare friend void print_fulfillment_status(...) inside each class (usually under private: or public:, since friend access does not depend on access specifiers) and define it once outside the classes without repeating the friend keyword.

4. Encapsulation and Controlled Access: Friendship selectively opens encapsulation to a trusted partner function or operator (such as operator<<) rather than exposing raw private fields publicly to the whole program. Overusing friend couples classes tightly, so keep it focused on operations that genuinely span types.
*/
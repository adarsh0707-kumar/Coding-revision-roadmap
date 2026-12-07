/*
Q23.
Const Member Functions

Create a class with const and non-const member functions.

Requirements:
1. Demonstrate const member functions.
2. Demonstrate non-const member functions.
3. Create both const and non-const objects.
4. Demonstrate which functions can be called on const objects.
5. Explain why a const object cannot call a non-const member function.
Interview focus:
- Const member functions.
- Const objects.
- Const correctness.
- const after a member function's parameter list.
*/

#include <iostream>
#include <string>
#include <utility>

class BankAccount
{
public:
    BankAccount(std::string owner, double balance)
        : owner_(std::move(owner)), balance_(balance) {}

    // Non-const member function: mutates `balance_`.
    bool deposit(double amount)
    {
        if (amount <= 0.0)
        {
            return false;
        }
        balance_ += amount;
        return true;
    }

    // Const member functions: read-only access to observable state.
    double balance() const
    {
        return balance_;
    }

    const std::string &owner() const
    {
        return owner_;
    }

    std::string label() const
    {
        return owner_ + " (balance: $" + std::to_string(balance_) + ")";
    }

private:
    std::string owner_;
    double balance_;
};

void print_account(const BankAccount &account)
{
    std::cout << "Const ref -> " << account.label() << '\n';
    // account.deposit(25.0); // Compile error: discards 'const' on `this`.
}

int main()
{
    BankAccount mutable_acct("Alice", 100.0);
    mutable_acct.deposit(25.0);
    std::cout << "Mutable object after deposit: " << mutable_acct.label() << '\n';

    const BankAccount locked_acct("Bob", 500.0);
    std::cout << "Const object: " << locked_acct.label()
              << ", owner: " << locked_acct.owner()
              << ", balance: " << locked_acct.balance() << '\n';

    // locked_acct.deposit(50.0); // Compile error: cannot call non-const function on const object.

    print_account(mutable_acct);
    print_account(locked_acct);

    return 0;
}

/*

Interview Focus
1. Const Member Functions: Marking a member function const lets the compiler verify that the function does not mutate non-mutable data members of the object. Non-const objects can call both const and non-const member functions, whereas const objects can call only const member functions.

2. Const Objects: A const object (const BankAccount locked_acct(...)) is read-only throughout its lifetime. The compiler enforces this at compile time so its state cannot be accidentally altered.

3. Why a Const Object Cannot Call a Non-Const Member Function: Every non-static member function receives an implicit this pointer. On a const object, this has type const BankAccount* (a pointer to a const object), whereas a non-const member function expects this to have type BankAccount* (a pointer to a non-const object). Converting const BankAccount* to BankAccount* without an explicit cast would strip the const qualifier and allow mutation, which C++ forbids at compile time.

4. const After the Parameter List: Placing const after ()—as in double balance() const—qualifies the implicit this pointer (const BankAccount* const), not the return type. Putting const before the return type (such as const std::string& owner() const) makes the returned reference const, whereas putting const at the end makes the member function itself callable on const objects.

5. Const Correctness: Const correctness means propagating const consistently across types, parameters (const T&), pointers, and member functions. In interviews, it is prized because it catches accidental state mutations at compile time, documents read-only intent in APIs, and lets functions accept const references safely without copying.

*/

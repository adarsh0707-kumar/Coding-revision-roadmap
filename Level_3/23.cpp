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

#include<iostream>
#include<string>
#include<utility>

class  BankAccount
{
    public: 
    BankAccount(std::string owner, double balance) : owner_(std::move(owner)), balance_(balance){}

    void deposit(double amount){
        if(amount > 0.0){
            balance_ += amount;
        }
    }

    double balance() const{
        return balance_;
    }

    const std::string& owner() const{
        return owner_;
    }

    std::string label(){
        return "[Mutable view] " + owner_ + "($" + std::to_string(balance_) + ")";
    }

    std::string label() const{
        return "[Read-only view] " + owner_ + " ($" + std::to_string(balance_) + ")";
    }

    private:
        std::string owner_;
        double balance_;
};


void print_summary(const BankAccount& account){
    std::cout << "Summary -> " << account.label()
              << ", Balance: " << account.balance() << '\n';
}

int main(){
    BankAccount mutable_acct("Alice", 100.0);
    mutable_acct.deposit(25.0);
    std::cout << "Mutable object: " << mutable_acct.label() << '\n';
    std::cout << "Mutable balance: " << mutable_acct.balance() << '\n';

    const BankAccount locked_acct("Bob", 500.0);
    std::cout << "Const object: " << locked_acct.label() << '\n';
    std::cout << "Const balance: " << locked_acct.balance() << '\n';
    std::cout << "Const owner: " << locked_acct.owner() << '\n';

    print_summary(mutable_acct);
    print_summary(locked_acct);

    return 0;
}

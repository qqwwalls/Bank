#include <iostream>
#include <string>
#include <exception>
using namespace std;

class NegativeAmountException : public exception {
private:
    string message;
public:
    NegativeAmountException(const string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class NotEnoughFundsException : public exception {
private:
    string message;
public:
    NotEnoughFundsException(const string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string o, double b) : owner(o), balance(b) {}

    void deposit(double amount) {
        if (amount <= 0) {
            throw NegativeAmountException("Deposit error: amount must be positive");
        }
        balance += amount;
        cout << "Deposited: " << amount << ". Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            throw NegativeAmountException("Withdraw error: amount must be positive");
        }
        if (amount > balance) {
            throw NotEnoughFundsException("Withdraw error: not enough funds");
        }
        balance -= amount;
        cout << "Withdrawn: " << amount << ". Balance: " << balance << endl;
    }
};

int main() {
    BankAccount acc("Elena", 1000);

    try {
        acc.deposit(300);
        acc.withdraw(150);
        acc.withdraw(1500);
    }
    catch (const exception& ex) {
        cout << "Exception: " << ex.what() << endl;
    }

    try {
        acc.deposit(-75);
    }
    catch (const exception& ex) {
        cout << "Exception: " << ex.what() << endl;
    }

    return 0;
}

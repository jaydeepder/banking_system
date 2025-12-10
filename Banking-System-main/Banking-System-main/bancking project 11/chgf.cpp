#include<iostream>
#include<string>
using namespace std;

// ---------------- Base Class ----------------
class BankAccount {
protected:
    int accountNumber;
    string holderName;

private:   // Encapsulation: balance is private
    double balance;

public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        holderName = name;
        balance = bal;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully!\n";
        }
    }

    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawal successful!\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    double getBalance() {
        return balance;
    }

    void setBalance(double bal) {
        balance = bal;
    }

    virtual void displayAccountInfo() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nAccount Holder: " << holderName;
        cout << "\nBalance: " << balance << endl;
    }

    // Polymorphism
    virtual void calculateInterest() {
        cout << "No interest calculation for base account.\n";
    }
};

// ---------------- Derived Class: Savings Account ----------------
class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal) {
        interestRate = rate;
    }

    void calculateInterest() override {
        double interest = getBalance() * interestRate / 100;
        cout << "Savings Account Interest: " << interest << endl;
    }
};

// ---------------- Derived Class: Checking Account ----------------
class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal) {
        overdraftLimit = limit;
    }

    void withdraw(double amount) override {
        if (amount <= getBalance() + overdraftLimit) {
            setBalance(getBalance() - amount);
            cout << "Withdrawal successful (Overdraft used if needed).\n";
        } else {
            cout << "Overdraft limit exceeded!\n";
        }
    }

    void checkOverdraft(double amount) {
        if (amount > getBalance())
            cout << "Overdraft will be used.\n";
        else
            cout << "Sufficient balance available.\n";
    }
};

// ---------------- Derived Class: Fixed Deposit Account ----------------
class FixedDepositAccount : public BankAccount {
private:
    int term; // in months

public:
    FixedDepositAccount(int accNo, string name, double bal, int t)
        : BankAccount(accNo, name, bal) {
        term = t;
    }

    void calculateInterest() override {
        double rate = 6.0;  // fixed rate
        double interest = (getBalance() * rate * term) / (100 * 12);
        cout << "Fixed Deposit Interest: " << interest << endl;
    }
};

// ---------------- Menu Driven Program (Main) ----------------
int main() {
    int choice;
    BankAccount* account = nullptr;   // Base class pointer (Polymorphism)

    do {
        cout << "\n------ Bank Account Menu ------";
        cout << "\n1. Create Savings Account";
        cout << "\n2. Create Checking Account";
        cout << "\n3. Create Fixed Deposit Account";
        cout << "\n4. Deposit Money";
        cout << "\n5. Withdraw Money";
        cout << "\n6. Calculate Interest";
        cout << "\n7. Display Account Info";
        cout << "\n0. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int acc;
            string name;
            double bal, rate;
            cout << "Enter Account Number: ";
            cin >> acc;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Interest Rate: ";
            cin >> rate;
            account = new SavingsAccount(acc, name, bal, rate);
        }
        else if (choice == 2) {
            int acc;
            string name;
            double bal, limit;
            cout << "Enter Account Number: ";
            cin >> acc;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Overdraft Limit: ";
            cin >> limit;
            account = new CheckingAccount(acc, name, bal, limit);
        }
        else if (choice == 3) {
            int acc, term;
            string name;
            double bal;
            cout << "Enter Account Number: ";
            cin >> acc;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Term (months): ";
            cin >> term;
            account = new FixedDepositAccount(acc, name, bal, term);
        }
        else if (choice == 4) {
            double amt;
            cout << "Enter deposit amount: ";
            cin >> amt;
            if (account) account->deposit(amt);
            else cout << "Create an account first!\n";
        }
        else if (choice == 5) {
            double amt;
            cout << "Enter withdraw amount: ";
            cin >> amt;
            if (account) account->withdraw(amt);
            else cout << "Create an account first!\n";
        }
        else if (choice == 6) {
            if (account) account->calculateInterest(); // Polymorphism
            else cout << "Create an account first!\n";
        }
        else if (choice == 7) {
            if (account) account->displayAccountInfo();
            else cout << "Create an account first!\n";
        }
    } while (choice != 0);

    cout << "Thank you for using the Bank System!\n";
    return 0;
}

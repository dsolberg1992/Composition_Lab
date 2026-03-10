// Dan Solberg
// MSCI-272
// 3/9/2026
6
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Transaction {
    string type;
    double amount;
    string timestamp;
};

class BankAccount {
public:
    string* Name;
    double Balance;

    BankAccount(string n, double b) {
        Name = new string(n);
        Balance = b;
    }

    BankAccount(const BankAccount& other) {
        Name = new string(*other.Name);
        Balance = other.Balance;
        transactionHistory = other.transactionHistory;
    }

    BankAccount& operator=(const BankAccount& other) {
        if (this != &other) {
            delete Name;
            Name = new string(*other.Name);
            Balance = other.Balance;
            transactionHistory = other.transactionHistory;
        }
        return *this;
    }

    virtual void deposit(double amount) {
        if (amount > 0) {
            Balance += amount;
            Transaction t = {"Deposit", amount, "3/9/2026"};
            transactionHistory.push_back(t);
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && Balance >= amount) {
            Balance -= amount;
            Transaction t = {"Withdrawal", amount, "3/9/2026"};
            transactionHistory.push_back(t);
        } else {
            cout << "Balance is too small" << endl;
        }
    }

    virtual ~BankAccount() {
        delete Name;
        cout << "Bank account destructor (Name cleared)" << endl;
    }

    BankAccount& operator+=(double amount) {
        if (amount > 0) {
            Balance += amount;
            Transaction t = {"Deposit", amount, "3/9/2026"};
            transactionHistory.push_back(t);
        }
        return *this;
    }

    BankAccount& operator-=(double amount) {
        if (amount > 0 && Balance >= amount) {
            Balance -= amount;
            Transaction t = {"Withdrawal", amount, "3/9/2026"};
            transactionHistory.push_back(t);
        }
        return *this;
    }

    void printHistory() {
        cout << "Transaction History for " << *Name << ":" << endl;
        for (int i = 0; i < transactionHistory.size(); i++) {
            cout << transactionHistory[i].timestamp << " - " << transactionHistory[i].type << ": $" << transactionHistory[i].amount << endl;
        }
    }

    bool operator==(const BankAccount& other) const {
        return *Name == *other.Name;
    }

    bool operator<(const BankAccount& other) const {
        return Balance < other.Balance;
    }

    bool operator>(const BankAccount& other) const {
        return Balance > other.Balance;
    }

    static void printAccount(const BankAccount& account) {
        cout << "Account Holder: " << *account.Name << endl;
        cout << "Current Balance: $" << account.Balance << endl;
    }

    static BankAccount createAccountFromInput() {
        string n;
        double b;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, n);
        cout << "Enter Initial Balance: ";
        cin >> b;
        return BankAccount(n, b);
    }

protected:
    vector<Transaction> transactionHistory;
};

class CheckingAccount : public BankAccount {
private:
    double transactionFee;

public:
    CheckingAccount(string n, double b, double fee) : BankAccount(n, b) {
        transactionFee = fee;
    }

    void withdraw(double amount) override {
        double total = amount + transactionFee;
        if (total > 0 && Balance >= total) {
            Balance -= total;
            Transaction t = {"Withdrawal (with fee)", total, "3/9/2026"};
            transactionHistory.push_back(t);
        }
        else {
            cout << "Balance is too small for withdrawal and transaction fee" << endl;
        }
    }
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(string n, double b, double rate) : BankAccount(n, b) {
        interestRate = rate;
    }

    void calculateInterest() {
        double interest = Balance * interestRate;
        Balance += interest;
        Transaction t = {"Interest", interest, "3/9/2026"};
        transactionHistory.push_back(t);
    }
};

int main() {
    vector<BankAccount*> accounts;

    accounts.push_back(new CheckingAccount("Checking User", 1000.0, 2.0));
    accounts.push_back(new SavingsAccount("Savings User", 2000.0, 0.05));

    double amount;
    int index;
    int x = 0;

    while (x != 7) {
        cout << "----MENU----" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdrawal" << endl;
        cout << "3. Check Balance" << endl;
        cout << "4. Calculate Savings Interest" << endl;
        cout << "5. List Accounts" << endl;
        cout << "6. View Transaction History" << endl;
        cout << "7. Exit" << endl;
        cin >> x;

        switch (x) {
            case 1:
                cout << "Select Account Index" << endl;
                cin >> index;
                cout << "Enter Deposit Amount" << endl;
                cin >> amount;
                accounts[index]->deposit(amount);
                break;
            case 2:
                cout << "Select Account Index" << endl;
                cin >> index;
                cout << "Enter Withdrawal Amount" << endl;
                cin >> amount;
                accounts[index]->withdraw(amount);
                break;
            case 3:
                cout << "Select Account Index" << endl;
                cin >> index;
                BankAccount::printAccount(*accounts[index]);
                break;
            case 4:
                cout << "Select Account Index" << endl;
                cin >> index;
                {
                    SavingsAccount* s = dynamic_cast<SavingsAccount*>(accounts[index]);
                    if (s != nullptr) {
                        s->calculateInterest();
                    } else {
                        cout << "Not a savings account" << endl;
                    }
                }
                break;
            case 5:
                for (int i = 0; i < accounts.size(); i++) {
                    cout << i << ": " << *accounts[i]->Name << endl;
                }
                break;
            case 6:
                cout << "Select Account Index" << endl;
                cin >> index;
                accounts[index]->printHistory();
                break;
        }
    }

    for (int i = 0; i < accounts.size(); i++) {
        delete accounts[i];
    }

    return 0;
}
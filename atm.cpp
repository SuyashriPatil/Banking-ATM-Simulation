#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <vector>
using namespace std;

class Account {
private:
    string username;
    int pin;
    double balance; // Stored in INR

public:
    Account() : username(""), pin(0), balance(0.0) {}

    Account(string uname, int p, double bal = 0.0) {
        username = uname;
        pin = p;
        balance = bal;
    }

    string getUsername() const { return username; }
    int getPin() const { return pin; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!\n";
            return;
        }
        balance += amount;
        cout << "Deposit successful! New balance: ₹" << balance << endl;
        logTransaction("Deposited ₹" + to_string(amount));
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount!\n";
        } else if (amount > balance) {
            cout << "Insufficient funds!\n";
        } else {
            balance -= amount;
            cout << "Withdrawal successful! New balance: ₹" << balance << endl;
            logTransaction("Withdrew ₹" + to_string(amount));
        }
    }

    void checkBalance() const {
        cout << "Your current balance is: ₹ " << balance << endl;
    }

    void saveToFile() const {
        ofstream file("accounts.txt", ios::app);
        file << username << " " << pin << " " << balance << "\n";
        file.close();
    }

    void logTransaction(const string &message) const {
        ofstream logFile(username + "_history.txt", ios::app);
        time_t now = time(0);
        string dt = ctime(&now);
        dt.pop_back();
        logFile << "[" << dt << "] " << message << "\n";
        logFile.close();
    }

    void showHistory() const {
        ifstream file(username + "_history.txt");
        if (!file) {
            cout << "No transaction history found.\n";
            return;
        }
        cout << "\n--- Transaction History ---\n";
        string line;
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    static void updateAccount(const string &uname, double newBalance) {
        vector<Account> all;
        ifstream inFile("accounts.txt");
        string u; int p; double b;

        while (inFile >> u >> p >> b) {
            if (u == uname) b = newBalance;
            all.push_back(Account(u, p, b));
        }
        inFile.close();

        ofstream outFile("accounts.txt");
        for (auto &a : all)
            outFile << a.username << " " << a.pin << " " << a.balance << "\n";
        outFile.close();
    }

    static bool loadAccount(const string &uname, Account &acc) {
        ifstream file("accounts.txt");
        string u; int p; double b;
        while (file >> u >> p >> b) {
            if (u == uname) {
                acc = Account(u, p, b);
                return true;
            }
        }
        return false;
    }
};

// =================== MAIN PROGRAM ===================
int main() {
    int choice;
    while (true) {
        cout << "\n====== ATM SYSTEM (INR) ======\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) {
            string uname;
            int pin;
            cout << "Enter username: ";
            cin >> uname;
            cout << "Set 4-digit PIN: ";
            cin >> pin;

            if (to_string(pin).length() != 4) {
                cout << "PIN must be 4 digits!\n";
                continue;
            }

            Account acc(uname, pin, 0.0);
            acc.saveToFile();
            acc.logTransaction("Account created.");
            cout << "Account created successfully!\n";

        } else if (choice == 2) {
            string uname;
            int pin;
            cout << "Enter username: ";
            cin >> uname;
            cout << "Enter PIN: ";
            cin >> pin;

            Account acc;
            if (Account::loadAccount(uname, acc)) {
                if (acc.getPin() != pin) {
                    cout << "Incorrect PIN!\n";
                    continue;
                }

                cout << "\nLogin successful!\n";
                int option;
                do {
                    cout << "\n--- ATM Menu (INR) ---\n";
                    cout << "1. Check Balance\n";
                    cout << "2. Deposit\n";
                    cout << "3. Withdraw\n";
                    cout << "4. Transaction History\n";
                    cout << "5. Logout\n";
                    cout << "Choose: ";
                    cin >> option;

                    switch (option) {
                        case 1:
                            acc.checkBalance();
                            break;
                        case 2: {
                            double amt;
                            cout << "Enter deposit amount (₹): ";
                            cin >> amt;
                            acc.deposit(amt);
                            Account::updateAccount(uname, acc.getBalance());
                            break;
                        }
                        case 3: {
                            double amt;
                            cout << "Enter withdrawal amount (₹): ";
                            cin >> amt;
                            acc.withdraw(amt);
                            Account::updateAccount(uname, acc.getBalance());
                            break;
                        }
                        case 4:
                            acc.showHistory();
                            break;
                        case 5:
                            cout << "Logging out...\n";
                            break;
                        default:
                            cout << "Invalid option!\n";
                    }
                } while (option != 5);

            } else {
                cout << "Account not found!\n";
            }

        } else if (choice == 3) {
            cout << "Thank you for using the ATM. Goodbye!\n";
            break;
        } else {
            cout << "Invalid option!\n";
        }
    }
    return 0;
}
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <iomanip>  

using namespace std;


void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}


class Account {
private:
    string id, name, pin;
    double balance;

public:
    Account(string id, string name, string pin, double balance) 
        : id(id), name(name), pin(pin), balance(balance) {}

    string getName() { return name; }
    string getPin() { return pin; }
    double getBalance() { return balance; }
    string getId() { return id; }

    void deposit(double amount) { balance += amount; }
    
    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    void setPin(string newPin) { pin = newPin; }

    string toString() {
        stringstream ss;
        ss << id << "," << name << "," << pin << "," << balance;
        return ss.str();
    }
};

class ATM {
private:
    vector<Account> accounts;
    int currentUserIndex;

    void loadAccounts() {
        accounts.clear();
        ifstream file("accounts.txt");
        
        if (!file.is_open()) {
            ofstream outFile("accounts.txt");
            outFile << "101,Admin,1234,500.0" << endl;
            outFile.close();
            file.open("accounts.txt");
        }

        string id, name, pin, balStr;
        while (getline(file, id, ',') && getline(file, name, ',') && 
               getline(file, pin, ',') && getline(file, balStr)) {
            accounts.push_back(Account(id, name, pin, atof(balStr.c_str())));
        }
        file.close();
    }

    void saveAccounts() {
        ofstream file("accounts.txt");
        for (int i = 0; i < (int)accounts.size(); i++) {
            file << accounts[i].toString() << endl;
        }
        file.close();
    }

public:
    ATM() : currentUserIndex(-1) { loadAccounts(); }

    bool login() {
        string name, pin;
        clearScreen();
        cout << "==========================================\n";
        cout << "       WELCOME TO CHRISMONEY STAR BANK        \n";
        cout << "==========================================\n";
        cout << "Enter Account Name: "; cin >> name;
        cout << "Enter PIN: "; cin >> pin;

        for (int i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getName() == name && accounts[i].getPin() == pin) {
                currentUserIndex = i;
                return true;
            }
        }
        return false;
    }

    void showMenu() {
        int choice;
        do {
            clearScreen();
            Account &acc = accounts[currentUserIndex];

            cout << "==========================================\n";
            cout << "             BANKING DASHBOARD            \n";
            cout << "  User: " << acc.getName() << "\n";
            cout << "==========================================\n";
            cout << " 1. [ VIEW ]  Check Balance\n";
            cout << " 2. [ PLUS ]  Deposit Funds\n";
            cout << " 3. [ MINUS]  Withdraw Funds\n";
            cout << " 4. [ EDIT ]  Change PIN\n";
            cout << " 5. [ EXIT ]  Logout\n";
            cout << "------------------------------------------\n";
            cout << "Choice: ";
            
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            clearScreen();
            if (choice == 1) {
                cout << "\n>>> CURRENT BALANCE <<<\n";
                cout << "Total: $" << fixed << setprecision(2) << acc.getBalance() << endl;
                pause();
            }
            else if (choice == 2) {
                double amt; 
                cout << "Enter Deposit Amount: $"; cin >> amt;
                if (amt > 0) {
                    acc.deposit(amt);
                    saveAccounts();
                    cout << "\n[SUCCESS] $" << fixed << setprecision(2) << amt << " deposited.\n";
                } else {
                    cout << "\n[ERROR] Invalid amount.\n";
                }
                pause();
            }
            else if (choice == 3) {
                double amt; 
                cout << "Enter Withdrawal Amount: $"; cin >> amt;
                if (acc.withdraw(amt)) {
                    saveAccounts();
                    cout << "\n[SUCCESS] Please take your cash.\n";
                } else {
                    cout << "\n[ERROR] Insufficient funds!\n";
                }
                pause();
            }
            else if (choice == 4) {
                string p; 
                cout << "Enter New 4-Digit PIN: "; cin >> p;
                acc.setPin(p);
                saveAccounts();
                cout << "\n[SUCCESS] Security PIN updated.\n";
                pause();
            }
        } while (choice != 5);
        
        cout << "\nThank you for using CHRISMONEY STAR BANK. Goodbye!\n";
    }
};


int main() {
    ATM atm;
    if (atm.login()) {
        atm.showMenu();
    } else {
        cout << "\n[ERROR] Invalid Credentials!\n";
    }
    return 0;
}
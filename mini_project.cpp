#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <limits>
#include <fstream>
using namespace std;

struct Transaction {
    string type;
    double amount;
    string timeStr;
};

struct Account {
    string cardNumber;
    string password;
    double balance;
    vector<Transaction> history;
};

// helpers
string now_time_str() {
    time_t t = time(nullptr);
    tm *lt = localtime(&t);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return string(buf);
}

void add_transaction(Account &acc, const string &type, double amount) {
    Transaction tr{type, amount, now_time_str()};
    acc.history.push_back(tr);
}

// ---------------- FILE HANDLING --------------------

void save_account(const Account &acc) {
    ofstream fout("account_data.txt");
    fout << acc.cardNumber << "\n";
    fout << acc.password << "\n";
    fout << acc.balance << "\n";
    fout.close();

    ofstream hout("transaction_history.txt");
    for (const auto &t : acc.history) {
        hout << t.timeStr << "|" << t.type << "|" << t.amount << "\n";
    }
    hout.close();
}

bool load_account(Account &acc) {
    ifstream fin("account_data.txt");
    if (!fin) return false;

    getline(fin, acc.cardNumber);
    getline(fin, acc.password);
    fin >> acc.balance;
    fin.close();

    ifstream hin("transaction_history.txt");
    if (hin) {
        acc.history.clear();
        string line;
        while (getline(hin, line)) {
            size_t p1 = line.find("|");
            size_t p2 = line.find("|", p1 + 1);
            if (p1 == string::npos || p2 == string::npos) continue;

            Transaction t;
            t.timeStr = line.substr(0, p1);
            t.type = line.substr(p1 + 1, p2 - p1 - 1);
            t.amount = stod(line.substr(p2 + 1));
            acc.history.push_back(t);
        }
        hin.close();
    }
    return true;
}

// ---------------------------------------------------

bool authenticate(Account &acc) {
    const int MAX_ATTEMPTS = 3;
    string card, pwd;
    for (int attempt = 1; attempt <= MAX_ATTEMPTS; ++attempt) {
        cout << "Enter card number: ";
        cin >> card;
        cout << "Enter password: ";
        cin >> pwd;

        if (card == acc.cardNumber && pwd == acc.password) {
            cout << "\nLogin successful. Welcome!\n";
            return true;
        } else {
            cout << "Invalid credentials. Attempt " << attempt << " of " << MAX_ATTEMPTS << ".\n";
        }
    }
    cout << "Too many failed attempts. Card locked.\n";
    return false;
}

void show_menu() {
    cout << "\n--- ATM Menu ---\n";
    cout << "1. Check Balance\n";
    cout << "2. Deposit\n";
    cout << "3. Withdraw\n";
    cout << "4. Transaction History\n";
    cout << "5. Change Password\n";
    cout << "6. Logout / Exit\n";
    cout << "Choose option: ";
}

void check_balance(const Account &acc) {
    cout << fixed << setprecision(2);
    cout << "Current balance: ₹" << acc.balance << "\n";
}

void deposit(Account &acc) {
    double amt;
    cout << "Enter amount to deposit: ₹";
    if (!(cin >> amt)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Deposit cancelled.\n";
        return;
    }
    if (amt <= 0) {
        cout << "Amount must be positive. Deposit cancelled.\n";
        return;
    }
    acc.balance += amt;
    add_transaction(acc, "Deposit", amt);
    save_account(acc);
    cout << "Deposit successful. New balance: ₹" << fixed << setprecision(2) << acc.balance << "\n";
}

void withdraw(Account &acc) {
    double amt;
    cout << "Enter amount to withdraw: ₹";
    if (!(cin >> amt)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Withdrawal cancelled.\n";
        return;
    }
    if (amt <= 0) {
        cout << "Amount must be positive. Withdrawal cancelled.\n";
        return;
    }
    if (amt > acc.balance) {
        cout << "Insufficient balance. Withdrawal cancelled.\n";
        return;
    }
    acc.balance -= amt;
    add_transaction(acc, "Withdraw", amt);
    save_account(acc);
    cout << "Withdrawal successful. New balance: ₹" << fixed << setprecision(2) << acc.balance << "\n";
}

void show_history(const Account &acc) {
    if (acc.history.empty()) {
        cout << "No transactions yet.\n";
        return;
    }
    cout << left << setw(20) << "Date/Time" << setw(12) << "Type" << setw(12) << "Amount\n";
    cout << string(44, '-') << "\n";
    for (const auto &t : acc.history) {
        cout << setw(20) << t.timeStr << setw(12) << t.type << "₹" << fixed << setprecision(2) << t.amount << "\n";
    }
}

void change_password(Account &acc) {
    string oldp, newp, newp2;
    cout << "Enter current password: ";
    cin >> oldp;
    if (oldp != acc.password) {
        cout << "Incorrect current password. Password change cancelled.\n";
        return;
    }
    cout << "Enter new password: ";
    cin >> newp;
    cout << "Confirm new password: ";
    cin >> newp2;
    if (newp != newp2) {
        cout << "Passwords do not match. Password change cancelled.\n";
        return;
    }
    if (newp.empty()) {
        cout << "Password cannot be empty. Password change cancelled.\n";
        return;
    }
    acc.password = newp;
    save_account(acc);
    cout << "Password changed successfully.\n";
}

int main() {
    Account user;

    // Load saved data if exists
    if (!load_account(user)) {
        // If no file, create default account
        user.cardNumber = "1234";
        user.password = "1111";
        user.balance = 5000.00;

        add_transaction(user, "InitBalance", user.balance);
        save_account(user);
    }

    cout << "=== Advanced ATM Simulator (With File Handling) ===\n";

    if (!authenticate(user)) return 0;

    int choice = 0;
    while (true) {
        show_menu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid selection. Try again.\n";
            continue;
        }

        switch (choice) {
            case 1: check_balance(user); break;
            case 2: deposit(user); break;
            case 3: withdraw(user); break;
            case 4: show_history(user); break;
            case 5: change_password(user); break;
            case 6:
                cout << "Logging out. Thank you!\n";
                return 0;
            default:
                cout << "Invalid option. Try again.\n";
        }
    }
    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────────
//  Account Class
// ─────────────────────────────────────────────
class Account {
private:
    int    accountNumber;
    string holderName;
    string accountType;   // "Savings" or "Current"
    double balance;
    string createdDate;

public:
    // ── Constructors ──────────────────────────
    Account() : accountNumber(0), balance(0.0) {}

    Account(int accNo, const string& name, const string& type, double initialBalance)
        : accountNumber(accNo), holderName(name), accountType(type), balance(initialBalance) {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        createdDate = buf;
    }

    // ── Getters ───────────────────────────────
    int    getAccountNumber() const { return accountNumber; }
    string getHolderName()    const { return holderName; }
    string getAccountType()   const { return accountType; }
    double getBalance()       const { return balance; }
    string getCreatedDate()   const { return createdDate; }

    // ── Setters ───────────────────────────────
    void setHolderName(const string& name) { holderName = name; }

    // ── Transactions ──────────────────────────
    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    // ── File I/O ──────────────────────────────
    void writeToFile(ofstream& out) const {
        out << accountNumber << "\n"
            << holderName    << "\n"
            << accountType   << "\n"
            << fixed << setprecision(2) << balance << "\n"
            << createdDate   << "\n";
    }

    bool readFromFile(ifstream& in) {
        if (!(in >> accountNumber)) return false;
        in.ignore();
        getline(in, holderName);
        getline(in, accountType);
        in >> balance;
        in.ignore();
        getline(in, createdDate);
        return true;
    }

    // ── Display ───────────────────────────────
    void display() const {
        cout << "\n";
        cout << "  ┌─────────────────────────────────────┐\n";
        cout << "  │         ACCOUNT DETAILS              │\n";
        cout << "  ├─────────────────────────────────────┤\n";
        cout << "  │  Account No  : " << left << setw(22) << accountNumber  << "│\n";
        cout << "  │  Holder Name : " << left << setw(22) << holderName     << "│\n";
        cout << "  │  Type        : " << left << setw(22) << accountType    << "│\n";
        cout << "  │  Balance     : Rs. " << left << setw(18)
             << (to_string((int)balance) + "." + to_string((int)((balance - (int)balance) * 100))) << "│\n";
        cout << "  │  Created     : " << left << setw(22) << createdDate    << "│\n";
        cout << "  └─────────────────────────────────────┘\n";
    }
};


// ─────────────────────────────────────────────
//  Transaction Log
// ─────────────────────────────────────────────
struct TransactionRecord {
    int    accountNumber;
    string type;    // DEPOSIT / WITHDRAW / CREATE
    double amount;
    double balanceAfter;
    string timestamp;
};

void logTransaction(const TransactionRecord& rec) {
    ofstream log("transactions.dat", ios::app);
    if (!log) return;
    log << rec.accountNumber << " "
        << rec.type          << " "
        << fixed << setprecision(2) << rec.amount       << " "
        << fixed << setprecision(2) << rec.balanceAfter << " "
        << rec.timestamp     << "\n";
}

string currentTimestamp() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return buf;
}


// ─────────────────────────────────────────────
//  Bank Class  (manages all accounts)
// ─────────────────────────────────────────────
class Bank {
private:
    vector<Account> accounts;
    const string dataFile = "accounts.dat";

    // ── Find account by number ─────────────────
    Account* findAccount(int accNo) {
        for (auto& acc : accounts)
            if (acc.getAccountNumber() == accNo) return &acc;
        return nullptr;
    }

    // ── Generate next account number ──────────
    int nextAccountNumber() const {
        int maxNo = 1000;
        for (const auto& acc : accounts)
            if (acc.getAccountNumber() > maxNo) maxNo = acc.getAccountNumber();
        return maxNo + 1;
    }

public:
    // ── Load from file ────────────────────────
    void loadAccounts() {
        accounts.clear();
        ifstream in(dataFile);
        if (!in) return;
        Account acc;
        while (acc.readFromFile(in)) accounts.push_back(acc);
    }

    // ── Save to file ──────────────────────────
    void saveAccounts() const {
        ofstream out(dataFile);
        for (const auto& acc : accounts) acc.writeToFile(out);
    }

    // ── Create Account ────────────────────────
    void createAccount() {
        string name, type;
        double initialDeposit;

        cout << "\n  ─── Create New Account ───\n";
        cout << "  Enter holder name      : ";
        cin.ignore();
        getline(cin, name);

        cout << "  Account type (1=Savings / 2=Current) : ";
        int t; cin >> t;
        type = (t == 2) ? "Current" : "Savings";

        cout << "  Initial deposit (Rs.)  : ";
        cin >> initialDeposit;

        if (initialDeposit < 0) {
            cout << "  [!] Initial deposit cannot be negative.\n";
            return;
        }

        int accNo = nextAccountNumber();
        accounts.emplace_back(accNo, name, type, initialDeposit);
        saveAccounts();

        TransactionRecord rec{accNo, "CREATE", initialDeposit, initialDeposit, currentTimestamp()};
        logTransaction(rec);

        cout << "\n  [✓] Account created successfully!\n";
        cout << "      Your Account Number : " << accNo << "\n";
    }

    // ── Deposit ───────────────────────────────
    void depositAmount() {
        int accNo; double amount;
        cout << "\n  ─── Deposit ───\n";
        cout << "  Enter account number : "; cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) { cout << "  [!] Account not found.\n"; return; }

        cout << "  Enter deposit amount : Rs. "; cin >> amount;
        if (acc->deposit(amount)) {
            saveAccounts();
            TransactionRecord rec{accNo, "DEPOSIT", amount, acc->getBalance(), currentTimestamp()};
            logTransaction(rec);
            cout << "  [✓] Rs. " << fixed << setprecision(2) << amount << " deposited.\n";
            cout << "      New Balance : Rs. " << fixed << setprecision(2) << acc->getBalance() << "\n";
        } else {
            cout << "  [!] Invalid amount.\n";
        }
    }

    // ── Withdraw ──────────────────────────────
    void withdrawAmount() {
        int accNo; double amount;
        cout << "\n  ─── Withdrawal ───\n";
        cout << "  Enter account number : "; cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) { cout << "  [!] Account not found.\n"; return; }

        cout << "  Current Balance : Rs. " << fixed << setprecision(2) << acc->getBalance() << "\n";
        cout << "  Enter withdrawal amount : Rs. "; cin >> amount;

        if (acc->withdraw(amount)) {
            saveAccounts();
            TransactionRecord rec{accNo, "WITHDRAW", amount, acc->getBalance(), currentTimestamp()};
            logTransaction(rec);
            cout << "  [✓] Rs. " << fixed << setprecision(2) << amount << " withdrawn.\n";
            cout << "      New Balance : Rs. " << fixed << setprecision(2) << acc->getBalance() << "\n";
        } else {
            cout << "  [!] Insufficient balance or invalid amount.\n";
        }
    }

    // ── Balance Enquiry ───────────────────────
    void balanceEnquiry() {
        int accNo;
        cout << "\n  ─── Balance Enquiry ───\n";
        cout << "  Enter account number : "; cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) { cout << "  [!] Account not found.\n"; return; }
        acc->display();
    }

    // ── Display All Accounts ──────────────────
    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "\n  [!] No accounts found.\n";
            return;
        }
        cout << "\n  ─── All Accounts ───\n";
        cout << "  " << left
             << setw(12) << "Acc. No."
             << setw(22) << "Holder Name"
             << setw(12) << "Type"
             << setw(14) << "Balance (Rs.)"
             << "Created\n";
        cout << "  " << string(72, '-') << "\n";
        for (const auto& acc : accounts) {
            cout << "  " << left
                 << setw(12) << acc.getAccountNumber()
                 << setw(22) << acc.getHolderName()
                 << setw(12) << acc.getAccountType()
                 << setw(14) << fixed << setprecision(2) << acc.getBalance()
                 << acc.getCreatedDate() << "\n";
        }
    }

    // ── View Transaction History ──────────────
    void viewTransactions() {
        int accNo;
        cout << "\n  ─── Transaction History ───\n";
        cout << "  Enter account number (0 = all) : "; cin >> accNo;

        ifstream log("transactions.dat");
        if (!log) { cout << "  [!] No transactions found.\n"; return; }

        cout << "\n  " << left
             << setw(10) << "Acc. No."
             << setw(10) << "Type"
             << setw(12) << "Amount"
             << setw(14) << "Balance After"
             << "Timestamp\n";
        cout << "  " << string(68, '-') << "\n";

        string type, timestamp;
        int no; double amount, bal;
        bool found = false;

        while (log >> no >> type >> amount >> bal) {
            log.ignore();
            getline(log, timestamp);
            if (accNo != 0 && no != accNo) continue;
            found = true;
            cout << "  " << left
                 << setw(10) << no
                 << setw(10) << type
                 << setw(12) << fixed << setprecision(2) << amount
                 << setw(14) << fixed << setprecision(2) << bal
                 << timestamp << "\n";
        }
        if (!found) cout << "  [!] No transactions for this account.\n";
    }

    // ── Delete Account ────────────────────────
    void deleteAccount() {
        int accNo;
        cout << "\n  ─── Delete Account ───\n";
        cout << "  Enter account number : "; cin >> accNo;

        auto it = accounts.begin();
        for (; it != accounts.end(); ++it)
            if (it->getAccountNumber() == accNo) break;

        if (it == accounts.end()) {
            cout << "  [!] Account not found.\n"; return;
        }

        char confirm;
        cout << "  Confirm delete account " << accNo << " ? (y/n) : ";
        cin >> confirm;
        if (confirm == 'y' || confirm == 'Y') {
            accounts.erase(it);
            saveAccounts();
            cout << "  [✓] Account " << accNo << " deleted.\n";
        } else {
            cout << "  [!] Deletion cancelled.\n";
        }
    }
};


// ─────────────────────────────────────────────
//  UI Helpers
// ─────────────────────────────────────────────
void printBanner() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║      BANKING MANAGEMENT SYSTEM           ║\n";
    cout << "  ║      Built with C++ | OOP | File I/O     ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n";
}

void printMenu() {
    cout << "\n";
    cout << "  ┌─────────────────────────────────────┐\n";
    cout << "  │              MAIN MENU              │\n";
    cout << "  ├─────────────────────────────────────┤\n";
    cout << "  │  1.  Create New Account             │\n";
    cout << "  │  2.  Deposit Amount                 │\n";
    cout << "  │  3.  Withdraw Amount                │\n";
    cout << "  │  4.  Balance Enquiry                │\n";
    cout << "  │  5.  View All Accounts              │\n";
    cout << "  │  6.  Transaction History            │\n";
    cout << "  │  7.  Delete Account                 │\n";
    cout << "  │  0.  Exit                           │\n";
    cout << "  └─────────────────────────────────────┘\n";
    cout << "  Enter choice : ";
}


// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    Bank bank;
    bank.loadAccounts();
    printBanner();

    int choice;
    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount();      break;
            case 2: bank.depositAmount();      break;
            case 3: bank.withdrawAmount();     break;
            case 4: bank.balanceEnquiry();     break;
            case 5: bank.displayAllAccounts(); break;
            case 6: bank.viewTransactions();   break;
            case 7: bank.deleteAccount();      break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "\n  [!] Invalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

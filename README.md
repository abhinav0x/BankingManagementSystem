# 🏦 Banking Management System

A console-based **Banking Management System** built in **C++** demonstrating Object-Oriented Programming (OOP) principles and File Handling for persistent data storage.

---

## 📌 Features

- ✅ **Create Account** — Open Savings or Current accounts with auto-generated account numbers
- ✅ **Deposit** — Add funds to any account
- ✅ **Withdraw** — Withdraw funds with balance validation
- ✅ **Balance Enquiry** — View full account details
- ✅ **View All Accounts** — List every account in a formatted table
- ✅ **Transaction History** — Per-account or all-account log of every operation
- ✅ **Delete Account** — Remove an account with confirmation prompt
- ✅ **Persistent Storage** — All accounts and transactions saved to `.dat` files

---

## 🛠️ Tech Stack

| Component | Detail |
|-----------|--------|
| Language | C++ (C++11 or later) |
| Paradigm | Object-Oriented Programming |
| Storage | File Handling (`fstream`) |
| Build | g++ / any C++ compiler |

---

## 🧱 OOP Concepts Used

| Concept | Where Applied |
|---------|---------------|
| **Classes & Objects** | `Account` and `Bank` classes encapsulate all data and behaviour |
| **Encapsulation** | Private data members with public getters/setters in `Account` |
| **Inheritance** | `Account` is the base data model consumed by `Bank` |
| **Data Abstraction** | `Bank` hides file I/O and account management from `main()` |

---

## 📁 Project Structure

```
BankingManagementSystem/
│
├── banking.cpp        # Full source code
├── accounts.dat       # Auto-created — stores account records
├── transactions.dat   # Auto-created — stores transaction log
└── README.md
```

---

## 🚀 How to Run

### Prerequisites
- g++ compiler (GCC 7+ recommended)

### Compile
```bash
g++ -o banking banking.cpp
```

### Run
```bash
./banking          # Linux / macOS
banking.exe        # Windows
```

---

## 📷 Sample Output

```
  ╔══════════════════════════════════════════╗
  ║      BANKING MANAGEMENT SYSTEM           ║
  ║      Built with C++ | OOP | File I/O     ║
  ╚══════════════════════════════════════════╝

  ┌─────────────────────────────────────┐
  │              MAIN MENU              │
  ├─────────────────────────────────────┤
  │  1.  Create New Account             │
  │  2.  Deposit Amount                 │
  │  3.  Withdraw Amount                │
  │  4.  Balance Enquiry                │
  │  5.  View All Accounts              │
  │  6.  Transaction History            │
  │  7.  Delete Account                 │
  │  0.  Exit                           │
  └─────────────────────────────────────┘
```

---

## 📂 File Storage Format

**accounts.dat** — one account per 5 lines:
```
1001
Abhinav Raj
Savings
5000.00
2025-03-15
```

**transactions.dat** — space-separated log:
```
1001 CREATE  5000.00 5000.00 2025-03-15 10:30:00
1001 DEPOSIT 2000.00 7000.00 2025-03-15 11:00:00
1001 WITHDRAW 500.00 6500.00 2025-03-15 11:15:00
```

---

## 👨‍💻 Author

**Abhinav Raj**  
B.Tech — Geoinformatics, NSUT New Delhi  
GitHub: [@abhinav0x](https://github.com/abhinav0x)

---

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).

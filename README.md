# Bank Management System (C++)

A console-based banking system written in C++ that simulates basic bank operations such as managing clients, handling transactions, and managing system users with permissions.

---

## ✨ Features

### 👥 Client Management
- Show all clients
- Add new client
- Update client information
- Delete client
- Find client by account number
- Clear all clients

### 💰 Transactions
- Deposit
- Withdraw
- Calculate total balance of all clients

### 👤 User Management
- Login system (username & password)
- Add / Update / Delete users
- User permissions system (role-based access)
- Full access or custom permissions

### 📁 Data Storage
- Uses text files for data persistence
- Clients stored in `Clyents_Data.txt`
- Users stored in `Users_Data.txt`

---

## 🛠 Technologies Used
- C++
- File Handling (fstream)
- Structs & Enums
- Console-based UI

---

## ▶️ How to Run

### Requirements
- C++ compiler (g++ recommended)
- Windows OS (uses `Windows.h`, `Sleep`, `cls`)

### Compile
```bash
g++ main.cpp -o bank

# CodeAlpha_LoginRegistrationSystem
## 👤 Student Information | Field | Details | |---|---|
| **Student Name** | Muhammad Faiq Rehman | | **Student ID** | CA/DF1/229329 | | **Internship Domain** | C++ Programming | | **Batch** | 1st August 2026 – 31st August 2026 | | **Organization** | CodeAlpha |
## 📌 Task **Task 2 – Login and Registration System**
A console-based C++ program implementing user registration and login functionality with persistent, file-based credential storage.
## ✨ Features
- User registration with duplicate username detection - Password confirmation during signup - Credentials stored persistently in `users.txt` - Passwords are hashed before storage (not stored in plain text) - Login function validates username and password - Clear success/error messages for both flows - Input validation (no empty/whitespace usernames or passwords)
## 🛠 Technologies Used - C++17
- Standard Library: `<iostream>`, `<fstream>`, `<unordered_map>`, `<string>` - File I/O for persistent storage
## ▶ ```bash g++ -std=c++17 -o login_system main.cpp
./login_system ```
## 📥 Sample Run ```
1. Register 2. Login 3. Exit
How to Compile & RunEnter your choice: 1
--- Register New Account --Choose a username (no spaces): faiq123
Choose a password (no spaces, min 4 characters): ******** Confirm password: ********
Registration successful! You can now log in as "faiq123". ```
## ⚠ Note
This implementation uses a simple custom hash function for educational purposes. Production systems should use industry-standard hashing algorithms such as **bcrypt** or **argon2**.
## 📂 Project Structure ```
CodeAlpha_LoginRegistrationSystem/ ├── main.cpp ├── users.txt (auto-generated on first run)
└── README.md ```
## 📄 About CodeAlpha
This project was developed as part of the **CodeAlpha C++ Programming Internship**. 🔗 [www.codealpha.tech](https://www.codealpha.tech)

/*
 * CodeAlpha Internship - C++ Programming
 * Task 2: Login and Registration System
 *
 * Description:
 * This program implements a simple console-based Login/Registration
 * system. User credentials (username + a simple hashed password) are
 * stored persistently in a text file "users.txt". The program checks
 * for duplicate usernames during registration, and validates
 * credentials during login.
 *
 * Note: This is an educational example. Real production systems should
 * use proper cryptographic hashing (bcrypt/argon2) and never store
 * plain or weakly-hashed passwords like this.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <limits>

using namespace std;

const string USER_FILE = "users.txt";

// A very simple hash function to avoid storing plain-text passwords.
// (For learning purposes only - NOT cryptographically secure.)
unsigned long simpleHash(const string& str) {
    unsigned long hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + (unsigned char)c; // hash * 33 + c
    }
    return hash;
}

// Loads all existing users (username -> hashed password) from the file
unordered_map<string, unsigned long> loadUsers() {
    unordered_map<string, unsigned long> users;
    ifstream file(USER_FILE);
    string username;
    unsigned long hashedPass;

    if (file.is_open()) {
        while (file >> username >> hashedPass) {
            users[username] = hashedPass;
        }
        file.close();
    }
    return users;
}

// Appends a new user record to the file
void saveUser(const string& username, unsigned long hashedPass) {
    ofstream file(USER_FILE, ios::app);
    if (file.is_open()) {
        file << username << " " << hashedPass << "\n";
        file.close();
    } else {
        cout << "Error: Could not open user database file.\n";
    }
}

// Basic validation: username/password must be non-empty and have no spaces
bool isValidInput(const string& input) {
    if (input.empty()) return false;
    for (char c : input) {
        if (isspace((unsigned char)c)) return false;
    }
    return true;
}

// Handles new user registration
void registerUser() {
    string username, password, confirmPassword;
    unordered_map<string, unsigned long> users = loadUsers();

    cout << "\n--- Register New Account ---\n";

    do {
        cout << "Choose a username (no spaces): ";
        cin >> username;

        if (!isValidInput(username)) {
            cout << "Invalid username. Try again.\n";
            continue;
        }
        if (users.find(username) != users.end()) {
            cout << "Username already exists. Please choose another.\n";
            username = ""; // force retry
        }
    } while (!isValidInput(username) || users.find(username) != users.end());

    do {
        cout << "Choose a password (no spaces, min 4 characters): ";
        cin >> password;

        if (!isValidInput(password) || password.length() < 4) {
            cout << "Invalid password. Must be at least 4 characters, no spaces.\n";
            continue;
        }

        cout << "Confirm password: ";
        cin >> confirmPassword;

        if (password != confirmPassword) {
            cout << "Passwords do not match. Try again.\n";
        }
    } while (!isValidInput(password) || password.length() < 4 || password != confirmPassword);

    unsigned long hashedPass = simpleHash(password);
    saveUser(username, hashedPass);

    cout << "\nRegistration successful! You can now log in as \"" << username << "\".\n";
}

// Handles user login
void loginUser() {
    string username, password;
    unordered_map<string, unsigned long> users = loadUsers();

    cout << "\n--- Login ---\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    auto it = users.find(username);
    if (it == users.end()) {
        cout << "\nLogin failed: Username not found.\n";
        return;
    }

    unsigned long hashedInput = simpleHash(password);
    if (it->second == hashedInput) {
        cout << "\nLogin successful! Welcome back, " << username << ".\n";
    } else {
        cout << "\nLogin failed: Incorrect password.\n";
    }
}

// Displays the main menu and handles navigation
void showMenu() {
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "     LOGIN & REGISTRATION SYSTEM\n";
        cout << "=========================================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    } while (choice != 3);
}

int main() {
    showMenu();
    return 0;
}

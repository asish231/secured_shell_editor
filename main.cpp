#include <iostream>
#include <string>
#include <limits>
#include "auth.h"
#include "shell.h"

using namespace std;

void displayMainMenu() {
    cout << "\n========================================\n";
    cout << "  Secure File Management System\n";
    cout << "========================================\n";
    cout << "1. Register New User\n";
    cout << "2. Login\n";
    cout << "3. Exit\n";
    cout << "========================================\n";
    cout << "Enter choice: ";
}

void registerUser(Authentication& auth) {
    string username, password, confirmPassword;
    
    cout << "\n--- User Registration ---\n";
    cout << "Enter username: ";
    cin >> username;
    
    cout << "Enter password: ";
    cin >> password;
    
    cout << "Confirm password: ";
    cin >> confirmPassword;
    
    if (password != confirmPassword) {
        cout << "Error: Passwords do not match.\n";
        return;
    }
    
    if (password.length() < 6) {
        cout << "Error: Password must be at least 6 characters long.\n";
        return;
    }
    
    if (auth.registerUser(username, password)) {
        cout << "Registration successful! You can now login.\n";
    } else {
        cout << "Error: Username already exists.\n";
    }
}

void loginUser(Authentication& auth) {
    string username, password;
    
    cout << "\n--- User Login ---\n";
    cout << "Enter username: ";
    cin >> username;
    
    cout << "Enter password: ";
    cin >> password;
    
    if (auth.loginUser(username, password)) {
        string lastLogin = auth.getLastLogin(username);
        cout << "Login successful!\n";
        cout << "Last login: " << lastLogin << "\n";
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        Shell shell(&auth);
        shell.run();
    } else {
        cout << "Error: Invalid username or password.\n";
    }
}

int main() {
    Authentication auth;
    int choice;
    
    while (true) {
        displayMainMenu();
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                registerUser(auth);
                break;
                
            case 2:
                loginUser(auth);
                break;
                
            case 3:
                cout << "Thank you for using Secure File Management System.\n";
                cout << "Goodbye!\n";
                return 0;
                
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
    
    return 0;
}

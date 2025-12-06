#include "auth.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include <iomanip>

Authentication::Authentication() : isLoggedIn(false), currentUser("") {
    loadUserDatabase();
}

string Authentication::generateSalt() {
    const char charset[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string salt;
    srand(time(0));
    
    for (int i = 0; i < 16; i++) {
        salt += charset[rand() % (sizeof(charset) - 1)];
    }
    
    return salt;
}

string Authentication::hashPassword(const string& password, const string& salt) {
    string combined = password + salt;
    unsigned long hash = 5381;
    
    for (char c : combined) {
        hash = ((hash << 5) + hash) + c;
    }
    
    stringstream ss;
    ss << hex << hash;
    return ss.str();
}

string Authentication::getCurrentTimestamp() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    stringstream ss;
    ss << setfill('0') << setw(2) << ltm->tm_mday << "/"
       << setfill('0') << setw(2) << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year) << " "
       << setfill('0') << setw(2) << ltm->tm_hour << ":"
       << setfill('0') << setw(2) << ltm->tm_min << ":"
       << setfill('0') << setw(2) << ltm->tm_sec;
    
    return ss.str();
}

bool Authentication::loadUserDatabase() {
    ifstream file("users.db");
    if (!file.is_open()) {
        return false;
    }
    
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        UserCredentials cred;
        
        getline(ss, cred.username, ':');
        getline(ss, cred.salt, ':');
        getline(ss, cred.passwordHash, ':');
        getline(ss, cred.lastLogin);
        
        userDatabase[cred.username] = cred;
    }
    
    file.close();
    return true;
}

bool Authentication::saveUserDatabase() {
    ofstream file("users.db");
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& pair : userDatabase) {
        const UserCredentials& cred = pair.second;
        file << cred.username << ":" << cred.salt << ":" 
             << cred.passwordHash << ":" << cred.lastLogin << endl;
    }
    
    file.close();
    return true;
}

bool Authentication::registerUser(const string& username, const string& password) {
    if (userDatabase.find(username) != userDatabase.end()) {
        return false;
    }
    
    UserCredentials cred;
    cred.username = username;
    cred.salt = generateSalt();
    cred.passwordHash = hashPassword(password, cred.salt);
    cred.lastLogin = "Never";
    
    userDatabase[username] = cred;
    return saveUserDatabase();
}

bool Authentication::loginUser(const string& username, const string& password) {
    if (userDatabase.find(username) == userDatabase.end()) {
        return false;
    }
    
    UserCredentials& cred = userDatabase[username];
    string hashedInput = hashPassword(password, cred.salt);
    
    if (hashedInput == cred.passwordHash) {
        currentUser = username;
        isLoggedIn = true;
        cred.lastLogin = getCurrentTimestamp();
        saveUserDatabase();
        return true;
    }
    
    return false;
}

void Authentication::logoutUser() {
    currentUser = "";
    isLoggedIn = false;
}

string Authentication::getCurrentUser() const {
    return currentUser;
}

bool Authentication::isUserLoggedIn() const {
    return isLoggedIn;
}

string Authentication::getLastLogin(const string& username) {
    if (userDatabase.find(username) != userDatabase.end()) {
        return userDatabase[username].lastLogin;
    }
    return "Unknown";
}

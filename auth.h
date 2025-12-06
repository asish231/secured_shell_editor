#ifndef AUTH_H
#define AUTH_H

#include <string>
#include <map>

using namespace std;

struct UserCredentials {
    string username;
    string salt;
    string passwordHash;
    string lastLogin;
};

class Authentication {
private:
    map<string, UserCredentials> userDatabase;
    string currentUser;
    bool isLoggedIn;
    
    string generateSalt();
    string hashPassword(const string& password, const string& salt);
    bool loadUserDatabase();
    bool saveUserDatabase();
    string getCurrentTimestamp();
    
public:
    Authentication();
    bool registerUser(const string& username, const string& password);
    bool loginUser(const string& username, const string& password);
    void logoutUser();
    string getCurrentUser() const;
    bool isUserLoggedIn() const;
    string getLastLogin(const string& username);
};

#endif

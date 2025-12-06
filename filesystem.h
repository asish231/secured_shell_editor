#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <string>
#include <vector>

using namespace std;

class FileSystem {
private:
    string currentUser;
    string userDirectory;
    
    string encryptDecrypt(const string& data, char key);
    bool createUserDirectory();
    string getBackupFilename(const string& filename);
    
public:
    FileSystem(const string& username);
    bool createFile(const string& filename);
    bool deleteFile(const string& filename);
    bool fileExists(const string& filename);
    vector<string> listFiles();
    string readFile(const string& filename);
    bool writeFile(const string& filename, const string& content, bool createBackup = true);
    bool renameFile(const string& oldName, const string& newName);
    vector<string> searchInFile(const string& filename, const string& searchTerm);
};

#endif

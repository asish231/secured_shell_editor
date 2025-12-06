#include "filesystem.h"
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <ctime>

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
#else
    #include <dirent.h>
#endif

FileSystem::FileSystem(const string& username) : currentUser(username) {
    userDirectory = "userdata/" + username + "/";
    createUserDirectory();
}

bool FileSystem::createUserDirectory() {
    #ifdef _WIN32
        _mkdir("userdata");
        _mkdir(userDirectory.c_str());
    #else
        mkdir("userdata", 0777);
        mkdir(userDirectory.c_str(), 0777);
    #endif
    return true;
}

string FileSystem::encryptDecrypt(const string& data, char key) {
    string result = data;
    for (size_t i = 0; i < data.length(); i++) {
        result[i] = data[i] ^ key;
    }
    return result;
}

string FileSystem::getBackupFilename(const string& filename) {
    time_t now = time(0);
    stringstream ss;
    ss << userDirectory << ".backup_" << filename << "_" << now;
    return ss.str();
}

bool FileSystem::createFile(const string& filename) {
    string filepath = userDirectory + filename;
    
    if (fileExists(filename)) {
        return false;
    }
    
    ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }
    
    file.close();
    return true;
}

bool FileSystem::deleteFile(const string& filename) {
    string filepath = userDirectory + filename;
    
    if (!fileExists(filename)) {
        return false;
    }
    
    return remove(filepath.c_str()) == 0;
}

bool FileSystem::fileExists(const string& filename) {
    string filepath = userDirectory + filename;
    ifstream file(filepath);
    return file.good();
}

vector<string> FileSystem::listFiles() {
    vector<string> files;
    
    #ifdef _WIN32
        WIN32_FIND_DATA findData;
        HANDLE hFind = FindFirstFile((userDirectory + "*").c_str(), &findData);
        
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                string filename = findData.cFileName;
                if (filename != "." && filename != ".." && 
                    filename.find(".backup_") == string::npos) {
                    files.push_back(filename);
                }
            } while (FindNextFile(hFind, &findData));
            FindClose(hFind);
        }
    #else
        DIR* dir = opendir(userDirectory.c_str());
        if (dir != nullptr) {
            struct dirent* entry;
            while ((entry = readdir(dir)) != nullptr) {
                string filename = entry->d_name;
                if (filename != "." && filename != ".." && 
                    filename.find(".backup_") == string::npos) {
                    files.push_back(filename);
                }
            }
            closedir(dir);
        }
    #endif
    
    return files;
}

string FileSystem::readFile(const string& filename) {
    string filepath = userDirectory + filename;
    
    ifstream file(filepath);
    if (!file.is_open()) {
        return "";
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    string encrypted = buffer.str();
    return encryptDecrypt(encrypted, 'K');
}

bool FileSystem::writeFile(const string& filename, const string& content, bool createBackup) {
    string filepath = userDirectory + filename;
    
    if (createBackup && fileExists(filename)) {
        string oldContent = readFile(filename);
        string backupPath = getBackupFilename(filename);
        ofstream backup(backupPath);
        if (backup.is_open()) {
            string encrypted = encryptDecrypt(oldContent, 'K');
            backup << encrypted;
            backup.close();
        }
    }
    
    ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }
    
    string encrypted = encryptDecrypt(content, 'K');
    file << encrypted;
    file.close();
    
    return true;
}

bool FileSystem::renameFile(const string& oldName, const string& newName) {
    string oldPath = userDirectory + oldName;
    string newPath = userDirectory + newName;
    
    if (!fileExists(oldName) || fileExists(newName)) {
        return false;
    }
    
    return rename(oldPath.c_str(), newPath.c_str()) == 0;
}

vector<string> FileSystem::searchInFile(const string& filename, const string& searchTerm) {
    vector<string> results;
    string content = readFile(filename);
    
    if (content.empty()) {
        return results;
    }
    
    stringstream ss(content);
    string line;
    int lineNumber = 1;
    
    while (getline(ss, line)) {
        if (line.find(searchTerm) != string::npos) {
            stringstream result;
            result << "Line " << lineNumber << ": " << line;
            results.push_back(result.str());
        }
        lineNumber++;
    }
    
    return results;
}

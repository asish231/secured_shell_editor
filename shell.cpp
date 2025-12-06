#include "shell.h"
#include <iostream>
#include <sstream>

Shell::Shell(Authentication* authentication) : auth(authentication), historyIndex(0) {
    fs = new FileSystem(auth->getCurrentUser());
    editor = new Editor(fs);
}

Shell::~Shell() {
    delete fs;
    delete editor;
}

void Shell::displayPrompt() {
    cout << auth->getCurrentUser() << "@safarnow:~$ ";
}

void Shell::displayHelp() {
    cout << "\nAvailable Commands:\n";
    cout << "  create <filename>       - Create a new file\n";
    cout << "  open <filename>         - Open and view a file\n";
    cout << "  edit <filename>         - Edit a file\n";
    cout << "  delete <filename>       - Delete a file\n";
    cout << "  rename <old> <new>      - Rename a file\n";
    cout << "  list                    - List all files\n";
    cout << "  search <file> <term>    - Search for text in file\n";
    cout << "  history                 - Show command history\n";
    cout << "  clear                   - Clear screen\n";
    cout << "  help                    - Show this help message\n";
    cout << "  logout                  - Logout from system\n";
    cout << "  exit                    - Exit application\n";
}

void Shell::addToHistory(const string& command) {
    commandHistory.push_back(command);
}

void Shell::processCommand(const string& input) {
    if (input.empty()) {
        return;
    }
    
    addToHistory(input);
    
    stringstream ss(input);
    string command;
    ss >> command;
    
    if (command == "create") {
        string filename;
        ss >> filename;
        
        if (filename.empty()) {
            cout << "Usage: create <filename>\n";
            return;
        }
        
        if (fs->createFile(filename)) {
            cout << "File '" << filename << "' created successfully.\n";
        } else {
            cout << "Error: File already exists or cannot be created.\n";
        }
        
    } else if (command == "open") {
        string filename;
        ss >> filename;
        
        if (filename.empty()) {
            cout << "Usage: open <filename>\n";
            return;
        }
        
        if (!fs->fileExists(filename)) {
            cout << "Error: File does not exist.\n";
            return;
        }
        
        string content = fs->readFile(filename);
        cout << "\n--- " << filename << " ---\n";
        cout << content << "\n";
        cout << "--- End of file ---\n";
        
    } else if (command == "edit") {
        string filename;
        ss >> filename;
        
        if (filename.empty()) {
            cout << "Usage: edit <filename>\n";
            return;
        }
        
        editor->openFile(filename);
        editor->run();
        
    } else if (command == "delete") {
        string filename;
        ss >> filename;
        
        if (filename.empty()) {
            cout << "Usage: delete <filename>\n";
            return;
        }
        
        cout << "Are you sure you want to delete '" << filename << "'? (y/n): ";
        string confirm;
        getline(cin, confirm);
        
        if (confirm == "y" || confirm == "Y") {
            if (fs->deleteFile(filename)) {
                cout << "File deleted successfully.\n";
            } else {
                cout << "Error: File does not exist or cannot be deleted.\n";
            }
        } else {
            cout << "Delete cancelled.\n";
        }
        
    } else if (command == "rename") {
        string oldName, newName;
        ss >> oldName >> newName;
        
        if (oldName.empty() || newName.empty()) {
            cout << "Usage: rename <oldname> <newname>\n";
            return;
        }
        
        if (fs->renameFile(oldName, newName)) {
            cout << "File renamed successfully.\n";
        } else {
            cout << "Error: Cannot rename file.\n";
        }
        
    } else if (command == "list") {
        vector<string> files = fs->listFiles();
        
        if (files.empty()) {
            cout << "No files found.\n";
        } else {
            cout << "\nYour files:\n";
            for (const string& file : files) {
                cout << "  - " << file << "\n";
            }
        }
        
    } else if (command == "search") {
        string filename, searchTerm;
        ss >> filename;
        getline(ss, searchTerm);
        
        if (searchTerm.length() > 0 && searchTerm[0] == ' ') {
            searchTerm = searchTerm.substr(1);
        }
        
        if (filename.empty() || searchTerm.empty()) {
            cout << "Usage: search <filename> <search term>\n";
            return;
        }
        
        if (!fs->fileExists(filename)) {
            cout << "Error: File does not exist.\n";
            return;
        }
        
        vector<string> results = fs->searchInFile(filename, searchTerm);
        
        if (results.empty()) {
            cout << "No matches found.\n";
        } else {
            cout << "\nSearch results for '" << searchTerm << "' in " << filename << ":\n";
            for (const string& result : results) {
                cout << result << "\n";
            }
        }
        
    } else if (command == "history") {
        if (commandHistory.empty()) {
            cout << "No command history.\n";
        } else {
            cout << "\nCommand History:\n";
            for (size_t i = 0; i < commandHistory.size(); i++) {
                cout << "  " << i + 1 << ": " << commandHistory[i] << "\n";
            }
        }
        
    } else if (command == "clear") {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
        
    } else if (command == "help") {
        displayHelp();
        
    } else if (command == "logout") {
        cout << "Logging out...\n";
        auth->logoutUser();
        
    } else if (command == "exit") {
        cout << "Exiting application...\n";
        auth->logoutUser();
        exit(0);
        
    } else {
        cout << "Unknown command: " << command << "\n";
        cout << "Type 'help' for available commands.\n";
    }
}

void Shell::run() {
    cout << "\nWelcome, " << auth->getCurrentUser() << "!\n";
    cout << "Type 'help' for available commands.\n";
    
    while (auth->isUserLoggedIn()) {
        displayPrompt();
        
        string input;
        getline(cin, input);
        
        processCommand(input);
    }
}

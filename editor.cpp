#include "editor.h"
#include <iostream>
#include <sstream>

Editor::Editor(FileSystem* filesystem) : fs(filesystem), modified(false) {}

void Editor::displayContent() {
    cout << "\n--- File Contents ---\n";
    if (lines.empty()) {
        cout << "(empty file)\n";
    } else {
        for (size_t i = 0; i < lines.size(); i++) {
            cout << i + 1 << ": " << lines[i] << "\n";
        }
    }
    cout << "---------------------\n";
}

void Editor::displayHelp() {
    cout << "\nEditor Commands:\n";
    cout << "  i         - Insert mode (add lines)\n";
    cout << "  d <line>  - Delete line number\n";
    cout << "  v         - View file contents\n";
    cout << "  w         - Write/save file\n";
    cout << "  q         - Quit editor\n";
    cout << "  h         - Show this help\n";
}

void Editor::openFile(const string& filename) {
    currentFile = filename;
    
    if (!fs->fileExists(filename)) {
        cout << "File does not exist. Creating new file.\n";
        fs->createFile(filename);
        lines.clear();
    } else {
        string content = fs->readFile(filename);
        lines.clear();
        
        stringstream ss(content);
        string line;
        while (getline(ss, line)) {
            lines.push_back(line);
        }
    }
}

void Editor::run() {
    cout << "\n=== Text Editor ===\n";
    cout << "Editing: " << currentFile << "\n";
    displayHelp();
    displayContent();
    
    string command;
    while (true) {
        cout << "\nEditor> ";
        getline(cin, command);
        
        if (command.empty()) {
            continue;
        }
        
        if (command == "i") {
            cout << "Insert mode. Enter text (empty line to finish):\n";
            string line;
            while (true) {
                cout << "> ";
                getline(cin, line);
                if (line.empty()) {
                    break;
                }
                lines.push_back(line);
                modified = true;
            }
            cout << "Insert mode ended.\n";
            
        } else if (command[0] == 'd' && command.length() > 2) {
            int lineNum = atoi(command.substr(2).c_str());
            if (lineNum > 0 && lineNum <= (int)lines.size()) {
                lines.erase(lines.begin() + lineNum - 1);
                modified = true;
                cout << "Line " << lineNum << " deleted.\n";
            } else {
                cout << "Invalid line number.\n";
            }
            
        } else if (command == "v") {
            displayContent();
            
        } else if (command == "w") {
            stringstream content;
            for (size_t i = 0; i < lines.size(); i++) {
                content << lines[i];
                if (i < lines.size() - 1) {
                    content << "\n";
                }
            }
            
            if (fs->writeFile(currentFile, content.str())) {
                cout << "File saved successfully.\n";
                modified = false;
            } else {
                cout << "Error saving file.\n";
            }
            
        } else if (command == "q") {
            if (modified) {
                cout << "File has unsaved changes. Save before quitting? (y/n): ";
                string response;
                getline(cin, response);
                if (response == "y" || response == "Y") {
                    stringstream content;
                    for (size_t i = 0; i < lines.size(); i++) {
                        content << lines[i];
                        if (i < lines.size() - 1) {
                            content << "\n";
                        }
                    }
                    fs->writeFile(currentFile, content.str());
                    cout << "File saved.\n";
                }
            }
            cout << "Exiting editor.\n";
            break;
            
        } else if (command == "h") {
            displayHelp();
            
        } else {
            cout << "Unknown command. Type 'h' for help.\n";
        }
    }
}

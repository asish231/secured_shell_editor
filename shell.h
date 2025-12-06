#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include "auth.h"
#include "filesystem.h"
#include "editor.h"

using namespace std;

class Shell {
private:
    Authentication* auth;
    FileSystem* fs;
    Editor* editor;
    vector<string> commandHistory;
    int historyIndex;
    
    void displayPrompt();
    void displayHelp();
    void processCommand(const string& command);
    void addToHistory(const string& command);
    
public:
    Shell(Authentication* authentication);
    ~Shell();
    void run();
};

#endif

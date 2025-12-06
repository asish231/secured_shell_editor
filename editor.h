#ifndef EDITOR_H
#define EDITOR_H

#include <string>
#include <vector>
#include "filesystem.h"

using namespace std;

class Editor {
private:
    FileSystem* fs;
    string currentFile;
    vector<string> lines;
    bool modified;
    
    void displayContent();
    void displayHelp();
    
public:
    Editor(FileSystem* filesystem);
    void openFile(const string& filename);
    void run();
};

#endif

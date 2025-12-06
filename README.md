# Secure File Management System with Hashed Authentication

A complete file management system built in C++ that provides secure user authentication, encrypted file storage, and a command-line interface similar to Linux terminals.

## Table of Contents

1. [Project Overview](#project-overview)
2. [System Features](#system-features)
3. [Technical Architecture](#technical-architecture)
4. [Installation and Setup](#installation-and-setup)
5. [User Guide](#user-guide)
6. [System Modules](#system-modules)
7. [Security Features](#security-features)
8. [File Structure](#file-structure)
9. [Command Reference](#command-reference)
10. [Technical Specifications](#technical-specifications)
11. [Future Enhancements](#future-enhancements)

---

## Project Overview

This project is a secure file management system that allows multiple users to create accounts, login securely, and manage their personal files in an isolated environment. Each user has their own directory where they can create, edit, delete, and search files. The system includes password hashing for security and file encryption for data protection.

### Key Objectives

- Provide secure user authentication with password hashing and salting
- Allow users to manage files in their personal workspace
- Implement file encryption to protect user data
- Create a command-line interface similar to Linux terminals
- Maintain command history for user convenience
- Automatic backup system for file safety

### Why This Project Matters

This system demonstrates real-world software engineering concepts including security, file handling, modular programming, and user interface design. It shows how operating systems manage user accounts and file permissions at a fundamental level.

---

## System Features

### 1. User Authentication System

**Registration**
- Users can create new accounts with username and password
- Passwords must be at least 6 characters long
- Password confirmation to prevent typos
- Duplicate username prevention

**Login**
- Secure login with username and password
- Password hashing with salt for security
- Last login timestamp display
- Session management

**Logout**
- Clean session termination
- Return to main menu

### 2. File Management Operations

**Create Files**
- Create new empty files in user directory
- Automatic directory creation for new users
- Duplicate file name prevention

**Open and View Files**
- Read and display file contents
- Automatic decryption of encrypted files
- Clean formatted output

**Edit Files**
- Built-in text editor similar to nano
- Insert new lines of text
- Delete specific lines by number
- View current file contents
- Save changes with backup creation
- Unsaved changes warning

**Delete Files**
- Remove files from user directory
- Confirmation prompt before deletion
- Error handling for non-existent files

**Rename Files**
- Change file names within user directory
- Validation to prevent conflicts

**List Files**
- Display all files in user directory
- Excludes backup files from listing
- Shows empty directory message when needed

**Search in Files**
- Search for specific text within files
- Display matching lines with line numbers
- Case-sensitive search

### 3. Advanced Features

**File Encryption**
- All files encrypted using XOR cipher
- Automatic encryption on save
- Automatic decryption on read
- Protects data from unauthorized access

**Automatic Backup System**
- Creates backup before overwriting files
- Timestamp-based backup naming
- Preserves previous versions
- Backup files stored in same directory

**Command History**
- Tracks all commands entered
- Display history with numbering
- Useful for repeating operations

**Session Management**
- Maintains user session after login
- Automatic logout on exit
- Clean session handling

---

## Technical Architecture

### System Design

The system follows a modular architecture with clear separation of concerns. Each module handles a specific aspect of the system functionality.

### Module Breakdown

**1. Authentication Module (auth.cpp, auth.h)**

Responsibilities:
- User registration and credential storage
- Password hashing with salt generation
- Login verification
- Session management
- Last login tracking

Key Components:
- UserCredentials structure for storing user data
- Password hashing algorithm (DJB2 hash)
- Salt generation using random characters
- Database file operations for persistence

**2. File System Module (filesystem.cpp, filesystem.h)**

Responsibilities:
- File creation, deletion, and renaming
- File reading and writing with encryption
- Directory management per user
- Backup file creation
- File search functionality

Key Components:
- XOR encryption/decryption
- User directory isolation
- Backup filename generation
- File existence checking

**3. Editor Module (editor.cpp, editor.h)**

Responsibilities:
- Text editing interface
- Line-based editing operations
- File content display
- Save and quit functionality

Key Components:
- Insert mode for adding text
- Delete command for removing lines
- View command for displaying content
- Write command for saving changes

**4. Shell Module (shell.cpp, shell.h)**

Responsibilities:
- Command interpretation
- User interaction interface
- Command history management
- Help system

Key Components:
- Command parser
- Command execution dispatcher
- History tracking
- Prompt display

**5. Main Application (main.cpp)**

Responsibilities:
- Application entry point
- Main menu display
- User registration flow
- Login flow
- Application lifecycle management

---

## Installation and Setup

### Prerequisites

- C++ compiler (g++, MinGW, or Visual Studio)
- C++11 or higher support
- Windows, Linux, or macOS operating system

### Compilation Instructions

**For Windows using g++:**

```bash
g++ main.cpp auth.cpp filesystem.cpp editor.cpp shell.cpp -o filemanager.exe
```

**For Linux or macOS:**

```bash
g++ main.cpp auth.cpp filesystem.cpp editor.cpp shell.cpp -o filemanager
chmod +x filemanager
```

**Using the provided build script (Windows):**

```bash
build.bat
```

### First Run

When you run the application for the first time:

1. The program creates a users.db file for storing credentials
2. A userdata directory is created for storing user files
3. You will see the main menu with registration and login options

---

## User Guide

### Getting Started

**Step 1: Register an Account**

1. Run the application
2. Select option 1 (Register New User)
3. Enter a unique username
4. Enter a password (minimum 6 characters)
5. Confirm your password
6. Registration complete

**Step 2: Login**

1. Select option 2 (Login)
2. Enter your username
3. Enter your password
4. You will see your last login time
5. You are now in the file management shell

### Using the Shell

After logging in, you will see a prompt like this:

```
username@safarnow:~$
```

This is your command prompt where you can enter commands.

### Basic Workflow Example

**Creating and Editing a File:**

```
username@safarnow:~$ create notes.txt
File 'notes.txt' created successfully.

username@safarnow:~$ edit notes.txt
=== Text Editor ===
Editing: notes.txt

Editor> i
Insert mode. Enter text (empty line to finish):
> This is my first note
> I am learning file management
> This system is very useful
>
Insert mode ended.

Editor> w
File saved successfully.

Editor> q
Exiting editor.
```

**Viewing a File:**

```
username@safarnow:~$ open notes.txt

--- notes.txt ---
This is my first note
I am learning file management
This system is very useful
--- End of file ---
```

**Searching in a File:**

```
username@safarnow:~$ search notes.txt learning

Search results for 'learning' in notes.txt:
Line 2: I am learning file management
```

**Listing All Files:**

```
username@safarnow:~$ list

Your files:
  - notes.txt
  - todo.txt
  - ideas.txt
```

**Deleting a File:**

```
username@safarnow:~$ delete old.txt
Are you sure you want to delete 'old.txt'? (y/n): y
File deleted successfully.
```

---

## System Modules

### Authentication Module Details

**Password Security Implementation**

The system uses a hash-and-salt approach for password security:

1. When a user registers, a random 16-character salt is generated
2. The salt is combined with the password
3. The combined string is hashed using the DJB2 algorithm
4. The username, salt, and hash are stored in users.db
5. During login, the entered password is hashed with the stored salt
6. The new hash is compared with the stored hash

This approach ensures that even if the database is compromised, passwords cannot be easily recovered.

**Database Format**

The users.db file stores one user per line in this format:

```
username:salt:passwordhash:lastlogin
```

Example:

```
john:a8Kd9mP2xL5nQ7wE:7b21fe1c000acd:06/12/2025 14:30:45
```

### File System Module Details

**Directory Structure**

Each user gets their own directory:

```
userdata/
  john/
    notes.txt
    todo.txt
    .backup_notes.txt_1733485200
  alice/
    report.txt
    ideas.txt
```

**File Encryption**

All files are encrypted using XOR cipher with a fixed key. This provides basic protection against casual viewing of files. The encryption happens automatically:

- When writing: Plain text is encrypted before saving
- When reading: Encrypted text is decrypted before display

**Backup System**

Before overwriting any file, the system creates a backup:

- Backup files are named: .backup_originalname_timestamp
- Backups are stored in the same user directory
- Backups are hidden from normal file listings
- Multiple backups can exist for the same file

### Editor Module Details

**Editor Commands**

The text editor supports these commands:

- **i** (insert): Add new lines to the file
- **d line_number** (delete): Remove a specific line
- **v** (view): Display current file contents
- **w** (write): Save changes to file
- **q** (quit): Exit editor
- **h** (help): Show command help

**Editor Workflow**

1. File is loaded into memory as a vector of lines
2. User can modify the lines using commands
3. Changes are tracked with a modified flag
4. On save, all lines are written back to file
5. On quit, user is warned if there are unsaved changes

### Shell Module Details

**Command Processing**

The shell processes commands in this order:

1. Display prompt with username
2. Read user input
3. Parse command and arguments
4. Add command to history
5. Execute appropriate function
6. Display result
7. Return to prompt

**Command History**

All commands are stored in a vector and can be viewed with the history command. This helps users remember what operations they performed.

---

## Security Features

### Password Protection

**Hashing Algorithm**

The system uses the DJB2 hash function, which is a simple but effective hashing algorithm. While not as strong as SHA-256, it demonstrates the concept of password hashing.

**Salt Generation**

Each user gets a unique random salt that is:
- 16 characters long
- Contains alphanumeric characters
- Generated at registration time
- Stored with the user credentials

**Why Salting Matters**

Without salt, identical passwords would produce identical hashes. With salt, even if two users have the same password, their hashes will be different.

### File Encryption

**XOR Cipher**

Files are encrypted using XOR operation with a fixed key. This provides:
- Fast encryption and decryption
- Simple implementation
- Basic protection against unauthorized viewing

**Limitations**

XOR cipher with a fixed key is not cryptographically strong. For production systems, AES or similar algorithms should be used.

### Access Control

**User Isolation**

Each user can only access files in their own directory. The file system module enforces this by:
- Creating separate directories per user
- Prefixing all file operations with user directory path
- Preventing directory traversal attacks

---

## File Structure

### Project Files

```
secure_file_system/
  main.cpp              - Application entry point
  auth.h                - Authentication header
  auth.cpp              - Authentication implementation
  filesystem.h          - File system header
  filesystem.cpp        - File system implementation
  editor.h              - Editor header
  editor.cpp            - Editor implementation
  shell.h               - Shell header
  shell.cpp             - Shell implementation
  build.bat             - Build script for Windows
  README.md             - This documentation file
```

### Runtime Files

```
users.db                - User credentials database
userdata/               - User files directory
  username1/            - First user's directory
    file1.txt
    file2.txt
  username2/            - Second user's directory
    notes.txt
```

---

## Command Reference

### Main Menu Commands

| Option | Description |
|--------|-------------|
| 1 | Register a new user account |
| 2 | Login to existing account |
| 3 | Exit the application |

### Shell Commands

| Command | Syntax | Description |
|---------|--------|-------------|
| create | create filename | Create a new empty file |
| open | open filename | View file contents |
| edit | edit filename | Edit file in text editor |
| delete | delete filename | Remove a file (with confirmation) |
| rename | rename oldname newname | Change file name |
| list | list | Show all files in directory |
| search | search filename term | Find text in file |
| history | history | Display command history |
| clear | clear | Clear the screen |
| help | help | Show available commands |
| logout | logout | Logout and return to main menu |
| exit | exit | Logout and close application |

### Editor Commands

| Command | Description |
|---------|-------------|
| i | Enter insert mode to add text |
| d N | Delete line number N |
| v | View current file contents |
| w | Write (save) changes to file |
| q | Quit editor |
| h | Show editor help |

---

## Technical Specifications

### Programming Language

- C++ (C++11 standard or higher)
- Standard Template Library (STL)

### Data Structures Used

- **map**: For storing user credentials (username to UserCredentials)
- **vector**: For storing file lines, command history, search results
- **string**: For all text data
- **stringstream**: For parsing and formatting

### Algorithms Implemented

**DJB2 Hash Function**

```
hash = 5381
for each character c:
    hash = ((hash << 5) + hash) + c
return hash
```

**XOR Encryption**

```
for each character c in data:
    encrypted_c = c XOR key
```

### File I/O Operations

- **ifstream**: Reading from files
- **ofstream**: Writing to files
- **getline**: Reading line by line
- **stringstream**: Converting between strings and streams

### System Calls

- **mkdir**: Creating directories
- **remove**: Deleting files
- **rename**: Renaming files
- **opendir/FindFirstFile**: Listing directory contents

### Platform Compatibility

The code includes platform-specific sections:

**Windows**:
- Uses _mkdir for directory creation
- Uses FindFirstFile for directory listing
- Uses cls for screen clearing

**Linux/macOS**:
- Uses mkdir with permissions
- Uses opendir/readdir for directory listing
- Uses clear for screen clearing

---

## Future Enhancements

### Security Improvements

**Stronger Hashing**
- Implement SHA-256 or bcrypt for password hashing
- Use cryptographically secure random number generator for salt
- Add pepper (server-side secret) to password hashing

**Better Encryption**
- Replace XOR cipher with AES encryption
- Use unique encryption keys per user
- Implement key derivation from user password

**Session Security**
- Add session timeout after inactivity
- Implement session tokens
- Add brute-force protection (login attempt limiting)

### Feature Additions

**File Operations**
- Copy files within user directory
- Move files to subdirectories
- File compression and decompression
- File permissions system

**Editor Enhancements**
- Line editing (modify existing lines)
- Find and replace within editor
- Syntax highlighting for code files
- Multiple file tabs

**User Management**
- Password change functionality
- Account deletion
- User profile information
- Storage quota per user

**Advanced Features**
- File sharing between users
- File versioning system
- Trash/recycle bin for deleted files
- File metadata (creation date, modification date, size)

### User Interface

**Improved Shell**
- Tab completion for commands and filenames
- Up/down arrow for command history navigation
- Color-coded output
- Progress bars for long operations

**GUI Version**
- Desktop application using Qt or wxWidgets
- Graphical file browser
- Visual text editor
- Drag and drop support

### Performance Optimizations

- Lazy loading for large files
- Caching frequently accessed files
- Indexed search for faster file searching
- Asynchronous file operations

### Logging and Monitoring

- Audit log for all file operations
- Login attempt logging
- System event logging
- Error logging with timestamps

---

## Troubleshooting

### Common Issues

**Compilation Errors**

Problem: Cannot find header files
Solution: Ensure all .h and .cpp files are in the same directory

Problem: Linking errors
Solution: Make sure to compile all .cpp files together

**Runtime Errors**

Problem: Cannot create users.db
Solution: Check write permissions in current directory

Problem: Cannot create userdata directory
Solution: Run application with appropriate permissions

Problem: Files not showing in list
Solution: Make sure you are logged in and files exist in your directory

**Login Issues**

Problem: Cannot login after registration
Solution: Ensure password was entered correctly during registration

Problem: Forgot password
Solution: Currently no password recovery. Delete user from users.db and re-register

### Debug Mode

To enable debug output, you can modify the code to print additional information:

- Print hash values during login
- Print file paths during operations
- Print command parsing steps

---

## Project Demonstration

### For College Presentation

**Introduction (2 minutes)**
- Explain the problem: Need for secure file management
- Show the main menu and explain authentication

**Registration Demo (2 minutes)**
- Register a new user
- Explain password hashing and salting
- Show the users.db file format

**File Operations Demo (5 minutes)**
- Login as registered user
- Create a file
- Edit the file using the text editor
- Save and view the file
- Search within the file
- List all files
- Delete a file

**Security Features (3 minutes)**
- Show encrypted file contents in hex editor
- Explain XOR encryption
- Show backup files
- Demonstrate user isolation

**Code Walkthrough (3 minutes)**
- Show modular architecture
- Explain key functions
- Highlight security implementations

### Viva Questions and Answers

**Q: Why did you use XOR encryption instead of AES?**
A: XOR provides a simple demonstration of encryption concepts. For production, AES would be more secure. XOR was chosen for educational purposes and ease of implementation.

**Q: How does password hashing protect user data?**
A: Hashing is a one-way function. Even if someone accesses the database, they cannot reverse the hash to get the original password. Salt ensures that identical passwords have different hashes.

**Q: What happens if two users try to access the system simultaneously?**
A: Currently, the system is single-user. For multi-user support, we would need to implement file locking and concurrent access control.

**Q: How would you scale this system for thousands of users?**
A: We would need to implement a proper database (like SQLite or MySQL), index user data, implement caching, and possibly use a client-server architecture.

**Q: What is the time complexity of file search?**
A: O(n) where n is the number of lines in the file, as we check each line sequentially. This could be improved with indexing.

---

## Credits and License

### Author

This project was developed as an educational demonstration of secure file management systems and authentication mechanisms.

### Purpose

Created for academic purposes to demonstrate:
- Secure authentication implementation
- File system operations
- Modular C++ programming
- Command-line interface design
- Security best practices

### License

This project is provided for educational use. Feel free to modify and extend it for learning purposes.

### Acknowledgments

- Inspired by Linux file systems and terminal interfaces
- Password hashing concepts from modern authentication systems
- Text editor design inspired by nano and vim

---

## Conclusion

This Secure File Management System demonstrates fundamental concepts in system programming, security, and software architecture. It provides a solid foundation for understanding how operating systems manage users and files, how authentication works, and how to build modular, maintainable software.

The project can be extended in numerous ways to add more features, improve security, and enhance user experience. It serves as an excellent learning tool and a strong portfolio project for demonstrating programming skills.

---

**Project Status**: Complete and Functional  
**Last Updated**: December 2025  
**Version**: 1.0  
**Language**: C++  
**Platform**: Cross-platform (Windows, Linux, macOS)

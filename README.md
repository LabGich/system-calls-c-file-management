## Basic File Manager in C

A command-line file management application developed in C using Linux system calls and POSIX directory operations. This project demonstrates how programs interact with the Linux operating system to perform basic file management tasks.

## Features

The application supports the following operations:

List Files: Display files and directories in the current working directory.
Create File: Create a new file.
Read File: Open and display the contents of an existing file.
Write to File: Append content to an existing file or create a new one.
Delete File: Remove a file from the filesystem.
Copy File: Copy the contents of one file into another.
Exit: Safely terminate the application.

## Technologies Used

C Programming Language
GCC Compiler
Linux (Ubuntu through WSL)
POSIX APIs
Linux file management interfaces

##System Calls and Functions

Function       Purpose
open()         Opens or creates files
read()         Reads data from files
write()        Writes data to files
close()        Closes file descriptors
unlink()       Deletes files
opendir()      Opens directories
readdir()      Reads directory entries
closedir()     Closes directories

These interfaces demonstrate how applications interact with the operating system when managing files and directories.

## Project Structure

text
basic-file-manager/
│
├── filemanager.c
├── README.md
└── .gitignore

## Requirements

Linux operating system or Windows 11 with WSL2 and Ubuntu.
GCC compiler.
Basic knowledge of C programming.

## Installation and Execution

1. Clone the repository
bash
git clone https://github.com/YOUR_USERNAME/basic-file-manager.git

2. Navigate into the project directory
bash
cd basic-file-manager

3. Compile the program
bash
gcc filemanager.c -o filemanager

4. Execute the application
bash
./filemanager

## Example Output

text
===== BASIC FILE MANAGER =====
1. List Files
2. Create File
3. Read File
4. Write to File
5. Delete File
6. Copy File
7. Exit

Enter your choice: 1

## --- Files in Current Directory ---

filemanager.c
README.md

## Learning Objectives

This project was developed to strengthen students understanding of:

Linux system programming.
File descriptors and file operations.
Reading and writing data using low-level interfaces.
File creation and deletion.
Directory handling.
Interaction between applications and the operating system.

## Future Improvements

Potential enhancements include:

Create and remove directories.
Rename files.
Display file permissions and sizes.
Navigate between directories.
Improve input validation and error handling.
Add a graphical user interface.

## Development Environment

Developed using C on Ubuntu Linux through Windows Subsystem for Linux (WSL).

## Author
Developed as a practical Systems Programming project to teach/tutor/explore Linux file management and operating system interfaces.
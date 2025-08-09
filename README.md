# File Analysis Tools
A collection of simple command-line tools written in C++ for basic file analysis. These tools are designed for educational purposes to demonstrate fundamental concepts of file parsing, byte searching, and malware signature scanning.

## Tools Included
This repository contains the following applications, each in its own directory:

### **1. File Header Reader**
A basic utility that reads and displays the first two bytes of any given file. This is often useful for quickly identifying a file's type by its "magic number" (e.g., `MZ` for Windows executables, `PK` for ZIP archives).

**Purpose:** Helps in the initial stage of file analysis to guess the file format.

### **2. Byte Search**
A simple tool to search for a specific string (sequence of bytes) within a single file. If the string is found, the tool reports the offset (position) where it was located.

**Purpose:** Useful for finding specific data, strings, or known byte patterns inside a binary file.

### **3. Malware String Scanner**
This tool scans every file within a specified directory for a hardcoded signature string ("MALWARE"). It reports which files contain the signature and at what offset.

**Purpose:** Demonstrates a very basic form of signature-based malware scanning.

### **4. PE Scanner**
A more advanced tool designed to analyze Windows Portable Executable (PE) files. It can:

- Identify if a file is a valid PE file.

- Parse PE section headers.

- Search for a given string throughout the entire file.

- Specifically search for a string within the executable sections of the file.

**Purpose:** Provides a deeper look into the structure of executable files and demonstrates how to target analysis on specific parts of a binary, such as the code sections.

## How to Use
Each application is a standalone C++ source file. To use them, you need a C++ compiler like `g++`.

### Compilation
Navigate into the specific application's directory and compile the source file using the following command:

```bash
# Example for FileHeaderReader
cd "Application 1 - File Header Reader"
g++ FileHeaderReader.cpp -o FileHeaderReader

# Example for PE Scanner (on Windows/MinGW)
cd "Application 4 - PE Scanner"
g++ pe_scanner.cpp -o pe_scanner -static
```
### Execution
Run the compiled executable from the command line, providing the required arguments.

```bash
# Example for FileHeaderReader
./FileHeaderReader /path/to/your/file.exe

# Example for ByteSearch
./ByteSearch /path/to/your/file.dat "search_string"

# Example for MalwareStringScanner
./MalwareStringScanner /path/to/directory/

# Example for PE Scanner
./pe_scanner /path/to/directory/ "search_string"
```


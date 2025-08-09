# PE Scanner

**PE Scanner** is a C++ tool that scans Portable Executable (PE) files (such as `.exe` and `.dll`) within a given directory (recursively) to search for a specific string.  
It can detect occurrences of the string anywhere in the file or specifically within executable sections of the PE.

## Features

- Recursively scans directories for PE files.
- Verifies files by checking the `MZ` and `PE` signatures.
- Extracts section information, including:
  - Section name
  - Raw offset and size
  - Executable flag
- Searches for a given string:
  - In the entire file
  - Specifically within executable sections
- Prints offsets where matches are found.

## How It Works

1. **File Validation**  
   Checks the file signature (`MZ`) and PE header (`PE\0\0`) to confirm it's a valid Portable Executable.

2. **Section Table Parsing**  
   Reads the PE section table to identify section boundaries, sizes, and flags.

3. **String Search**  
   Searches for the user-specified string in:
   - The entire file content
   - Executable sections (marked with `IMAGE_SCN_MEM_EXECUTE`)

4. **Recursive Search**  
   Uses `std::filesystem` to traverse directories and process all matching files.

## Usage

Compile with a modern C++ compiler that supports `<filesystem>` (C++17 or newer).

### Requirements
- C++17 or later
- Windows OS (uses `<windows.h>`)
- Compiler with `<filesystem>` support


### Compilation (MinGW / g++)
```bash
g++ -std=c++17 -O2 -o pe_scanner pe_scanner.cpp
```

## Run
```bash
pe_scanner <directory_path> <search_string>
```

### Example:
```bash
pe_scanner C:\Windows "MALWARE"
```

This will recursively scan all PE files in `C:\Windows` and search for the string `MALWARE`.

### Output Example
```bash
C:\path\to\file.exe: String "MALWARE" found in file at offset 12345.
String "MALWARE" found in section .text at offset 678.
```
If no matches are found:
```bash
String "MALWARE" not found in file.
String "MALWARE" was not found in any executable section.
```

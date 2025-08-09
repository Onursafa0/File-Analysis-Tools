# Malware String Scanner

MalwareStringScanner is a simple C++ command-line tool that scans all regular files in a given directory to search for the string `"MALWARE"`. For each file, it reports whether the string is found, and if so, at which byte offset.

## Features

- Recursively scans files in a specified directory
- Reads files in binary mode to ensure accurate search
- Reports the exact offset of the found string `"MALWARE"`
- Simple and easy to use

## Build and Run

### Requirements

- A C++17 compatible compiler (e.g., `g++` 7 or later, `clang++` 7 or later)
- C++ standard library with `<filesystem>` support

### Build

Open a terminal and run the following command:

```bash
g++ -std=c++17 -o MalwareStringScanner MalwareStringScanner.cpp
```


## Usage

```bash
./MalwareStringScanner <directory_path>
```
- **<directory_path>**: Path to the directory containing files to scan.

## Example

```bash
./MalwareStringScanner /home/user/documents
```
## Output

```bash
/home/user/documents/file1.txt: FOUND (at offset 1234)
/home/user/documents/file2.bin: NOT FOUND
```

## How it works
The program iterates through every regular file in the specified directory. For each file, it opens the file in binary mode, reads its entire content into memory, and searches for the substring "MALWARE". If the substring is found, it prints the file path and the offset where the substring starts; otherwise, it prints that the string was not found.

## Limitations
- Currently, the program only scans the specified directory and does not recurse into subdirectories.

- Reading entire files into memory may be inefficient for very large files.
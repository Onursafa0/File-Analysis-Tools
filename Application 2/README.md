# Byte Search

ByteSearch is a simple command-line utility written in C++ that searches for a specific string within a file at the byte level. It reports the exact offset (position) where the search string is found inside the file.

## Features

- Searches for an exact byte sequence in any file (binary or text).
- Returns the byte offset where the search string occurs.
- Moves the search one byte at a time to find all occurrences if extended.
- Handles binary files safely.

## Usage

```bash
ByteSearch.exe <file_path> <search_string>
```

- `<file_path>`: Path to the file to be searched.
- `<search_string>`: The string to search for inside the file.

## Example

```bash
ByteSearch.exe example.bin MALWARE
```


This command searches for the string `"MALWARE"` in the file `example.bin` and outputs the byte offset where it is found.

## Output

- If the string is found, the program prints:

```bash
"MALWARE" found at offset 128.
```


## Notes

- The search is case-sensitive.
- The program reads the file in binary mode, so it works with any file type.
- The program stops at the first occurrence of the search string.

## Compilation

To compile the program with g++, use:

```bash
g++ -o ByteSearch ByteSearch.cpp
```


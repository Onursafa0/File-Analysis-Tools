# File Header Reader

This is a simple C++ program that reads and prints the first two bytes of a specified file in binary mode.

## Usage

```bash
./FileHeaderReader <file_path>
```

**<file_path>**: The path to the file whose first two bytes you want to read.

## Description
- The program expects a single command-line argument specifying the path to the file.

- It opens the file in binary mode.

- Reads the first two bytes.

- Prints the two bytes as characters to the standard output.

- If the file cannot be opened or read, it prints an error message to standard error.

## Example

```bash
./FileHeaderReader sample.bin
```

## Output

```bash
First two bytes of the file: XY
```
(The output displays the first two bytes of the file as characters.)

## Error Handling
- If no file path is provided, the program prints usage instructions.

- If the file cannot be opened or read, it prints an appropriate error message.

## Compilation
Compile the program using a C++ compiler, for example:

```bash
g++ -o FileHeaderReader FileHeaderReader.cpp
```

## Notes
- The program reads bytes as characters and prints them directly; non-printable bytes might appear as gibberish.

- Modify the output section if you want to display bytes in hexadecimal or another format.
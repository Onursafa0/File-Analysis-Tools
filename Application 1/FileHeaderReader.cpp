#include <iostream>     
#include <fstream>       
#include <string>       

using namespace std;

int main(int argc, char *argv[]) {
    // Check the number of command line arguments
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <file_path>\n"; // Write error message to standard error output
        return 1; // Terminate the program with error code 1
    }

    // Open the file in binary mode
    ifstream file(argv[1], ios::binary);
    // If the file cannot be opened, print an error message and exit
    if (!file.is_open()) {
        cerr << "Failed to open the file.\n";
        return 1; // Terminate the program with error code 1
    }

    // Define a character array to store the first two bytes of the file
    char first_two_bytes[2];
    // Read the first two bytes from the file
    if (file.read(first_two_bytes, 2)) {
        // If reading is successful, print the first two bytes
        cout << "First two bytes of the file: " << first_two_bytes[0] << first_two_bytes[1] << "\n";
    } else {
        // If reading fails, print an error message and exit
        cerr << "Failed to read the file.\n";
        return 1; // Terminate the program with error code 1
    }

    // Close the file
    file.close();
    return 0; // Terminate the program with success code 0
}

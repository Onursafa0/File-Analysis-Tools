#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

using namespace std;

int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <file_path> <search_string>\n";
        return 1;
    }

    // Open the file in read mode (binary)
    ifstream file(argv[1], ios::binary);
    if (!file.is_open()) {
        cerr << "Failed to open the file.\n";
        return 1;
    }

    // Get the search string
    string search_string = argv[2];
    // Set buffer size to the length of the search string
    char buffer[search_string.size()];
    // Variable to store the found offset
    long offset = 0;
    // Flag to indicate if the search string is found
    bool found = false;

    // Read the file and search
    while (file.read(buffer, search_string.size())) {
        // Get the current file position
        offset = file.tellg();
        // Compare buffer with search string
        if (memcmp(buffer, search_string.c_str(), search_string.size()) == 0) {
            // If match found, print message
            cout << "\"" << search_string << "\" found at offset " << offset << ".\n";
            found = true;
            break;
        }
        // Move file reading position one byte forward
        file.seekg(1, ios::cur);
    }

    // If no match found, print message
    if (!found) {
        cout << "\"" << search_string << "\" not found in the file.\n";
    }

    // Close the file
    file.close();
    return 0;
}

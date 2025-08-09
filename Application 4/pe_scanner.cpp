#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <windows.h>

using namespace std;
namespace fs = filesystem;

// Structure to hold section names and offsets in a PE file
struct SectionInfo {
    string name;
    size_t offset;
    size_t size;
    bool executable;
};

// Function to check if the given file is a PE (Portable Executable) file
bool isPEFile(ifstream& file) {
    char signature[2];
    file.seekg(0, ios::beg); // Go to the beginning of the file
    file.read(signature, 2); // Read the first 2 bytes

    // Check if the first 2 bytes are "MZ" (Portable Executable file signature)
    return signature[0] == 'M' && signature[1] == 'Z';
}

// Function to retrieve section information from a PE file
vector<SectionInfo> getSectionInfo(ifstream& file) {
    vector<SectionInfo> sections;

    // Determine offsets required to read the PE header
    file.seekg(0x3C, ios::beg); // PE header offset
    uint32_t peOffset;
    file.read(reinterpret_cast<char*>(&peOffset), sizeof(peOffset));

    // Move to NT header
    file.seekg(peOffset, ios::beg);
    uint32_t signature;
    file.read(reinterpret_cast<char*>(&signature), sizeof(signature));
    if (signature != 0x4550) { // Check for "PE\0\0"
        cerr << "Not a valid PE file" << endl;
        return sections;
    }

    // Read the file header
    file.seekg(peOffset + 0x6, ios::beg);
    uint16_t numOfSections;
    file.read(reinterpret_cast<char*>(&numOfSections), sizeof(numOfSections));

    // Skip optional header
    file.seekg(peOffset + 0x18 + 0x60, ios::beg);

    // Read the section table
    for (int i = 0; i < numOfSections; i++) {
        SectionInfo section;
        char name[8];
        file.read(name, 8);
        section.name = string(name, 8);
        size_t nullPos = section.name.find('\0');
        if (nullPos != string::npos) {
            section.name.erase(nullPos);
        }

        file.seekg(4, ios::cur); // Virtual size
        file.seekg(4, ios::cur); // Virtual address

        uint32_t rawSize;
        file.read(reinterpret_cast<char*>(&rawSize), sizeof(rawSize));
        uint32_t rawAddress;
        file.read(reinterpret_cast<char*>(&rawAddress), sizeof(rawAddress));

        section.offset = rawAddress;
        section.size = rawSize;

        file.seekg(4, ios::cur); // Reserved

        uint32_t characteristics;
        file.read(reinterpret_cast<char*>(&characteristics), sizeof(characteristics));

        section.executable = characteristics & IMAGE_SCN_MEM_EXECUTE; // Check executable flag
        sections.push_back(section);

        // Move to the next section
        file.seekg(16, ios::cur);
    }

    return sections;
}

// Function to search for a specific string inside a given section
bool searchInSection(ifstream& file, const SectionInfo& section, const string& searchTerm) {
    file.seekg(section.offset, ios::beg);
    vector<char> buffer(section.size);
    if (!file.read(buffer.data(), section.size)) {
        cerr << "Error reading section: " << section.name << endl;
        return false;
    }

    string content(buffer.begin(), buffer.end());
    size_t pos = content.find(searchTerm);
    if (pos != string::npos) {
        cout << "String \"" << searchTerm << "\" found in section " << section.name 
             << " at offset " << pos << "." << endl;
        return true;
    }

    return false;
}

// Function to search for a specific string in a given file
void searchInFile(const string& filepath, const string& searchTerm) {
    ifstream file(filepath, ios::binary); // Open file in binary mode
    if (!file) { // If the file cannot be opened
        cerr << "Failed to open file: " << filepath << endl;
        return;
    }

    // Check if it's a PE file
    if (!isPEFile(file)) {
        cerr << "Not a valid PE file: " << filepath << endl;
        return;
    }

    // Get section information
    vector<SectionInfo> sections = getSectionInfo(file);
    if (sections.empty()) {
        cerr << "Could not retrieve section information: " << filepath << endl;
        return;
    }

    // Search in the entire file
    file.seekg(0, ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, ios::beg);
    vector<char> buffer(fileSize);
    if (!file.read(buffer.data(), fileSize)) {
        cerr << "Error reading file: " << filepath << endl;
        return;
    }

    string content(buffer.begin(), buffer.end());
    size_t pos = content.find(searchTerm);
    if (pos != string::npos) {
        cout << "String \"" << searchTerm << "\" found in file at offset " << pos << "." << endl;
    } else {
        cout << "String \"" << searchTerm << "\" not found in file." << endl;
    }

    // Search only within executable sections
    bool foundInExecutable = false;
    for (const auto& section : sections) {
        if (section.executable) {
            if (searchInSection(file, section, searchTerm)) {
                foundInExecutable = true;
            }
        }
    }

    if (!foundInExecutable) {
        cout << "String \"" << searchTerm << "\" was not found in any executable section." << endl;
    }
}

// Function to recursively search for PE format files in the given directory
void searchPEFilesRecursive(const string& directory, const string& searchTerm) {
    for (const auto& entry : fs::recursive_directory_iterator(directory)) { // For each entry in the directory and subdirectories
        string filepath = entry.path().string(); // Get the file path

        // Process only if it's a file
        if (fs::is_regular_file(entry.status())) {
            cout << filepath << ": ";
            searchInFile(filepath, searchTerm); // Search for the given string
        } else {
            cerr << filepath << ": Not a valid file." << endl;
        }
    }
}

// Main program
int main(int argc, char* argv[]) {
    if (argc < 3) { // Check usage correctness
        cerr << "Usage: " << argv[0] << " <directory_path> <search_string>" << endl;
        return 1; // Exit on incorrect usage
    }

    string directory = argv[1]; // Get directory path from command line
    string searchTerm = argv[2]; // Get search string from command line

    // Search recursively for PE format files
    searchPEFilesRecursive(directory, searchTerm);

    return 0; // Exit successfully
}

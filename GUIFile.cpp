#include "GUIFile.hpp"
#include <fstream>
#include <sstream>

void FileChecker(std::string filename)
{

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: File does not exist or is not readable.\n";
        return;
    }

    if (file.peek() == std::ifstream::traits_type::eof()) {
        std::cerr << "Error: File is empty.\n";
        return;
    }
}

void LoadFile(std::string filename)
{
    std::ifstream file(filename);
    std::string word;

    if (file) {
        while (file >> word) { // Read word by word until the end of file
            std::cout << word << std::endl; // Process the word
        }
        file.close();
    } else {
        std::cerr << "Error opening file: " << filename << std::endl;
    }
}

GUIFile::GUIFile(std::string filename) 
    : n_file(filename) 
{
    FileChecker(filename);
    LoadFile(filename);
}

void GUIFile::test(){
    std::cout << "You loaded " << n_file << std::endl;
}
#include "GUIFile.hpp"
#include <fstream>
#include <sstream>
#include <sys/stat.h>

void FileChecker(std::string filename)
{
    struct stat buffer;

    if (stat(filename.c_str(), &buffer) != 0) {
        std::cerr << "Error: File does not exist.\n";
        return;
    }

    std::ifstream file(filename);
    if (!file.good()) {
        std::cerr << "Error: File is not readable.\n";
        return;
    }

    if (buffer.st_size == 0) {
        std::cerr << "Error: File is empty.\n";
        return;
    }
}

GUIFile::GUIFile(std::string filename) 
    : n_file(filename) 
{
    FileChecker(filename);
}

void GUIFile::test(){
    std::cout << "You loaded " << n_file << std::endl;
}
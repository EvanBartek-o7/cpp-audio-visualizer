#include "../GUIFile.hpp"
#include <iostream>

int main(){
    GUIFile file;
    file.LoadFile("cookies");
    file.LoadFile("../XML_files/sample1.xml");
    file.getBoxes(true);
    file.getLines(true);
    file.LoadFile("../XML_files/sample2.xml");
    file.getBoxes(true);
    file.getLines(true);
}



#include "../GUIFile.hpp"
#include <iostream>

int main(){
    GUIFile file("cookies");
    file.test();

    GUIFile file2("../XML_files/sample1.xml");
    file2.test();

    GUIFile file3("../XML_files/sample3.xml");
}



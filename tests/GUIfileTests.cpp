#include "../GUIFile.hpp"
#include <iostream>

int main(){
    GUIFile file;
    // file.LoadFile("cookies");
    // file.LoadFile("../XML_files/sample1.xml");
    // file.getBoxes(true);
    // file.getLines(true);
    file.LoadFile("../XML_files/sample2.xml");
    file.getBoxes(true);
    file.getLines(true);
    file.addBox(vec2(10.0f, 10.0f), vec2(50.0f, 50.0f),  vec3(0.0f, 255.0f, 0.0f));
    file.getBoxes(true);
    file.writeFile("../XML_files/created.xml");
}



#include "../GUIFile.hpp"
#include <iostream>

int main(){
    GUIFile file;
    // file.LoadFile("cookies");
    // file.LoadFile("../XML_files/sample1.xml");
    // file.getBoxes(true);
    // file.getLines(true);
    // file.LoadFile("../XML_files/sample2.xml");
    file.addBox(vec2(10.0f, 10.0f), vec2(50.0f, 50.0f),  vec3(0.0f, 255.0f, 0.0f));

    std::vector<Box>   boxes  = file.getBoxes();

    Box b = file.getBoxes()[0];


    std::cout << "Box min: "    << b.minF.x << ", " << b.minF.y << std::endl;
    std::cout << "Box max: "    << b.maxF.x << ", " << b.maxF.y << std::endl;
    std::cout << "Box color: "  << b.colorF.x << ", " << b.colorF.y << ", " << b.colorF.z << std::endl;

    file.writeFile("../XML_files/created.xml");
}



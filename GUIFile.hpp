#ifndef __GUIFILE_HPP__
#define __GUIFILE_HPP__

#include "vec2.hpp"
#include "vec3.hpp"
#include <string>
#include <iostream>

class GUIFile
{
private:

public:
    std::string n_file;
    GUIFile(std::string filename);
    void test();
    void getAll();
    void getLines();
    void getBoxes();
    void getPoint();
    // Handle line
    // Handle box
    // Handle Point
};

#endif
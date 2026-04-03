#ifndef __GUIFILE_HPP__
#define __GUIFILE_HPP__

#include "vec2.hpp"
#include "vec3.hpp"
#include "GUIElement/Layout.hpp"
#include "GUIElement/Line.hpp"
#include "GUIElement/Box.hpp"
#include "GUIElement/Triangle.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>


// =====================
// GUIFile Class
// =====================

class GUIFile
{
private:
    std::unique_ptr<Layout> root;

    bool fileCheck(const std::string& filename) const;
public:

    void LoadFile(std::string filename);
    void writeFile(std::string filename);

    void addLine  (vec2  start, vec2  end,  vec3  color);
    void addLine  (ivec2 start, ivec2 end,  ivec3 color);
    void addBox   (vec2  min,   vec2  max,  vec3  color);
    void addBox   (ivec2 min,   ivec2 max,  ivec3 color);
    void addLayout(ivec2 start, ivec2 end,  bool  active);
    void clear();

    const Layout* getRoot() const;
};

#endif
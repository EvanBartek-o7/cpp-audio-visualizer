#ifndef __GUIFILE_HPP__
#define __GUIFILE_HPP__

#include "vec2.hpp"
#include "vec3.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>


// =====================
// Data Structures
// =====================

struct Line {
    bool  useIntPos;
    vec2  startF, endF;
    ivec2 startI, endI;

    bool  useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

struct Box {
    bool  useIntPos;
    vec2  minF, maxF;
    ivec2 minI, maxI;

    bool  useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

struct Point {
    bool  useIntPos;
    vec2  posF;
    ivec2 posI;

    bool  useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

struct Layout {
    ivec2 start, end;
    bool active;
}


// =====================
// GUIFile Class
// =====================

class GUIFile
{
private:
    std::vector<Line>  lines;
    std::vector<Box>   boxes;
    std::vector<Point> points;
    std::vector<Layout> layouts;

    bool fileCheck(const std::string& filename) const;
public:

    void LoadFile(std::string filename);
    void writeFile(std::string filename);


    void addLine (vec2  start, vec2  end, vec3  color);
    void addLine (ivec2 start, ivec2 end, ivec3 color);
    void addBox  (vec2  min, vec2 max, vec3 color);
    void addBox  (ivec2 min, ivec2 max, ivec3 color);
    void addPoint(vec2  pos, vec3 color);
    void addPoint(ivec2 pos, ivec3 color);
    void addLayout(ivec2 start, ivec2 end, bool active);
    void clear();


    const std::vector<Line>&  getLines()  const;
    const std::vector<Box>&   getBoxes()  const;
    const std::vector<Point>& getPoints() const;
    const std::vector<Layout>& getLayouts() const;
};

#endif

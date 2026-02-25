#ifndef __GUIFILE_HPP__
#define __GUIFILE_HPP__

#include "vec2.hpp"
#include "vec3.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>


struct Line {
    bool useIntPos;
    vec2  startF, endF;
    ivec2 startI, endI;

    bool useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

struct Box {
    bool useIntPos;
    vec2  minF, maxF;
    ivec2 minI, maxI;

    bool useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

struct Point {
    bool useIntPos;
    vec2  posF;
    ivec2 posI;

    bool useIntColor;
    vec3  colorF;
    ivec3 colorI;
};

class GUIFile
{
private:
    std::string n_file;
    // shared storage for both parsing and staging
    std::vector<Line>  lines;
    std::vector<Box>   boxes;
    std::vector<Point> points;

    void clear();
public:
    void LoadFile(std::string filename);
    void writeFile(std::string filename);

    void addLine(vec2 start,  vec2 end,  vec3 color);
    void addLine(ivec2 start, ivec2 end, ivec3 color);
    void addBox(vec2 min,     vec2 max,  vec3 color);
    void addBox(ivec2 min,    ivec2 max, ivec3 color);
    void addPoint(vec2 pos,   vec3 color);
    void addPoint(ivec2 pos,  ivec3 color);


    const std::vector<Line>&  getLines(bool print = false)  const;
    const std::vector<Box>&   getBoxes(bool print = false)  const;
    const std::vector<Point>& getPoints(bool print = false) const;
};

#endif
#ifndef GUIFACTORY_HPP
#define GUIFACTORY_HPP

#include "GUIElement.hpp"
#include "Box.hpp"
#include "Line.hpp"
#include "Triangle.hpp"
#include "Point.hpp"
#include "Layout.hpp"
#include "Button.hpp"
#include "VisualizerElement.hpp"
#include <memory>
#include <string>

std::unique_ptr<GUIElement>         createBox              (const ivec2& c1, const ivec2& c2, const ivec3& color);
std::unique_ptr<GUIElement>         createLine             (const ivec2& start, const ivec2& end, const ivec3& color);
std::unique_ptr<GUIElement>         createTriangle         (const vec2& a, const vec2& b, const vec2& c, const ivec3& color);
std::unique_ptr<GUIElement>         createPoint            (const ivec2& pos, const ivec3& color);
std::unique_ptr<Layout>             createLayout           (const vec2& start, const vec2& end, bool active, const std::string& name = "");
std::unique_ptr<GUIElement>         createButton           (const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color,
                                                            const std::string& name, const std::string& soundFile,
                                                            const std::string& showLayoutName, bool launchVisualizer = false,
                                                            bool openFileDialog = false);
std::unique_ptr<VisualizerElement>  createVisualizerElement(int resx, int resy, int numBars,
                                                            const std::string& colorFile, const std::string& bwFile);

#endif

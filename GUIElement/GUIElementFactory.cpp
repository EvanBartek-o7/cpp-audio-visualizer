#include "GUIElementFactory.hpp"
#include "Button.hpp"
#include "VisualizerElement.hpp"

std::unique_ptr<GUIElement> createBox(const ivec2& c1, const ivec2& c2, const ivec3& color)
{
    return std::make_unique<Box>(c1, c2, color);
}

std::unique_ptr<GUIElement> createLine(const ivec2& start, const ivec2& end, const ivec3& color)
{
    return std::make_unique<Line>(start, end, color);
}

std::unique_ptr<GUIElement> createTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
{
    return std::make_unique<Triangle>(a, b, c, color);
}

std::unique_ptr<GUIElement> createPoint(const ivec2& pos, const ivec3& color)
{
    return std::make_unique<Point>(pos, color);
}

std::unique_ptr<Layout> createLayout(const vec2& start, const vec2& end, bool active, const std::string& name)
{
    return std::make_unique<Layout>(start, end, active, name);
}

std::unique_ptr<GUIElement> createButton(const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color,
                                         const std::string& name, const std::string& soundFile,
                                         const std::string& showLayoutName, bool launchVisualizer,
                                         bool openFileDialog)
{
    return std::make_unique<Button>(minCorner, maxCorner, color, name, soundFile, showLayoutName, launchVisualizer, openFileDialog);
}

std::unique_ptr<VisualizerElement> createVisualizerElement(int resx, int resy, int numBars,
                                                           const std::string& colorFile, const std::string& bwFile)
{
    return std::make_unique<VisualizerElement>(resx, resy, numBars, colorFile, bwFile);
}

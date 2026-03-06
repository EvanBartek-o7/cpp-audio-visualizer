#include "GUIElementFactory.hpp"

GUIElement* createBox(const ivec2& c1, const ivec2& c2, const ivec3& color)
{
    return new Box(c1, c2, color);
}

GUIElement* createLine(const ivec2& start, const ivec2& end, const ivec3& color)
{
    return new Line(start, end, color);
}

GUIElement* createTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
{
    return new Triangle(a, b, c, color);
}
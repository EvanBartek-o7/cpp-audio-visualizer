#ifndef GUIFACTORY_HPP
#define GUIFACTORY_HPP

#include "GUIElement.hpp"
#include "Box.hpp"
#include "Line.hpp"
#include "Triangle.hpp"

GUIElement* createBox     (const ivec2& c1, const ivec2& c2, const ivec3& color);
GUIElement* createLine    (const ivec2& start, const ivec2& end, const ivec3& color);
GUIElement* createTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color);

#endif
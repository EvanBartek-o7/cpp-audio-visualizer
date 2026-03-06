#include "Triangle.hpp"
#include "../Screen.hpp"

Triangle::Triangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
    : GUIElement(color), aPos(a), bPos(b), cPos(c)
{
}

const vec2& Triangle::getAPos() const
{
    return aPos;
}

const vec2& Triangle::getBPos() const
{
    return bPos;
}

const vec2& Triangle::getCPos() const
{
    return cPos;
}

void Triangle::Draw(Screen& screen) const
{
    screen.drawTriangle(aPos, bPos, cPos, color);
}

bool Triangle::isPointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c)
{
    return Screen::pointInTriangle(p, a, b, c);
}
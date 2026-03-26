#include "Triangle.hpp"
#include "../Screen.hpp"

Triangle::Triangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
    : GUIElement(), aPos(a), bPos(b), cPos(c), color(color)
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

const ivec3& Triangle::getColor() const
{
    return color;
}


void Triangle::Draw(Screen& screen, const vec2& offset) const
{
    screen.drawTriangle(aPos + offset, bPos + offset, cPos + offset, color);
}


bool Triangle::isPointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c, const vec2& offset)
{
    return Screen::pointInTriangle(p, a + offset, b + offset, c + offset);
}

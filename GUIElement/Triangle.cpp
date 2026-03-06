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

float cross2D(const vec2& o, const vec2& e, const vec2& pt)
{
    return (e.x - o.x) * (pt.y - o.y) - (e.y - o.y) * (pt.x - o.x);
}

static bool Triangle::isPointInTriangle(vec2 p, vec2 a, vec2 b, vec2 c)
{
    float d0 = cross2D(a, b, p);
    float d1 = cross2D(b, c, p);
    float d2 = cross2D(c, a, p);

    bool hasNeg = (d0 < 0) || (d1 < 0) || (d2 < 0);
    bool hasPos = (d0 > 0) || (d1 > 0) || (d2 > 0);

    return !(hasNeg && hasPos);
}

void Triangle::Draw(Screen& screen) const
{
    screen.drawTriangle(aPos, bPos, cPos, color);
}
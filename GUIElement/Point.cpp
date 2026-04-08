#include "Point.hpp"
#include "../Screen.hpp"

Point::Point(const ivec2& pos, const ivec3& color)
    : GUIElement(), pos(pos), color(color)
{
}

void Point::Draw(Screen& screen, const vec2& offset) const
{
    ivec2 o(static_cast<int>(offset.x), static_cast<int>(offset.y));
    screen.setPixel(pos + o, color);
}

const ivec2& Point::getPos() const
{
    return pos;
}

const ivec3& Point::getColor() const
{
    return color;
}

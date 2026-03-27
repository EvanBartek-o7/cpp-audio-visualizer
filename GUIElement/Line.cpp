#include "Line.hpp"
#include "../Screen.hpp"

Line::Line(const ivec2& start, const ivec2& end, const ivec3& color)
    : GUIElement(), start(start), end(end), color(color) {
}

void Line::Draw(Screen& screen, const vec2& offset) const {
    ivec2 o(static_cast<int>(offset.x), static_cast<int>(offset.y));
    screen.drawLine(start + o, end + o, color);
}

const ivec2& Line::getStart() const {
    return start;
}

const ivec2& Line::getEnd() const {
    return end;
}

const ivec3& Line::getColor() const {
    return color;
}


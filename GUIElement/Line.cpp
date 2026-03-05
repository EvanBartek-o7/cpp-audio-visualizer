#include "Line.hpp"
#include "../Screen.hpp"

Line::Line(const ivec2& start, const ivec2& end, const ivec3& color)
    : GUIElement(color), start(start), end(end) {
}

void Line::Draw(Screen& screen) const {
    screen.drawLine(start, end, Line::getColor());
}

const ivec2& Line::getStart() const {
    return start;
}

const ivec2& Line::getEnd() const {
    return end;
}

#include "Box.hpp"
#include "../Screen.hpp"

Box::Box(const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color)
    : GUIElement(color), minCorner(minCorner), maxCorner(maxCorner) {
}

void Box::Draw(Screen& screen) const {
    screen.drawBox(minCorner, maxCorner, color);
}

ivec2 Box::getMinCorner() const {
    return minCorner;
}

ivec2 Box::getMaxCorner() const {
    return maxCorner;
}
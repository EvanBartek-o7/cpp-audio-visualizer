#include "Box.hpp"
#include "../Screen.hpp"
#include <algorithm>

Box::Box(const ivec2& corner1, const ivec2& corner2, const ivec3& color)
    : GUIElement(color){
    minCorner.x = std::min(corner1.x, corner2.x);
    minCorner.y = std::min(corner1.y, corner2.y);
    maxCorner.x = std::max(corner1.x, corner2.x);
    maxCorner.y = std::max(corner1.y, corner2.y);
}

void Box::Draw(Screen& screen) const {
    screen.drawBox(minCorner, maxCorner, color);
}

const ivec2& Box::getMinCorner() const {
    return minCorner;
}

const ivec2& Box::getMaxCorner() const {
    return maxCorner;
}
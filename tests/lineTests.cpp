#include "../GUIElement/Line.hpp"
#include <iostream>

int main() {
    Line line(ivec2(0, 0), ivec2(10, 10), ivec3(255, 0, 0));
    std::cout << "id: "      << line.getId()      << "\n";
    std::cout << "start.x: " << line.getStart().x << "\n";
    std::cout << "start.y: " << line.getStart().y << "\n";
    std::cout << "end.x: "   << line.getEnd().x   << "\n";
    std::cout << "end.y: "   << line.getEnd().y   << "\n";
    std::cout << "color.x: " << line.getColor().x << "\n";
    return 0;
}

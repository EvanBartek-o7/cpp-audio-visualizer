#include "../GUIElement/Line.hpp"
#include "../Screen.hpp"
#include <iostream>

int main() {
    Line line(ivec2(0, 0), ivec2(10, 10), ivec3(255, 0, 0));

    if (line.getStart().x != 0 || line.getStart().y != 0) {
        std::cerr << "FAIL: getStart expected (0,0) got ("<< line.getStart().x << "," << line.getStart().y << ")\n";
        return 1;
    }
    std::cout << "PASS\n";

    if (line.getEnd().x != 10 || line.getEnd().y != 10) {
        std::cerr << "FAIL: getEnd expected (10,10) got ("<< line.getEnd().x << "," << line.getEnd().y << ")\n";
        return 1;
    }
    std::cout << "PASS\n";

    try {
        Screen screen(500, 500);
        line.Draw(screen);
        std::cout << "PASS: draw\n";
    } catch (...) {
        std::cerr << "FAIL: draw crashed\n";
        return 1;
    }

    return 0;
}

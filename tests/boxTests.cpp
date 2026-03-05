#include "../GUIElement/Box.hpp"
#include "../Screen.hpp"
#include <iostream>

int main() {

    Box box1(ivec2(5, 5), ivec2(15, 15), ivec3(0, 255, 0));

    if (box1.getMinCorner().x != 5 || box1.getMinCorner().y != 5) {
        std::cerr << "FAIL: getMinCorner expected (5,5) got (" 
                  << box1.getMinCorner().x << "," << box1.getMinCorner().y << ")\n";
        return 1;
    }
    std::cout << "PASS: min corner\n";

    if (box1.getMaxCorner().x != 15 || box1.getMaxCorner().y != 15) {
        std::cerr << "FAIL: getMaxCorner expected (15,15) got (" 
                  << box1.getMaxCorner().x << "," << box1.getMaxCorner().y << ")\n";
        return 1;
    }
    std::cout << "PASS: max corner\n";


    Box box2(ivec2(20, 20), ivec2(10, 10), ivec3(0, 0, 255));


    if (box2.getMinCorner().x != 20 || box2.getMinCorner().y != 20) {
        std::cerr << "FAIL: getMinCorner expected (20,20) got (" 
                  << box2.getMinCorner().x << "," << box2.getMinCorner().y << ")\n";
        return 1;
    }
    std::cout << "PASS: min corner with reverse order\n";

    if (box2.getMaxCorner().x != 10 || box2.getMaxCorner().y != 10) {
        std::cerr << "FAIL: getMaxCorner expected (10,10) got (" 
                  << box2.getMaxCorner().x << "," << box2.getMaxCorner().y << ")\n";
        return 1;
    }
    std::cout << "PASS: max corner with reverse order\n";


    if (box2.getColor().x != 0 || box2.getColor().y != 0 || box2.getColor().z != 255) {
        std::cerr << "FAIL: getColor expected (0,0,255) got (" 
                  << box2.getColor().x << "," << box2.getColor().y << "," << box2.getColor().z << ")\n";
        return 1;
    }
    std::cout << "PASS: color\n";


    if (box1.getId() >= box2.getId()) {
        std::cerr << "FAIL: ID sequence expected box1 ID < box2 ID, got " 
                  << box1.getId() << " >= " << box2.getId() << "\n";
        return 1;
    }
    std::cout << "PASS: ID sequence\n";


    Screen screen(500, 500);
    box1.Draw(screen);
    std::cout << "PASS: draw box1\n";
    
    box2.Draw(screen);
    std::cout << "PASS: draw box2\n";


    if (box1.getMinCorner().x >= box1.getMaxCorner().x || 
        box1.getMinCorner().y >= box1.getMaxCorner().y) {
        std::cerr << "FAIL: Box1 has invalid dimensions - min should be less than max\n";
        return 1;
    }
    std::cout << "PASS: box dimensions\n";

    return 0;
}
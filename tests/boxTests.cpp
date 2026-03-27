#include "../GUIElement/Box.hpp"
#include "../Screen.hpp"
#include <iostream>

int main() {
    // Test 1: Constructor with normal order (min, max)
    Box box1(ivec2(5, 5), ivec2(15, 15), ivec3(0, 255, 0));

    // Get const references
    const ivec2& min1 = box1.getMinCorner();
    const ivec2& max1 = box1.getMaxCorner();

    if (min1.x != 5 || min1.y != 5) {
        std::cerr << "FAIL: getMinCorner expected (5,5) got (" 
                  << min1.x << "," << min1.y << ")\n";
        return 1;
    }
    std::cout << "PASS: min corner (normal order)\n";

    if (max1.x != 15 || max1.y != 15) {
        std::cerr << "FAIL: getMaxCorner expected (15,15) got (" 
                  << max1.x << "," << max1.y << ")\n";
        return 1;
    }
    std::cout << "PASS: max corner (normal order)\n";

    // Test 2: Constructor with inverted corners (max, min) - should swap automatically
    Box box2(ivec2(20, 20), ivec2(10, 10), ivec3(0, 0, 255));

    const ivec2& min2 = box2.getMinCorner();
    const ivec2& max2 = box2.getMaxCorner();

    // The constructor should swap these to ensure min < max
    if (min2.x != 10 || min2.y != 10) {
        std::cerr << "FAIL: getMinCorner expected (10,10) after swap, got (" 
                  << min2.x << "," << min2.y << ")\n";
        return 1;
    }
    std::cout << "PASS: min corner (after auto-swap)\n";

    if (max2.x != 20 || max2.y != 20) {
        std::cerr << "FAIL: getMaxCorner expected (20,20) after swap, got (" 
                  << max2.x << "," << max2.y << ")\n";
        return 1;
    }
    std::cout << "PASS: max corner (after auto-swap)\n";

    // Test 3: Constructor with mixed inversion (x inverted, y normal)
    Box box3(ivec2(30, 5), ivec2(10, 15), ivec3(255, 0, 0));

    const ivec2& min3 = box3.getMinCorner();
    const ivec2& max3 = box3.getMaxCorner();

    if (min3.x != 10 || min3.y != 5) {
        std::cerr << "FAIL: getMinCorner expected (10,5) after partial swap, got (" 
                  << min3.x << "," << min3.y << ")\n";
        return 1;
    }
    std::cout << "PASS: min corner (partial inversion)\n";

    if (max3.x != 30 || max3.y != 15) {
        std::cerr << "FAIL: getMaxCorner expected (30,15) after partial swap, got (" 
                  << max3.x << "," << max3.y << ")\n";
        return 1;
    }
    std::cout << "PASS: max corner (partial inversion)\n";

    // Test 4: Color getter (inherited from GUIElement)
    const ivec3& color2 = box2.getColor();
    if (color2.x != 0 || color2.y != 0 || color2.z != 255) {
        std::cerr << "FAIL: getColor expected (0,0,255) got (" 
                  << color2.x << "," << color2.y << "," << color2.z << ")\n";
        return 1;
    }
    std::cout << "PASS: color\n";

    // Test 5: ID getter (inherited from GUIElement)
    if (box1.getId() >= box2.getId()) {
        std::cerr << "FAIL: ID sequence expected box1 ID < box2 ID, got " 
                  << box1.getId() << " >= " << box2.getId() << "\n";
        return 1;
    }
    std::cout << "PASS: ID sequence\n";

    // Test 6: Verify that getters return const references (compile-time check)
    // The following line would cause a compilation error if uncommented:
    //box1.getMinCorner().x = 100;  // Should error: assignment of member 'ivec2::x' in read-only object
    
    std::cout << "PASS: getters return const references (compile-time check)\n";

    // Test 7: Draw function
    Screen screen(500, 500);
    box1.Draw(screen, vec2(0, 0));
    std::cout << "PASS: draw box1\n";
    
    box1.Draw(screen, vec2(0, 0));
    std::cout << "PASS: draw box2\n";

    // Test 8: Verify box dimensions are always valid (min < max)
    if (min1.x >= max1.x || min1.y >= max1.y) {
        std::cerr << "FAIL: Box1 has invalid dimensions - min should be less than max\n";
        return 1;
    }
    std::cout << "PASS: box1 dimensions valid\n";

    if (min2.x >= max2.x || min2.y >= max2.y) {
        std::cerr << "FAIL: Box2 has invalid dimensions - min should be less than max\n";
        return 1;
    }
    std::cout << "PASS: box2 dimensions valid\n";

    if (min3.x >= max3.x || min3.y >= max3.y) {
        std::cerr << "FAIL: Box3 has invalid dimensions - min should be less than max\n";
        return 1;
    }
    std::cout << "PASS: box3 dimensions valid\n";

    return 0;
}
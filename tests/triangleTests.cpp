#include "../GUIElement/Triangle.hpp"
#include "../Screen.hpp"
#include <iostream>

// Triangle vertices for a simple test triangle
const float TRIANGLE_AX = 0.0f;
const float TRIANGLE_AY = 0.0f;
const float TRIANGLE_BX = 10.0f;
const float TRIANGLE_BY = 0.0f;
const float TRIANGLE_CX = 5.0f;
const float TRIANGLE_CY = 10.0f;

// Triangle used for the draw pixel test (large enough to have a clear centroid)
const float DRAW_AX = 100.0f;
const float DRAW_AY = 200.0f;
const float DRAW_BX = 300.0f;
const float DRAW_BY = 200.0f;
const float DRAW_CX = 200.0f;
const float DRAW_CY = 400.0f;

// Centroid of the draw triangle: ((100+300+200)/3, (200+200+400)/3) = (200, 267)
const int CENTROID_X       = 200;
const int CENTROID_Y       = 267;
const int OUTSIDE_X        = 10;
const int OUTSIDE_Y        = 10;

const int SCREEN_WIDTH     = 500;
const int SCREEN_HEIGHT    = 500;

const int COLOR_MAX        = 255;
const int COLOR_NONE       = 0;

int main()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    // --- Constructor / Getters ---

    Triangle t(vec2(TRIANGLE_AX, TRIANGLE_AY),
               vec2(TRIANGLE_BX, TRIANGLE_BY),
               vec2(TRIANGLE_CX, TRIANGLE_CY),
               ivec3(COLOR_MAX, COLOR_NONE, COLOR_NONE));

    if (t.getAPos().x != TRIANGLE_AX || t.getAPos().y != TRIANGLE_AY)
    {
        std::cerr << "FAIL: getAPos\n";
        return 1;
    }
    std::cout << "PASS: getAPos\n";

    if (t.getBPos().x != TRIANGLE_BX || t.getBPos().y != TRIANGLE_BY)
    {
        std::cerr << "FAIL: getBPos\n";
        return 1;
    }
    std::cout << "PASS: getBPos\n";

    if (t.getCPos().x != TRIANGLE_CX || t.getCPos().y != TRIANGLE_CY)
    {
        std::cerr << "FAIL: getCPos\n";
        return 1;
    }
    std::cout << "PASS: getCPos\n";

    if (t.getColor().x != COLOR_MAX || t.getColor().y != COLOR_NONE || t.getColor().z != COLOR_NONE)
    {
        std::cerr << "FAIL: getColor\n";
        return 1;
    }
    std::cout << "PASS: getColor\n";

    Triangle t2(vec2(TRIANGLE_AX, TRIANGLE_AY),
                vec2(TRIANGLE_BX, TRIANGLE_BY),
                vec2(TRIANGLE_CX, TRIANGLE_CY),
                ivec3(COLOR_NONE, COLOR_NONE, COLOR_NONE));

    if (t2.getId() != t.getId() + 1)
    {
        std::cerr << "FAIL: unique ids\n";
        return 1;
    }
    std::cout << "PASS: unique ids\n";

    // --- isPointInTriangle ---

    // centroid should be inside
    if (!Triangle::isPointInTriangle(vec2(5.0f, 3.0f),
                                     vec2(TRIANGLE_AX, TRIANGLE_AY),
                                     vec2(TRIANGLE_BX, TRIANGLE_BY),
                                     vec2(TRIANGLE_CX, TRIANGLE_CY),
                                     vec2(0.0f, 0.0f)))
    {
        std::cerr << "FAIL: centroid inside\n";
        return 1;
    }
    std::cout << "PASS: centroid inside\n";

    // far outside point
    if (Triangle::isPointInTriangle(vec2(100.0f, 100.0f),
                                    vec2(TRIANGLE_AX, TRIANGLE_AY),
                                    vec2(TRIANGLE_BX, TRIANGLE_BY),
                                    vec2(TRIANGLE_CX, TRIANGLE_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: outside point\n";
        return 1;
    }
    std::cout << "PASS: outside point\n";

    // each vertex is on the triangle
    const float VERT_AX = 0.0f;
    const float VERT_AY = 0.0f;
    const float VERT_BX = 4.0f;
    const float VERT_BY = 0.0f;
    const float VERT_CX = 2.0f;
    const float VERT_CY = 4.0f;

    if (!Triangle::isPointInTriangle(vec2(VERT_AX, VERT_AY),
                                     vec2(VERT_AX, VERT_AY),
                                     vec2(VERT_BX, VERT_BY),
                                     vec2(VERT_CX, VERT_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: vertex A on triangle\n";
        return 1;
    }
    std::cout << "PASS: vertex A on triangle\n";

    if (!Triangle::isPointInTriangle(vec2(VERT_BX, VERT_BY),
                                     vec2(VERT_AX, VERT_AY),
                                     vec2(VERT_BX, VERT_BY),
                                     vec2(VERT_CX, VERT_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: vertex B on triangle\n";
        return 1;
    }
    std::cout << "PASS: vertex B on triangle\n";

    if (!Triangle::isPointInTriangle(vec2(VERT_CX, VERT_CY),
                                     vec2(VERT_AX, VERT_AY),
                                     vec2(VERT_BX, VERT_BY),
                                     vec2(VERT_CX, VERT_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: vertex C on triangle\n";
        return 1;
    }
    std::cout << "PASS: vertex C on triangle\n";

    // edge midpoint is on the triangle
    const float EDGE_MID_X = 2.0f;
    const float EDGE_MID_Y = 0.0f;

    if (!Triangle::isPointInTriangle(vec2(EDGE_MID_X, EDGE_MID_Y),
                                     vec2(VERT_AX, VERT_AY),
                                     vec2(VERT_BX, VERT_BY),
                                     vec2(VERT_CX, VERT_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: edge midpoint on triangle\n";
        return 1;
    }
    std::cout << "PASS: edge midpoint on triangle\n";

    // just below the base edge is outside
    const float BELOW_X =  5.0f;
    const float BELOW_Y = -1.0f;

    if (Triangle::isPointInTriangle(vec2(BELOW_X, BELOW_Y),
                                    vec2(TRIANGLE_AX, TRIANGLE_AY),
                                    vec2(TRIANGLE_BX, TRIANGLE_BY),
                                    vec2(TRIANGLE_CX, TRIANGLE_CY),
                                    vec2(0.0f, 0.0f))
)    {
        std::cerr << "FAIL: point below base\n";
        return 1;
    }
    std::cout << "PASS: point below base\n";

    // --- Draw ---

    Screen screen(SCREEN_WIDTH, SCREEN_HEIGHT);

    Triangle filled(vec2(DRAW_AX, DRAW_AY),
                    vec2(DRAW_BX, DRAW_BY),
                    vec2(DRAW_CX, DRAW_CY),
                    ivec3(COLOR_NONE, COLOR_MAX, COLOR_NONE));
    filled.Draw(screen, vec2(0, 0));

    SDL_Surface* surf = SDL_CreateSurface(SCREEN_WIDTH, SCREEN_HEIGHT, SDL_PIXELFORMAT_RGBA8888);
    screen.blitTo(surf);

    Uint32* pixels = static_cast<Uint32*>(surf->pixels);
    Uint32  pixel  = pixels[CENTROID_Y * surf->w + CENTROID_X];
    Uint8   r, g, b, a;
    SDL_GetRGBA(pixel, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);

    if (g != COLOR_MAX || r != COLOR_NONE || b != COLOR_NONE)
    {
        std::cerr << "FAIL: centroid pixel not green after Draw, got ("
                  << (int)r << "," << (int)g << "," << (int)b << ")\n";
        return 1;
    }
    std::cout << "PASS: Draw fills centroid pixel\n";

    Uint32 outsidePixel = pixels[OUTSIDE_Y * surf->w + OUTSIDE_X];
    SDL_GetRGBA(outsidePixel, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);

    if (g == COLOR_MAX && r == COLOR_NONE && b == COLOR_NONE)
    {
        std::cerr << "FAIL: outside pixel was filled\n";
        return 1;
    }
    std::cout << "PASS: Draw does not fill outside pixel\n";

    // virtual dispatch via base pointer
    GUIElement* e = new Triangle(vec2(TRIANGLE_AX, TRIANGLE_AY),
                                 vec2(TRIANGLE_BX, TRIANGLE_BY),
                                 vec2(TRIANGLE_CX, TRIANGLE_CY),
                                 ivec3(COLOR_NONE, COLOR_NONE, COLOR_MAX));
    e->Draw(screen, vec2(0, 0));
    delete e;
    std::cout << "PASS: Draw via base pointer\n";

    SDL_DestroySurface(surf);
    SDL_Quit();
    return 0;
}
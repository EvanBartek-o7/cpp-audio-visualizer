#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "GUIElement.hpp"
#include "../vec2.hpp"

class Screen;

class Triangle : public GUIElement
{
public:
    Triangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color);

    void Draw(Screen& screen, const vec2& offset) const override;

    const vec2& getAPos() const;
    const vec2& getBPos() const;
    const vec2& getCPos() const;
    const ivec3& getColor() const;


    static bool isPointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c, const vec2& offset);


private:
    vec2 aPos;
    vec2 bPos;
    vec2 cPos;
    ivec3 color;
};

#endif
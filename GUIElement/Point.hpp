#ifndef POINT_HPP
#define POINT_HPP

#include "GUIElement.hpp"

class Screen;

class Point : public GUIElement
{
public:
    Point(const ivec2& pos, const ivec3& color);
    void Draw(Screen& screen, const vec2& offset) const override;
    const ivec2& getPos()   const;
    const ivec3& getColor() const;

private:
    ivec2 pos;
    ivec3 color;
};

#endif

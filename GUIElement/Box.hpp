#ifndef BOX_HPP
#define BOX_HPP

#include "GUIElement.hpp"

class Screen;

class Box : public GUIElement
{
public:
    Box(const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color);
    void Draw(Screen& screen) const override;
    const ivec2& getMinCorner() const;
    const ivec2& getMaxCorner() const;


private:
    ivec2 minCorner;
    ivec2 maxCorner;
};

#endif
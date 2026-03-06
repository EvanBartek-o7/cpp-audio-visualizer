#ifndef GUIELEMENT_HPP
#define GUIELEMENT_HPP

#include "../Screen.hpp"
#include "../vec2.hpp"

class GUIElement
{
public:
    GUIElement(const ivec3& color);

    virtual ~GUIElement();

    virtual void Draw(Screen& screen) const = 0;

    int    getId()    const;
    const ivec3&  getColor() const;

protected:
// id is gend by static func in constructor, so each element has a unique id.
    int   id;
    ivec3 color;

private:
    static int nextId;
};

#endif
#ifndef GUIELEMENT_HPP
#define GUIELEMENT_HPP

#include "../Screen.hpp"
#include "../vec2.hpp"

class GUIElement
{
public:
    GUIElement();

    virtual ~GUIElement();

    virtual void Draw(Screen& screen, const vec2& offset) const = 0;

    int    getId()    const;

protected:
// id is gend by static func in constructor, so each element has a unique id.
    int   id;

private:
    static int nextId;
};

#endif
#ifndef LAYOUT_HPP
#define LAYOUT_HPP

#include "GUIElement.hpp"
#include "../vec2.hpp"
#include <vector>
#include <memory>

// This is so we can just pass the Rect into layout::draw instead of a vec2 offset. makes it look betta
struct Rect
{
    ivec2 start;
    ivec2 end;
};

class Layout : public GUIElement
{
public:
    Layout(const vec2& start, const vec2& end, bool active);

    ~Layout() override;

    // Satisfies GUIElement pure virtual — treats offset as parent top-left,
    // derives parent bounds using screen dimensions.
    void Draw(Screen& screen, const vec2& offset) const override;

    // Primary draw path: resolves this layout's pixel rect from parentBounds
    // then draws all children within it.
    void Draw(Screen& screen, const Rect& parentBounds) const;

    void setActive(bool state);
    bool isActive() const;

    void add(std::unique_ptr<GUIElement> element);

    const vec2& getStart() const;
    const vec2& getEnd()   const;

    const std::vector<std::unique_ptr<GUIElement>>& getContents() const;

private:
    vec2 start;   // ratio 0–1 relative to parent bounds
    vec2 end;     // ratio 0–1 relative to parent bounds
    bool active;
    std::vector<std::unique_ptr<GUIElement>> contents;
};

#endif

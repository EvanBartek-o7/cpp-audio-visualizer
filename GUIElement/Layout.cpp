#include "Layout.hpp"

Layout::Layout(const ivec2& start, const ivec2& end, bool active)
    : GUIElement(), start(start), end(end), active(active)
{
}

Layout::~Layout()
{
}

void Layout::Draw(Screen& screen, const vec2& offset) const
{
    if (!active) return;

    vec2 myOffset(offset.x + start.x, offset.y + start.y);

    for (const auto& e : contents)
    {
        e->Draw(screen, myOffset);
    }
}

void Layout::setActive(bool state)
{
    active = state;
}

bool Layout::isActive() const
{
    return active;
}

void Layout::add(std::unique_ptr<GUIElement> element)
{
    contents.push_back(std::move(element));
}

const ivec2& Layout::getStart() const
{
    return start;
}

const ivec2& Layout::getEnd() const
{
    return end;
}
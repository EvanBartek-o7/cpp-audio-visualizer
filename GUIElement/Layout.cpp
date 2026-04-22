#include "Layout.hpp"
#include "../Screen.hpp"
#include "../Event.hpp"

Layout::Layout(const vec2& start, const vec2& end, bool active, const std::string& name)
    : GUIElement(), start(start), end(end), active(active), name(name)
{
}

Layout::~Layout()
{
}

void Layout::Draw(Screen& screen, const vec2& offset) const
{
    Rect parentBounds;
    parentBounds.start = ivec2(static_cast<int>(offset.x), static_cast<int>(offset.y));
    parentBounds.end   = ivec2(static_cast<int>(screen.getWidth()), static_cast<int>(screen.getHeight()));
    Draw(screen, parentBounds);
}

void Layout::Draw(Screen& screen, const Rect& parentBounds) const
{
    if (!active) return;

    int parentW = parentBounds.end.x - parentBounds.start.x;
    int parentH = parentBounds.end.y - parentBounds.start.y;

    ivec2 resolvedStart(
        parentBounds.start.x + static_cast<int>(start.x * parentW),
        parentBounds.start.y + static_cast<int>(start.y * parentH)
    );
    ivec2 resolvedEnd(
        parentBounds.start.x + static_cast<int>(end.x * parentW),
        parentBounds.start.y + static_cast<int>(end.y * parentH)
    );

    Rect resolvedRect{ resolvedStart, resolvedEnd };
    vec2 resolvedStartF(static_cast<float>(resolvedStart.x), static_cast<float>(resolvedStart.y));

    for (const auto& e : contents)
    {
        if (Layout* child = dynamic_cast<Layout*>(e.get()))
        {
            child->Draw(screen, resolvedRect);
        }
        else
        {
            e->Draw(screen, resolvedStartF);
        }
    }
}

bool Layout::handleEvent(Event* e, const vec2& offset)
{
    Rect parentBounds;
    parentBounds.start = ivec2(static_cast<int>(offset.x), static_cast<int>(offset.y));
    // Without a screen reference we treat the offset as the full parent rect origin;
    // callers using the trickle path should use handleEvent(Event*, Rect) directly.
    parentBounds.end = parentBounds.start;
    return handleEvent(e, parentBounds);
}

bool Layout::handleEvent(Event* e, const Rect& parentBounds)
{
    // ShowEvent must be checked before the active guard so inactive layouts can be shown
    if (e->type == EventType::SHOW)
    {
        ShowEvent* se = static_cast<ShowEvent*>(e);
        if (!name.empty() && se->layoutName == name)
        {
            setActive(se->visible);
            return true;
        }
    }

    if (!active) return false;

    int parentW = parentBounds.end.x - parentBounds.start.x;
    int parentH = parentBounds.end.y - parentBounds.start.y;

    ivec2 resolvedStart(
        parentBounds.start.x + static_cast<int>(start.x * parentW),
        parentBounds.start.y + static_cast<int>(start.y * parentH)
    );
    ivec2 resolvedEnd(
        parentBounds.start.x + static_cast<int>(end.x * parentW),
        parentBounds.start.y + static_cast<int>(end.y * parentH)
    );

    Rect resolvedRect{ resolvedStart, resolvedEnd };
    vec2 resolvedStartF(static_cast<float>(resolvedStart.x), static_cast<float>(resolvedStart.y));

    for (const auto& elem : contents)
    {
        bool consumed = false;
        if (Layout* child = dynamic_cast<Layout*>(elem.get()))
        {
            consumed = child->handleEvent(e, resolvedRect);
        }
        else
        {
            consumed = elem->handleEvent(e, resolvedStartF);
        }
        if (consumed) return true;
    }
    return false;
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

const vec2& Layout::getStart() const
{
    return start;
}

const vec2& Layout::getEnd() const
{
    return end;
}

const std::string& Layout::getName() const
{
    return name;
}

const std::vector<std::unique_ptr<GUIElement>>& Layout::getContents() const
{
    return contents;
}

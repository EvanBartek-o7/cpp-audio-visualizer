#ifndef LAYOUT_HPP
#define LAYOUT_HPP

#include "GUIElement.hpp"
#include "../vec2.hpp"
#include <vector>
#include <memory>

class Layout : public GUIElement
{
public:
    Layout(const ivec2& start, const ivec2& end, bool active);

    ~Layout() override;

    void Draw(Screen& screen, const vec2& offset) const override;

    void setActive(bool state);
    bool isActive() const;

    void setStart(const ivec2& s);
    void setEnd  (const ivec2& e);

    void add(std::unique_ptr<GUIElement> element);

    void replaceAt(int index, std::unique_ptr<GUIElement> element);

    const ivec2& getStart() const;
    const ivec2& getEnd()   const;

    const std::vector<std::unique_ptr<GUIElement>>& getContents() const;

private:
    ivec2 start;
    ivec2 end;
    bool  active;
    std::vector<std::unique_ptr<GUIElement>> contents;
};

#endif
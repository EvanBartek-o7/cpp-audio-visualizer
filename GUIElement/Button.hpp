#ifndef BUTTON_HPP
#define BUTTON_HPP

#include "GUIElement.hpp"
#include <string>

class Screen;

class Button : public GUIElement
{
public:
    Button(const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color,
           const std::string& name, const std::string& soundFile,
           const std::string& showLayoutName, bool launchVisualizer = false,
           bool openFileDialog = false);

    void Draw(Screen& screen, const vec2& offset) const override;
    bool handleEvent(Event* e, const vec2& offset) override;

    const ivec2&       getMinCorner()     const;
    const ivec2&       getMaxCorner()     const;
    const ivec3&       getColor()         const;
    const std::string& getName()           const;
    const std::string& getSoundFile()      const;
    const std::string& getShowLayoutName() const;
    bool               getLaunchVisualizer() const;
    bool               getOpenFileDialog()   const;

private:
    ivec2       minCorner;
    ivec2       maxCorner;
    ivec3       color;
    std::string name;
    std::string soundFile;
    std::string showLayoutName;
    bool        launchVisualizer;
    bool        openFileDialog;
};

#endif

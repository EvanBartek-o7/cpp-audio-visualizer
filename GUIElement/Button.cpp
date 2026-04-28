#include "Button.hpp"
#include "../Screen.hpp"
#include "../Event.hpp"
#include "../EventQueue.hpp"

Button::Button(const ivec2& minCorner, const ivec2& maxCorner, const ivec3& color,
               const std::string& name, const std::string& soundFile,
               const std::string& showLayoutName, bool launchVisualizer,
               bool openFileDialog)
    : GUIElement(), minCorner(minCorner), maxCorner(maxCorner), color(color),
      name(name), soundFile(soundFile), showLayoutName(showLayoutName),
      launchVisualizer(launchVisualizer), openFileDialog(openFileDialog)
{
}

void Button::Draw(Screen& screen, const vec2& offset) const
{
    ivec2 o(static_cast<int>(offset.x), static_cast<int>(offset.y));
    screen.drawBox(minCorner + o, maxCorner + o, color);
}

bool Button::handleEvent(Event* e, const vec2& offset)
{
    if (e->type != EventType::CLICK) return false;

    ClickEvent* ce = static_cast<ClickEvent*>(e);

    float absMinX = offset.x + static_cast<float>(minCorner.x);
    float absMinY = offset.y + static_cast<float>(minCorner.y);
    float absMaxX = offset.x + static_cast<float>(maxCorner.x);
    float absMaxY = offset.y + static_cast<float>(maxCorner.y);

    if (ce->mouseX >= absMinX && ce->mouseX <= absMaxX &&
        ce->mouseY >= absMinY && ce->mouseY <= absMaxY)
    {
        EventQueue& eq = EventQueue::getInstance();
        if (!soundFile.empty())
            eq.pushEvent(new SoundEvent(soundFile));
        if (launchVisualizer)
            eq.pushEvent(new LaunchVisualizerEvent());
        else if (!showLayoutName.empty())
            eq.pushEvent(new ShowEvent(showLayoutName, true));
        else if (openFileDialog)
            eq.pushEvent(new OpenFileDialogEvent());
        return true;
    }
    return false;
}

const ivec2& Button::getMinCorner() const { return minCorner; }
const ivec2& Button::getMaxCorner() const { return maxCorner; }
const ivec3& Button::getColor()     const { return color; }
const std::string& Button::getName()           const { return name; }
const std::string& Button::getSoundFile()      const { return soundFile; }
const std::string& Button::getShowLayoutName() const { return showLayoutName; }
bool               Button::getLaunchVisualizer() const { return launchVisualizer; }
bool               Button::getOpenFileDialog()   const { return openFileDialog; }

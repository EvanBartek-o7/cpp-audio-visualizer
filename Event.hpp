#ifndef __EVENT_HPP__
#define __EVENT_HPP__

#include <string>

enum class EventType {
    CLICK,
    SHOW,
    SOUND
};

struct Event {
    EventType type;
    virtual ~Event() {}
};

struct ClickEvent : public Event {
    float mouseX, mouseY;
    ClickEvent(float x, float y) : mouseX(x), mouseY(y) {
        type = EventType::CLICK;
    }
};

struct ShowEvent : public Event {
    std::string layoutName;
    bool visible;
    ShowEvent(const std::string& name, bool show)
        : layoutName(name), visible(show) {
        type = EventType::SHOW;
    }
};

struct SoundEvent : public Event {
    std::string filename;
    SoundEvent(const std::string& file) : filename(file) {
        type = EventType::SOUND;
    }
};

#endif

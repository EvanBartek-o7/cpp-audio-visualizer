#ifndef __EVENT_HPP__
#define __EVENT_HPP__

#include <string>
#include <SDL3/SDL.h>

enum class EventType {
    CLICK,
    SHOW,
    SOUND,
    LAUNCH_VISUALIZER,
    KEY,
    OPEN_FILE_DIALOG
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

struct LaunchVisualizerEvent : public Event {
    LaunchVisualizerEvent() { type = EventType::LAUNCH_VISUALIZER; }
};

struct KeyEvent : public Event {
    SDL_Keycode keycode;
    KeyEvent(SDL_Keycode k) : keycode(k) { type = EventType::KEY; }
};

struct OpenFileDialogEvent : public Event {
    OpenFileDialogEvent() { type = EventType::OPEN_FILE_DIALOG; }
};

#endif

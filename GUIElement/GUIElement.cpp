#include "./GUIElement.hpp"

int GUIElement::nextId = 0;

GUIElement::GUIElement()
    : id(nextId++) {
}

GUIElement::~GUIElement() {
}

int GUIElement::getId() const {
    return id;
}

bool GUIElement::handleEvent(Event*, const vec2&)
{
    return false;
}


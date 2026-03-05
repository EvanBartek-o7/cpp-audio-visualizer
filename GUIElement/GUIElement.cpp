#include "./GUIElement.hpp"

int GUIElement::nextId = 0;

GUIElement::GUIElement(const ivec3& color)
    : id(nextId++), color(color) {
}

GUIElement::~GUIElement() {
}

int GUIElement::getId() const {
    return id;
}

const ivec3& GUIElement::getColor() const {
    return color;
}
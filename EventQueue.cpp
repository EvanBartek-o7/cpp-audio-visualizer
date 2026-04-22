#include "EventQueue.hpp"

EventQueue::EventQueue()
{
}

EventQueue::~EventQueue()
{
    while (!queue.empty())
    {
        delete queue.front();
        queue.pop();
    }
}

EventQueue& EventQueue::getInstance()
{
    static EventQueue alone;
    return alone;
}

void EventQueue::pushEvent(Event* e)
{
    queue.push(e);
}

Event* EventQueue::pollEvent()
{
    if (queue.empty()) return nullptr;
    Event* e = queue.front();
    queue.pop();
    return e;
}

bool EventQueue::hasEvents() const
{
    return !queue.empty();
}

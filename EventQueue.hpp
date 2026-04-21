#ifndef __EVENTQUEUE_HPP__
#define __EVENTQUEUE_HPP__

#include "Event.hpp"
#include <queue>

class EventQueue
{
private:
    EventQueue();
    ~EventQueue();
    EventQueue(const EventQueue&) = delete;
    EventQueue& operator=(const EventQueue&) = delete;

    std::queue<Event*> queue;

public:
    static EventQueue& getInstance();

    void pushEvent(Event* e);
    Event* pollEvent();
    bool hasEvents() const;
};

#endif

#pragma once

#include <functional>
#include <map>
#include <string>
#include <typeindex>

#include "Event.h"

enum class Event
{
    Hit
};


class EventBus
{
private:
    EventBus() = default;

    std::map<std::type_index, std::vector<std::function<void(EventClass*)>>> m_callback;

public:
    EventBus(const EventBus&) = delete;
    EventBus& operator=(const EventBus&) = delete;

    static EventBus& getInstance()
    {
        static EventBus instance;
        return instance;
    }

    template<typename T>
    void AddListener(const std::function<void(EventClass*)>& callback)
    {
        std::type_index id = std::type_index(typeid(T));
        .

        m_callback[id].push_back(callback);
    }
    
    template<typename T>
    void AddEvent(EventClass* eventClass)
    {
        std::type_index id = std::type_index(typeid(T));
        std::vector<std::function<void(EventClass*)>>& vector = m_callback[id];

        for (std::function<void(EventClass*)>& funct : vector)
        {
            funct(eventClass);
        }
    }
    
};


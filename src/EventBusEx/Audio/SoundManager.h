#pragma once
#include "cpu-engine/cpu-engine.h"
#include <memory>
#include <string>
#include <unordered_map>

class SoundManager
{

private:
    struct Sound
    {
        cpu_sound sound;
        cpu_player player;
    };

    std::unordered_map<std::string, std::unique_ptr<Sound>> m_sounds;

    SoundManager() = default;

public:
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    static SoundManager& getInstance()
    {
        static SoundManager instance;
        return instance;
    }

    bool load(const std::string& _name, const char* _path);
    void play(const std::string& _name, float _volume = 1.0f);
    void clear();
};

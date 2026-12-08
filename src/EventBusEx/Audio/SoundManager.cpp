#include "SoundManager.h"
#include "EventBus.h"

SoundManager::SoundManager()
{
    EventBus::getInstance().AddListener<HitEvent>([this](EventClass* eventClass)
        {
            HitEvent* hitEvent = static_cast<HitEvent*> (eventClass);

            play("hit", 1 - hitEvent->hp);
        });
}

bool SoundManager::load(const std::string& _name, const char* _path)
{
    if (m_sounds.contains(_name))
        return true;

    int size = 0;
    byte* data = cpu::LoadFile(_path, size);
    if (data == nullptr)
        return false;

    std::unique_ptr<Sound> sound = std::make_unique<Sound>();
    const bool loaded = sound->sound.LoadWave(data, size);
    delete[] data;
    if (loaded == false)
        return false;

    sound->player.SetSound(&sound->sound);
    m_sounds.emplace(_name, std::move(sound));

    return true;
}

void SoundManager::play(const std::string& _name, float _volume)
{
    auto it = m_sounds.find(_name);
    if (it == m_sounds.end())
        return;

    it->second->player.SetVolume(_volume);
    it->second->player.Play();
}

void SoundManager::clear()
{
    m_sounds.clear();
}

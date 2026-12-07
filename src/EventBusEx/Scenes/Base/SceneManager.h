#pragma once
#include "Scene.h"
#include <functional>
#include <memory>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

class SceneManager
{
private:
    std::vector<std::unique_ptr<Scene>> m_scenes;
    std::vector<std::function<void()>> m_pending;
    int m_currentIndex = -1;
    bool m_busy = false;

    bool hasCurrent() const
    {
        return m_currentIndex >= 0 && m_currentIndex < static_cast<int>(m_scenes.size());
    }

    template<typename T>
    int getSceneIndex() const
    {
        for (int i = 0; i < static_cast<int>(m_scenes.size()); ++i)
        {
            const Scene& scene = *m_scenes[i];
            if (typeid(scene) == typeid(T))
                return i;
        }

        return -1;
    }

    void enterScene(int _index)
    {
        if (hasCurrent())
            m_scenes[m_currentIndex]->onExit();

        m_currentIndex = _index;

        if (hasCurrent())
            m_scenes[m_currentIndex]->onEnter();
    }

    template<typename T>
    void applySetScene()
    {
        int sceneIndex = getSceneIndex<T>();
        if (sceneIndex != -1 && sceneIndex == m_currentIndex)
            return;

        if (sceneIndex == -1)
        {
            m_scenes.push_back(std::make_unique<T>());
            sceneIndex = static_cast<int>(m_scenes.size()) - 1;
        }

        enterScene(sceneIndex);
    }

    template<typename T>
    void applyDeleteScene()
    {
        int sceneIndex = getSceneIndex<T>();
        if (sceneIndex == -1)
            return;

        if (sceneIndex != m_currentIndex)
        {
            m_scenes.erase(m_scenes.begin() + sceneIndex);
            if (sceneIndex < m_currentIndex)
                --m_currentIndex;
            return;
        }

        m_scenes[sceneIndex]->onExit();
        m_scenes.erase(m_scenes.begin() + sceneIndex);

        if (m_scenes.empty())
            m_currentIndex = -1;
        else
            m_currentIndex = sceneIndex > 0 ? sceneIndex - 1 : 0;

        if (hasCurrent())
            m_scenes[m_currentIndex]->onEnter();
    }

    void request(std::function<void()> _action)
    {
        m_pending.push_back(std::move(_action));
        if (!m_busy)
            processPending();
    }

    void processPending()
    {
        m_busy = true;
        while (!m_pending.empty())
        {
            std::function<void()> action = std::move(m_pending.front());
            m_pending.erase(m_pending.begin());
            action();
        }
        m_busy = false;
    }

    template<typename F>
    void runOnCurrent(F&& _call)
    {
        if (!hasCurrent())
            return;

        m_busy = true;
        _call(*m_scenes[m_currentIndex]);
        m_busy = false;

        processPending();
    }
    SceneManager() = default;

public:
    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;

    static SceneManager& getInstance()
    {
        static SceneManager instance = SceneManager();
        return instance;
    }

    ~SceneManager()
    {
        m_busy = true;
        if (hasCurrent())
            m_scenes[m_currentIndex]->onExit();
    }

    void update(float _dt)
    {
        runOnCurrent([_dt](Scene& _scene)
                     { _scene.onUpdate(_dt); });
    }

    void fixedUpdate(float _dt)
    {
        runOnCurrent([_dt](Scene& _scene)
                     { _scene.onFixedUpdate(_dt); });
    }

    void render(int _pass)
    {
        runOnCurrent([_pass](Scene& _scene)
                     { _scene.onRender(_pass); });
    }

    template<typename T>
    void setScene()
    {
        static_assert(std::is_base_of_v<Scene, T>, "T doit heriter de Scene");
        request([this]
                { applySetScene<T>(); });
    }

    template<typename T>
    void deleteScene()
    {
        static_assert(std::is_base_of_v<Scene, T>, "T doit heriter de Scene");
        request([this]
                { applyDeleteScene<T>(); });
    }
};

#pragma once

#include "Scenes/Base/SceneManager.h"

class App
{

private:
    SceneManager& m_sceneManager = SceneManager::getInstance();

public:
    App();

    void OnStart();
    void OnUpdate();
    void OnExit();
    void OnRender(int pass);
};

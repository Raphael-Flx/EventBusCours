#include "App.h"
#include "Audio/SoundManager.h"
#include "Scenes/DemoScene.h"
#include "cpu-core.h"
#include "cpu-engine/cpu-engine.h"

App::App()
{
    CPU_CALLBACK_START(OnStart);
    CPU_CALLBACK_UPDATE(OnUpdate);
    CPU_CALLBACK_EXIT(OnExit);
    CPU_CALLBACK_RENDER(OnRender);
}

void App::OnStart()
{
    m_sceneManager.setScene<DemoScene>();
}

void App::OnUpdate()
{
    m_sceneManager.update(cpuTime.delta);
}

void App::OnExit()
{
    SoundManager::getInstance().clear();
}

void App::OnRender(int pass)
{
    m_sceneManager.render(pass);
}

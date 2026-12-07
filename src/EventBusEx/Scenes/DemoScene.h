#pragma once
#include "cpu-engine/cpu-engine.h"
#include "Camera/Cam.h"
#include "Characters/Enemy.h"
#include "Characters/Player.h"
#include "Scenes/Base/Scene.h"
#include "UI/Hud.h"

class DemoScene : public Scene
{

private:
    cpu_mesh m_planeMesh;
    cpu_entity* m_floor;

    Player m_player;
    Enemy m_enemy;
    Cam m_cam;

    Hud m_hud{m_player, m_enemy};

public:
    void onEnter() override;
    void onExit() override;
    void onUpdate(float _dt) override;
    void onRender(int _pass) override;
};

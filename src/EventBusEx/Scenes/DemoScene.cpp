#include "DemoScene.h"
#include "Audio/SoundManager.h"

void DemoScene::onEnter()
{
    cpuEngine.SetGravity({0, -10, 0});
    SoundManager::getInstance().load("hit", "../../res/EventBusEx/hit.wav");

    m_player.init({0, 2, 10});
    m_enemy.init({9, 2, 1});

    m_planeMesh.CreateCube();
    m_floor = cpuEngine.CreateEntity();
    m_floor->pMesh = &m_planeMesh;
    m_floor->transform.pos = {0, -2, 10};
    m_floor->transform.sca = {20, 0.1f, 20};
    m_floor->isStatic = true;
    m_floor->collider = ActiveCollider::OBB;
    m_floor->recalculateCollider();

    m_hud.init();
}
void DemoScene::onExit()
{
}
void DemoScene::onUpdate(float _dt)
{
    m_player.update(_dt);
    m_enemy.update(_dt);
    m_cam.follow(*m_player.getEntity());

    m_hud.update();
}
void DemoScene::onRender(int _pass)
{
    if (_pass != CPU_PASS_UI_END)
        return;

    m_hud.draw();
}

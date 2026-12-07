#pragma once

class Scene
{

public:
    virtual ~Scene() = default;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;
    virtual void onUpdate(float _dt) = 0;
    virtual void onFixedUpdate(float _dt) {};
    virtual void onRender(int _pass) = 0;
};

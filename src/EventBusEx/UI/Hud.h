#pragma once
#include "cpu-engine/cpu-engine.h"
#include "Characters/Enemy.h"
#include "Characters/Player.h"

class Hud
{

private:
    const Player& m_player;
    const Enemy& m_enemy;

    cpu_texture m_overlayTexture;
    cpu_sprite* m_overlaySprite = nullptr;
    float m_overlayThreshold = 0.2f;

    cpu_font m_font;
    float m_warningRange = 7;
    int m_warningTop = 40;
    XMFLOAT3 m_warningTint = CPU_RED;

    void drawHealthBar();
    void drawWarning();

public:
    Hud(const Player& _player, const Enemy& _enemy) : m_player(_player), m_enemy(_enemy) {}

    void init();
    void update();
    void draw();
};

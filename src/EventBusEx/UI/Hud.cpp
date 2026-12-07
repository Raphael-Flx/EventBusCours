#include "Hud.h"

void Hud::init()
{
    m_font.Create(32);

    if (m_overlayTexture.Load("../../res/EventBusEx/overlay.png") == false)
        return;

    m_overlaySprite = cpuEngine.CreateSprite();
    m_overlaySprite->pTexture = &m_overlayTexture;
    m_overlaySprite->width = cpuDevice.GetWidth();
    m_overlaySprite->height = cpuDevice.GetHeight();
    m_overlaySprite->visible = false;
}

void Hud::update()
{
    if (m_overlaySprite)
        m_overlaySprite->visible = m_player.getHpRatio() < m_overlayThreshold;
}

void Hud::draw()
{
    drawHealthBar();
    drawWarning();
}

void Hud::drawHealthBar()
{
    const int x = 16;
    const int y = cpuDevice.GetHeight() - 16 - 18;
    const int fillWidth = static_cast<int>(220 * m_player.getHpRatio());

    XMFLOAT3 barBackColor = {0.15f, 0.15f, 0.15f};
    XMFLOAT3 barFillColor = {0.2f, 0.85f, 0.3f};
    XMFLOAT3 barBorderColor = CPU_WHITE;

    cpuDevice.FillRectangle(x, y, 200, 18, barBackColor);
    if (fillWidth > 0)
        cpuDevice.FillRectangle(x, y, fillWidth, 18, barFillColor);
    cpuDevice.DrawRectangle(x, y, 220, 18, barBorderColor);
}

void Hud::drawWarning()
{
    XMVECTOR delta = XMVectorSubtract(XMLoadFloat3(&m_player.getPosition()), XMLoadFloat3(&m_enemy.getPosition()));
    if (XMVectorGetX(XMVector3Length(delta)) >= m_warningRange)
        return;

    cpuDevice.DrawText(&m_font, "ATTENTION", cpuDevice.GetWidth() / 2, m_warningTop, CPU_TEXT_CENTER, &m_warningTint);
}

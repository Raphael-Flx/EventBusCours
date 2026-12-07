#include "2D/cpu_sprite.h"
#include "pch.h"

cpu_sprite::cpu_sprite()
{
    pTexture = nullptr;
    x = 0;
    y = 0;
    z = 0;

    width = 0;
    height = 0;

    scaleX = 1;
    scaleY = 1;

    angle = 0;
    alpha = 1;

    anchorX = 0;
    anchorY = 0;

    visible = true;
    quality = CPU_SPRITE_QUALITY::NEAREST;
}
bool cpu_sprite::IsIdentity() const
{

    return GetScaleX() == 1 && GetScaleY() == 1 && angle == 0 && alpha == 1;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void cpu_sprite::CenterAnchor()
{
    if (pTexture)
    {
        anchorX = pTexture->width / 2;
        anchorY = pTexture->height / 2;
    }
}
float cpu_sprite::GetDisplayWidth() const
{

    float base = (width > 0) ? width : (pTexture ? pTexture->width : 0);
    return base * scaleX;
}
float cpu_sprite::GetDisplayHeight() const
{

    float base = (height > 0) ? height : (pTexture ? pTexture->height : 0);
    return base * scaleY;
}
float cpu_sprite::GetScaleX() const
{
    if (pTexture)
        return GetDisplayWidth() / pTexture->width;
    return GetDisplayWidth();
}
float cpu_sprite::GetScaleY() const
{
    if (pTexture)
        return GetDisplayHeight() / pTexture->height;
    return GetDisplayHeight();
}

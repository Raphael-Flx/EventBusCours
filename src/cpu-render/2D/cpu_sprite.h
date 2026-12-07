#pragma once

enum class CPU_SPRITE_QUALITY
{
    NEAREST,
    BILINEAR,
    BOX,
    AUTO
};

struct cpu_sprite : public cpu_object
{
public:
    cpu_texture* pTexture;
    int x;
    int y;
    int z;

    int width;
    int height;

    float scaleX;
    float scaleY;

    float angle;
    float alpha;

    int anchorX;
    int anchorY;

    bool visible;
    CPU_SPRITE_QUALITY quality;

public:
    cpu_sprite();

    bool IsIdentity() const;

    void CenterAnchor();

    float GetDisplayWidth() const;
    float GetDisplayHeight() const;

    float GetScaleX() const;
    float GetScaleY() const;
};

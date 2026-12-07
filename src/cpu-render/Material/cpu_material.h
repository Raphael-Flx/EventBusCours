#pragma once

struct cpu_material
{
public:
	byte lighting;
	CPU_PS_FUNC ps;
	XMFLOAT3 color;
    float alpha = 1.f;
	cpu_texture* pTexture;
	void* values;

public:
	cpu_material();
};

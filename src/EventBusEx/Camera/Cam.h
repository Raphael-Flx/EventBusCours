#pragma once
#include "cpu-engine/cpu-engine.h"

class Cam
{

private:
    float m_distance = 10;
    float m_height = 5;

public:
    void follow(const cpu_entity& _target);
};

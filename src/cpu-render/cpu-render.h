#pragma once

// Sylvain Seccia
// https://www.seccia.com

// Include
#include "../cpu-core/cpu-core.h"

// Forward declarations
struct cpu_camera;
struct cpu_ps_io;

// Types
using CPU_PS_FUNC						= void(*)(cpu_ps_io& data);

// Light
#define CPU_LIGHTING_UNLIT				0
#define CPU_LIGHTING_GOURAUD			1
#define CPU_LIGHTING_LAMBERT			2

// Text
#define CPU_TEXT_LEFT					0
#define CPU_TEXT_CENTER					1
#define CPU_TEXT_RIGHT					2

// Clear
#define CPU_CLEAR_NONE					0
#define CPU_CLEAR_COLOR					1
#define CPU_CLEAR_SKY					2

// Depth
#define CPU_DEPTH_NONE					0
#define CPU_DEPTH_READ					1
#define CPU_DEPTH_WRITE					2
#define CPU_DEPTH_RW					(CPU_DEPTH_READ | CPU_DEPTH_WRITE)

// Particle
#define CPU_PARTICLE_INTENSITY			0
#define CPU_PARTICLE_OPAQUE				1

// Engine
#include "Core/cpu_global.h"
#include "Core/cpu_tile.h"
#include "Material/cpu_texture.h"
#include "2D/cpu_sprite.h"
#include "2D/cpu_font.h"
#include "Scene/cpu_light.h"
#include "Scene/cpu_frustum.h"
#include "Scene/cpu_camera.h"
#include "Particles/cpu_particle_physics.h"
#include "Particles/cpu_particle_data.h"
#include "Particles/cpu_particle_emitter.h"
#include "Material/cpu_material.h"
#include "Pipeline/cpu_vertex_out.h"
#include "Pipeline/cpu_pixel.h"
#include "Pipeline/cpu_ps_io.h"
#include "Pipeline/cpu_draw.h"
#include "Core/cpu_rt.h"
#include "Core/cpu_device.h"

#ifndef CVAS_H
#define CVAS_H

/*
 * NOTE: This is the engine's main header. Here we include all
 * the important files that include functions that may be used by the 
 * user. All client side projects must include this header first.
 */

#include <Core/defines.h>
#include <Core/main.h>
#include <Core/engine.h>
#include <Core/input.h>
#include <Core/logger.h>

#include <Platform/platform_keycodes.h>
#include <Platform/platform.h>

#include <Math/mat.h>
#include <Math/vec.h>
#include <Math/math_utils.h>

#include <Renderer/camera.h>
#include <Renderer/shader.h>
#include <Renderer/texture.h>
#include <Renderer/mesh.h>
#include <Renderer/material.h>
#include <Renderer/lighting.h>

#endif

// WallclockUtils.h - Contains declaration of functions regarding wall clock
// scenes.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#pragma once

class ShaderProgram;

namespace Wallclock {
/**
 * @brief Updates wallclock pins in given shader program.
 * @param shaderProgram
 */
void updateClock(ShaderProgram& shaderProgram);
} // namespace Wallclock

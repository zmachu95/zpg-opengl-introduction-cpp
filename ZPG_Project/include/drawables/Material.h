// Material.h - Contains definition of Material struct.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include <glm/ext/vector_float3.hpp>

/**
 * @brief Represents lighting material properties.
 */
struct Material {
    glm::vec3 diffuseFactors{1.0f};
    glm::vec3 specularFactors{1.0f};
    float shininessExponent = 1.0f;
};

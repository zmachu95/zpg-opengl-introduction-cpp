// ModelCore.h - Contains declaration of ModelCore namespace.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include <functional>
#include <glm/fwd.hpp>
#include <memory>
#include <vector>

class ITexture;
class ShaderProgram;
struct Material;

using GLuint = unsigned int;
using GLsizei = int;
using TexturePtr = std::shared_ptr<ITexture>;

/**
 * @brief Provides common methods for instantiating models.
 */
namespace ModelCore {
void createVaoAndVerticesVbo(const float* verticesData,
        size_t arrayElementsCount, GLuint attributesCount, bool uses2dTextures,
        GLuint& vao, GLuint& verticesVbo, size_t& verticesCount);

/**
 * @brief Adds given number of vertex attributes to currently active VAO object.
 * @param attributesCount Number of vertex attributes to add.
 * @param uses2dTextures Flag whether model uses 2D textures.
 */
void addVertexAttributes(GLuint vao, GLuint verticesVbo, GLuint attributesCount,
        bool uses2dTextures);

/**
 * @brief Draws a model in the currently active scene.
 * @param shaderProgram Shader program to be used for drawing the model.
 * @param transformation Transformation applied to the model.
 * @param textures Reference to vector with textures.
 * @param material Reference to material properties.
 * @param drawCall Callback for performing draw call.
 */
void draw(ShaderProgram& shaderProgram, const glm::mat4& transformation,
        const std::vector<TexturePtr>& textures, const Material& material,
        std::function<void()> drawCall);

/**
 * @brief Gets the number of dimensions in 3D.
 * @return Number of dimensions in 3D.
 */
int getNumberOfDimensions();
} // namespace ModelCore

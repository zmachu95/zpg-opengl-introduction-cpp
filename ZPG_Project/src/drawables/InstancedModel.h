// InstancedModel.h - Contains declaration of InstancedModel class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include <drawables/Material.h>
#include <glm/fwd.hpp>
#include <memory>
#include <vector>

class ShaderProgram;
class ITexture;

using GLuint = unsigned int;
using GLsizei = int;
using TexturePtr = std::shared_ptr<ITexture>;

/**
 * @brief Represents instanced OpenGL model with its VBO and VAO objects.
 */
class InstancedModel {
  public:
    /**
     * @brief InstancedModel move constructor.
     * @param other The source model to be moved.
     */
    InstancedModel(InstancedModel&& other) noexcept;

    /**
     * @brief InstancedModel copy constructor. This constructor is intentionally
     * deleted to prevent OpenGL from accidentally discarding the VBO and VAO
     * objects.
     */
    InstancedModel(const InstancedModel&) = delete;

    ~InstancedModel();

    /*
     *
     */

    /**
     * @brief InstancedModel move operator.
     * @param other The source model to be moved.
     * @return Moved InstancedModel object.
     */
    InstancedModel& operator=(InstancedModel&& other) noexcept;

    /**
     * @brief Copy-by-reference operator. This operator is intentionally deleted
     * to prevent OpenGL from accidentally discarding the VBO and VAO objects.
     */
    InstancedModel& operator=(const InstancedModel& other) = delete;

    /*
     *
     */

    /**
     * @brief Factory method for creating new instanced model from supplied
     * vertices data array and positions.
     * @param verticesData Array containing vertices data.
     * @param arrayElementsCount The total number of floats in the array.
     * @param attributesCount Number of attributes in the data.
     * @param uses2dTextures Supply true if model uses 2D textures, otherwise
     * false.
     * @param positions Array with positions for instances.
     * @param positionElementsCount The total number of floats in the positions
     * array.
     * @return New InstancedModel object.
     * @throw std::invalid_argument Thrown when the supplied array is not
     * divisible by 6 or 8 (3 position floats + 3 color floats + 2 uv floats)
     * respectively.
     */
    static InstancedModel fromVerticesData(const float* verticesData,
            size_t arrayElementsCount, GLuint attributesCount,
            bool uses2dTextures, const float* positions,
            size_t positionElementsCount);

    /*
     *
     */

    /**
     * @brief Finds the closest instance position to
     * given guess coordinates.
     * @param guess Guessed coordinates of the instance.
     * @return Instance coordinates with closest position.
     */
    glm::vec3 findClosestPosition(glm::vec3 guess) const;

    /**
     * @brief Gets ID of bound VAO object.
     * @return GLuint with VAO ID.
     */
    GLuint getVao() const;

    /**
     * @brief Gets ID of bound vertices VBO object.
     * @return GLuint with vertices VBO ID.
     */
    GLuint getVerticesVbo() const;

    /**
     * @brief Gets ID of bound positions VBO object.
     * @return GLuint with positions VBO ID.
     */
    GLuint getPositionsVbo() const;

    /**
     * @brief Gets number of instances.
     * @return The number of instances.
     */
    GLsizei getInstancesCount() const;

    /**
     * @brief Gets the number of vertices in the model.
     * @return Vertices count.
     */
    GLsizei getVerticesCount() const;

    /*
     *
     */

    /**
     * @brief Draws the model in the currently active scene.
     * @param shaderProgram Shader program to be used for drawing the model.
     * @param transformation Transformation applied to the model.
     * @param textures Reference to vector with textures.
     * @param material Reference to material properties.
     */
    void draw(ShaderProgram& shaderProgram, const glm::mat4& transformation,
            const std::vector<TexturePtr>& textures,
            const Material& material) const;

  private:
    GLuint m_vao;
    GLuint m_verticesVbo;
    GLuint m_positionsVbo;
    GLsizei m_verticesCount;
    std::vector<glm::vec3> m_instancePositions;

    /**
     * @brief Default InstancedModel constructor.
     * @param vao ID of VAO array.
     * @param verticesVbo ID of VBO array.
     * @param verticeCount Number of vertices in the model.
     */
    InstancedModel(GLuint vao, GLuint verticesVbo, GLuint positionsVbo,
            GLsizei verticeCount,
            const std::vector<glm::vec3>& instancePositions);

    /**
     * @brief Adds given number of attributes to currently active VAO object.
     * @param attributesCount Number of attributes to add.
     * @param uses2dTextures Flag whether model uses 2D textures.
     * @param vao VAO ID.
     * @param verticesVbo Vertices VBO ID.
     * @param positionsVbo Positions VBO ID.
     */
    static void addVertexAndPositionAttributes(GLuint attributesCount,
            bool uses2dTextures, GLuint vao, GLuint verticesVbo,
            GLuint positionsVbo);

    /**
     * @brief Deletes the encapsulated VAO object from OpenGL.
     */
    void deleteVao();

    /**
     * @brief Deletes the encapsulated VBO objects from OpenGL.
     */
    void deleteVbos();

    /**
     * @brief Performs a draw call.
     */
    void makeDrawCall() const;
};

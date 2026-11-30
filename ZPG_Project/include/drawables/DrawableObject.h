// DrawableObject.h - Contains declaration of DrawableObject class.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#pragma once

#include <drawables/Material.h>
#include <glm/fwd.hpp>
#include <memory>
#include <transformations/IGroupedTransformation.h>
#include <vector>

class InstancedModel;
class ITexture;
class Model;
class ShaderProgram;

/**
 * @brief Alias for byte.
 */
using Byte = unsigned char;

/**
 * @brief Pointer to Model object.
 */
using ModelPtr = std::shared_ptr<Model>;

/**
 * @brief Pointer to InstancedModel object.
 */
using InstancedModelPtr = std::shared_ptr<InstancedModel>;

/**
 * @brief Pointer to ITexture object.
 */
using TexturePtr = std::shared_ptr<ITexture>;

/**
 * @brief Represents a drawable object with its spatial transformation and
 * potentially textures.
 */
class DrawableObject {
  public:
    /**
     * @brief DrawableObject standard constructor with classic Model.
     * @param model The model to bind.
     * @param id ID to assign.
     * @param pointLightIndex Point light index to assign.
     */
    DrawableObject(const ModelPtr& model, Byte id, int pointLightIndex);

    /**
     * @brief DrawableObject standard constructor with InstancedModel.
     * @param instancedModel The instanced model to bind.
     * @param id ID to assign.
     */
    DrawableObject(const InstancedModelPtr& instancedModel, Byte id);

    /**
     * @brief DrawableObject copy constructor. This constructor is deleted to
     * prevent two objects sharing the same ID and same transformations.
     */
    DrawableObject(const DrawableObject&) = delete;

    /**
     * @brief DrawableObject move constructor.
     */
    DrawableObject(DrawableObject&& other) noexcept;

    ~DrawableObject() = default;

    /*
     *
     */

    /**
     * @brief DrawableObject copy operator. This operator is deleted to
     * prevent two objects sharing the same ID and same transformations.
     */
    DrawableObject& operator=(const DrawableObject&) = delete;

    /**
     * @brief DrawableObject move operator. This operator is deleted to
     * prevent dangling reference problems.
     */
    DrawableObject& operator=(DrawableObject&& other) noexcept = delete;

    /**
     * @brief Clones this drawable object into a standalone copy with supplied
     * ID. Only textures are copied to the clone; transformations are completely
     * ignored.
     * @param newId The ID assigned to the new copy.
     * @param newLightIndex The point light index assigned to the new copy.
     * @return Standalone clone with given ID.
     */
    DrawableObject cloneWithoutTransformations(
            Byte newId, int newLightIndex) const;

    /*
     *
     */

    /**
     * @brief Gets point light index value for non-light objects.
     * @return Pointlight index value for non-light objects.
     */
    static int pointLightIndexNone();

    /**
     * @brief In case of instanced model, finds the closest instance position to
     * given guess coordinates.
     * @param guess Guessed coordinates of the instance.
     * @return Instance coordinates with closest position.
     */
    glm::vec3 findClosestPosition(glm::vec3 guess) const;

    /**
     * @brief Gets this object's ID.
     * @return This object's ID.
     */
    Byte getId() const;

    /**
     * @brief Gets the object's point light index.
     * @return This object's point light index.
     */
    int getPointLightIndex() const;

    /**
     * @brief Gets the object's material.
     * @return The material for lighting purposes.
     */
    Material& getMaterial();

    /**
     * @brief Gets the spatial transformation.
     * @return Reference to GroupedTransformation object.
     */
    GroupedTransformationPtr getTransformation();

    /**
     * @brief Checks whether the encapsulated model is instanced.
     * @return true if the model is instanced, otherwise returns false.
     */
    bool isInstanced() const;

    /**
     * @brief Checks whether the object is a point light.
     * @return true if the object is a point light, otherwise returns false.
     */
    bool isPointLight() const;

    /*
     *
     */

    /**
     * @brief Draws the object in the currently active scene.
     * @param shaderProgram Shader program to be used for drawing the model.
     */
    void draw(ShaderProgram& shaderProgram);

    /**
     * @brief Updates the position of a point light represented by this object
     * in given shader program.
     * @param shaderProgram The shader program.
     */
    void updatePointLightPosition(ShaderProgram& shaderProgram);

    /*
     *
     */

    /**
     * @brief Adds texture to the object.
     * @param texture Texture to be added.
     * @return Reference to self.
     */
    DrawableObject& addTexture(const TexturePtr& texture);

    /**
     * @brief Sets the object's material.
     * @param material The new material to set.
     */
    void setMaterial(const Material& material);

  private:
    Byte m_id;
    int m_pointLightIdx;
    Material m_material;
    ModelPtr m_model;
    InstancedModelPtr m_instancedModel;
    GroupedTransformationPtr m_transformation;
    std::vector<TexturePtr> m_textures;
};

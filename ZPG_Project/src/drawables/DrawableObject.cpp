// DrawableObject.cpp - Contains definition of DrawableObject class.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#include "Model.h"
#include <drawables/DrawableObject.h>
#include <drawables/Material.h>
#include <glm/glm.hpp>
#include <lighting/LightingManager.h>
#include <memory>
#include <shaders/ShaderProgram.h>
#include <textures/ITexture.h>
#include <transformations/GroupedTransformationFactory.h>
#include <transformations/IGroupedTransformation.h>
#include <type_traits>
#include <utility>
#include <vector>

DrawableObject::DrawableObject(
        const ModelPtr& model, Byte id, int pointLightIndex)
    : m_id{id}, m_pointLightIdx{pointLightIndex}, m_material{}, m_model{model},
      m_transformation{
              GroupedTransformationFactory::createGroupedTransformation()},
      m_textures{} {}

DrawableObject::DrawableObject(
        DrawableObject&& other) noexcept
    : m_id{std::exchange(other.m_id, 0)},
      m_pointLightIdx{
              std::exchange(other.m_pointLightIdx, pointLightIndexNone())},
      m_material{std::move(other.m_material)},
      m_model{std::move(other.m_model)},
      m_transformation{std::move(other.m_transformation)},
      m_textures{std::move(other.m_textures)} {}

DrawableObject& DrawableObject::addTexture(
        const TexturePtr& texture) {
    this->m_textures.push_back(texture);
    return *this;
}

DrawableObject DrawableObject::cloneWithoutTransformations(
        Byte newId, int newLightIndex) const {
    DrawableObject clone = DrawableObject{this->m_model, newId, newLightIndex};
    clone.m_textures = this->m_textures;
    return clone;
}

void DrawableObject::draw(
        ShaderProgram& shaderProgram) {
    if (this->m_model) {
        this->m_model->draw(shaderProgram, this->m_transformation->getMatrix(),
                this->m_textures, this->m_material);
    }
}

void DrawableObject::updatePointLightPosition(
        ShaderProgram& shaderProgram) {
    if (this->isPointLight()) {
        glm::vec3 position =
                glm::vec3(this->getTransformation()->getMatrix()[3]);

        LightingManager::PointLights::setLightPosition(
                shaderProgram, (unsigned int)this->m_pointLightIdx, position);
        LightingManager::PointLights::setLightEnabled(
                shaderProgram, (unsigned int)this->m_pointLightIdx, true);
    }
}

int DrawableObject::pointLightIndexNone() { return -1; }

Byte DrawableObject::getId() const { return this->m_id; }

int DrawableObject::getPointLightIndex() const { return this->m_pointLightIdx; }

GroupedTransformationPtr DrawableObject::getTransformation() {
    return this->m_transformation;
}

Material& DrawableObject::getMaterial() { return this->m_material; }

void DrawableObject::setMaterial(
        const Material& material) {
    this->m_material = material;
}

bool DrawableObject::isPointLight() const { return this->m_pointLightIdx >= 0; }

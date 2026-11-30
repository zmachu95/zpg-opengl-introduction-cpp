// InstancedModel.cpp - Contains definition of InstancedModel class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#ifndef GLAD_GL_H_
#include <glad/gl.h>
#endif

#include "InstancedModel.h"
#include "ModelCore.h"
#include <shaders/ShaderProgram.h>

#include <drawables/Material.h>
#include <glm/mat4x4.hpp>
#include <iostream>
#include <stdexcept>
#include <string>
#include <textures/ITexture.h>
#include <utility>
#include <vector>

using namespace std::string_literals;

InstancedModel::InstancedModel(
        GLuint vao, GLuint verticesVbo, GLuint positionsVbo,
        GLsizei verticeCount, const std::vector<glm::vec3>& instancePositions)
    : m_vao{vao}, m_verticesVbo{verticesVbo}, m_positionsVbo{positionsVbo},
      m_verticesCount{verticeCount}, m_instancePositions{instancePositions} {
    std::cout << "Creating instanced model with VAO ID " << vao
              << ", vertices VBO ID " << verticesVbo << ", positions VBO ID "
              << positionsVbo << ", " << verticeCount << " vertices and "
              << instancePositions.size() << " instances.\n ";
}

InstancedModel::InstancedModel(
        InstancedModel&& other) noexcept
    : m_vao{std::exchange(other.m_vao, 0)},
      m_verticesVbo{std::exchange(other.m_verticesVbo, 0)},
      m_positionsVbo{std::exchange(other.m_positionsVbo, 0)},
      m_verticesCount{std::exchange(other.m_verticesCount, 0)},
      m_instancePositions{std::move(other.m_instancePositions)} {}

InstancedModel::~InstancedModel() {
    this->deleteVao();
    this->deleteVbos();
}

InstancedModel& InstancedModel::operator=(
        InstancedModel&& other) noexcept {
    if (this != &other) {
        deleteVao();
        deleteVbos();

        this->m_vao = std::exchange(other.m_vao, 0);
        this->m_verticesVbo = std::exchange(other.m_verticesVbo, 0);
        this->m_positionsVbo = std::exchange(other.m_positionsVbo, 0);
        this->m_verticesCount = std::exchange(other.m_verticesCount, 0);
        this->m_instancePositions = std::move(other.m_instancePositions);
    }

    return *this;
}

InstancedModel InstancedModel::fromVerticesData(
        const float* verticesData, size_t arrayElementsCount,
        GLuint attributesCount, bool uses2dTextures, const float* positions,
        size_t positionElementsCount) {
    if (positionElementsCount % ModelCore::getNumberOfDimensions() != 0) {
        throw std::invalid_argument(
                "Supplied positions array is not divisible by "
                + std::to_string(ModelCore::getNumberOfDimensions()) + "!");
    }

    GLuint vao, verticesVbo;
    size_t verticesCount;
    ModelCore::createVaoAndVerticesVbo(verticesData, arrayElementsCount,
            attributesCount, uses2dTextures, vao, verticesVbo, verticesCount);

    GLuint positionsVbo = 0;
    glGenBuffers(1, &positionsVbo); // generate the VBOs
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, positionsVbo);
    glBufferData(GL_ARRAY_BUFFER,
            (GLsizeiptr)(positionElementsCount * sizeof(float)),
            (const void*)positions, GL_STATIC_DRAW);

    std::vector<glm::vec3> instancePositions{};
    size_t instancesCount =
            positionElementsCount / ModelCore::getNumberOfDimensions();
    for (size_t i = 0; i < instancesCount; i++) {
        float x = positions[i * ModelCore::getNumberOfDimensions()];
        float y = positions[i * ModelCore::getNumberOfDimensions() + 1];
        float z = positions[i * ModelCore::getNumberOfDimensions() + 2];

        instancePositions.push_back(glm::vec3{x, y, z});
    }

    InstancedModel::addVertexAndPositionAttributes(
            attributesCount, uses2dTextures, vao, verticesVbo, positionsVbo);

    return InstancedModel(vao, verticesVbo, positionsVbo,
            (GLsizei)verticesCount, instancePositions);
}

void InstancedModel::addVertexAndPositionAttributes(
        GLuint attributesCount, bool uses2dTextures, GLuint vao,
        GLuint verticesVbo, GLuint positionsVbo) {
    ModelCore::addVertexAttributes(
            vao, verticesVbo, attributesCount, uses2dTextures);

    // add instance positions
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, positionsVbo);
    GLuint instancePositionsAttr = 4; // attributesCount + 1;
    glEnableVertexAttribArray(instancePositionsAttr);
    glVertexAttribPointer(instancePositionsAttr,
            ModelCore::getNumberOfDimensions(), GL_FLOAT, GL_FALSE,
            ModelCore::getNumberOfDimensions() * sizeof(float), (GLvoid*)0);
    glVertexAttribDivisor(
            instancePositionsAttr, 1); // update value for each instance
    glBindVertexArray(0);
}

void InstancedModel::deleteVao() {
    if (this->m_vao != 0) {
        std::cout << "Deleting VAO with id " << this->m_vao << ".\n";
        glDeleteVertexArrays(1, &this->m_vao);
        this->m_vao = 0;
    }
}

void InstancedModel::deleteVbos() {
    if (this->m_verticesVbo != 0) {
        std::cout << "Deleting vertices VBO with id " << this->m_verticesVbo
                  << ".\n";
        glDeleteBuffers(1, &this->m_verticesVbo);
        this->m_verticesVbo = 0;
    }
    if (this->m_positionsVbo != 0) {
        std::cout << "Deleting positions VBO with id " << this->m_positionsVbo
                  << ".\n";
        glDeleteBuffers(1, &this->m_positionsVbo);
        this->m_positionsVbo = 0;
    }
}

GLsizei InstancedModel::getInstancesCount() const {
    return this->m_instancePositions.size();
}

GLuint InstancedModel::getVao() const { return this->m_vao; }

GLuint InstancedModel::getVerticesVbo() const { return this->m_verticesVbo; }

GLuint InstancedModel::getPositionsVbo() const { return this->m_positionsVbo; }

GLsizei InstancedModel::getVerticesCount() const {
    return this->m_verticesCount;
}

void InstancedModel::draw(
        ShaderProgram& shaderProgram, const glm::mat4& transformation,
        const std::vector<TexturePtr>& textures,
        const Material& material) const {
    if (this->m_vao != 0 && this->m_verticesVbo != 0) {
        ModelCore::draw(shaderProgram, transformation, textures, material,
                [this]() { this->makeDrawCall(); });
    }
}

void InstancedModel::makeDrawCall() const {
    glBindVertexArray(this->m_vao);
    glDrawArraysInstanced(GL_TRIANGLES, 0, this->m_verticesCount,
            this->getInstancesCount()); // mode, first, vertices count,
                                        // instances count
    glBindVertexArray(0);
}

glm::vec3 InstancedModel::findClosestPosition(
        glm::vec3 guess) const {
    glm::vec3 finalPos = this->m_instancePositions[0];

    for (size_t i = 1; i < this->m_instancePositions.size(); i++) {
        float currentDiffX = guess.x - this->m_instancePositions[i].x;
        float currentDiffY = guess.y - this->m_instancePositions[i].y;
        float currentDiffZ = guess.z - this->m_instancePositions[i].z;

        float smallestDiffX = guess.x - finalPos.x;
        float smallestDiffY = guess.y - finalPos.y;
        float smallestDiffZ = guess.z - finalPos.z;

        if (currentDiffX * currentDiffX + currentDiffY * currentDiffY
                        + currentDiffZ * currentDiffZ
                < smallestDiffX * smallestDiffX + smallestDiffY * smallestDiffY
                          + smallestDiffZ * smallestDiffZ) {
            finalPos = this->m_instancePositions[i];
        }
    }

    return finalPos;
}

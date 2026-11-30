// Model.cpp - Contains definition of Model class.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#ifndef GLAD_GL_H_
#include <glad/gl.h>
#endif

#include "Model.h"
#include "ModelCore.h"
#include <shaders/ShaderProgram.h>

#include <drawables/Material.h>
#include <iostream>
#include <utility>
#include <vector>

using namespace std::string_literals;

Model::Model(
        GLuint vao, GLuint vbo, GLsizei verticeCount)
    : m_vao{vao}, m_vbo{vbo}, m_verticesCount{verticeCount} {
    std::cout << "Creating model with VAO ID " << vao << ", VBO ID " << vbo
              << " and " << verticeCount << " vertices.\n";
}

Model::Model(
        Model&& other) noexcept
    : m_vao{std::exchange(other.m_vao, 0)},
      m_vbo{std::exchange(other.m_vbo, 0)},
      m_verticesCount{std::exchange(other.m_verticesCount, 0)} {}

Model::~Model() {
    this->deleteVao();
    this->deleteVbo();
}

Model& Model::operator=(
        Model&& other) noexcept {
    if (this != &other) {
        deleteVao();
        deleteVbo();

        this->m_vao = std::exchange(other.m_vao, 0);
        this->m_vbo = std::exchange(other.m_vbo, 0);
        this->m_verticesCount = std::exchange(other.m_verticesCount, 0);
    }

    return *this;
}

Model Model::fromVerticesData(
        const float* verticesData, size_t arrayElementsCount,
        GLuint attributesCount, bool uses2dTextures) {
    GLuint vao, vbo;
    size_t verticesCount;
    ModelCore::createVaoAndVerticesVbo(verticesData, arrayElementsCount,
            attributesCount, uses2dTextures, vao, vbo, verticesCount);
    ModelCore::addVertexAttributes(vao, vbo, attributesCount, uses2dTextures);

    return Model(vao, vbo, (GLsizei)verticesCount);
}

void Model::deleteVao() {
    if (this->m_vao != 0) {
        std::cout << "Deleting VAO with id " << this->m_vao << ".\n";
        glDeleteVertexArrays(1, &this->m_vao);
        this->m_vao = 0;
    }
}

void Model::deleteVbo() {
    if (this->m_vbo != 0) {
        std::cout << "Deleting VBO with id " << this->m_vbo << ".\n";
        glDeleteBuffers(1, &this->m_vbo);
        this->m_vbo = 0;
    }
}

const GLuint Model::getVao() const { return this->m_vao; }

const GLuint Model::getVbo() const { return this->m_vbo; }

const GLsizei Model::getVerticesCount() const { return this->m_verticesCount; }

void Model::draw(
        ShaderProgram& shaderProgram, const glm::mat4& transformation,
        const std::vector<TexturePtr>& textures,
        const Material& material) const {
    if (this->m_vao != 0 && this->m_vbo != 0) {
        ModelCore::draw(shaderProgram, transformation, textures, material,
                [this]() { this->makeDrawCall(); });
    }
}

void Model::makeDrawCall() const {
    glBindVertexArray(this->m_vao);
    glDrawArrays(GL_TRIANGLES, 0,
            this->m_verticesCount); // mode,first,count
    glBindVertexArray(0);
}

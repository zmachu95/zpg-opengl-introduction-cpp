// ModelCore.cpp - Contains definition of ModelCore namespace.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#ifndef GLAD_GL_H_
#include <glad/gl.h>
#endif

#include "ModelCore.h"
#include <shaders/ShaderProgram.h>

#include <drawables/Material.h>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <textures/ITexture.h>
#include <utility>
#include <vector>

/**
 * @brief Number of dimensions in 3D.
 */
constexpr int DIMENSIONS_COUNT = 3;

/**
 * @brief Number of values needed for textures.
 */
constexpr int TEXTURE_DIMS_COUNT = 2;

/**
 * @brief Name of shader uniform variable with material diffuse factors.
 */
static const std::string MATERIAL_DIFFUSE_FACTOR_UNIFORM_VAR =
        "material.diffuseFactors";

/**
 * @brief Name of shader uniform variable with material specular factors.
 */
static const std::string MATERIAL_SPECULAR_FACTOR_UNIFORM_VAR =
        "material.specularFactors";

/**
 * @brief Name of shader uniform variable with material shininess exponent.
 */
static const std::string MATERIAL_SHININESS_EXPONENT_FACTOR_UNIFORM_VAR =
        "material.shininessExponent";

void ModelCore::createVaoAndVerticesVbo(
        const float* verticesData, size_t arrayElementsCount,
        GLuint attributesCount, bool uses2dTextures, GLuint& vao,
        GLuint& verticesVbo, size_t& verticesCount) {
    size_t floatsPerVertex = (size_t)DIMENSIONS_COUNT * attributesCount
                             + uses2dTextures * TEXTURE_DIMS_COUNT;
    if (arrayElementsCount % floatsPerVertex != 0) {
        throw std::invalid_argument(
                "Supplied array is not divisible by "
                + std::to_string(DIMENSIONS_COUNT * attributesCount
                                 + uses2dTextures * TEXTURE_DIMS_COUNT)
                + "!");
    }

    verticesCount = arrayElementsCount / floatsPerVertex;
    glGenBuffers(1, &verticesVbo); // generate the VBO
    glGenVertexArrays(1, &vao);    // generate the VAO

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, verticesVbo);
    glBufferData(GL_ARRAY_BUFFER,
            (GLsizeiptr)(arrayElementsCount * sizeof(float)),
            (const void*)verticesData, GL_STATIC_DRAW);

    glBindVertexArray(0);
}

void ModelCore::addVertexAttributes(
        GLuint vao, GLuint verticesVbo, GLuint attributesCount,
        bool uses2dTextures) {
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, verticesVbo);

    // attributes
    const GLint attributeSize = DIMENSIONS_COUNT;
    const GLsizei stride =
            (GLsizei)((attributesCount * DIMENSIONS_COUNT
                              + uses2dTextures * TEXTURE_DIMS_COUNT)
                      * sizeof(float));
    const int offsetStep = (DIMENSIONS_COUNT * sizeof(float));
    for (GLuint i = 0; i < attributesCount; i++) {
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, attributeSize, GL_FLOAT, GL_FALSE, stride,
                (GLvoid*)((size_t)offsetStep * i));
    }

    // texture mapping
    if (uses2dTextures) {
        glEnableVertexAttribArray(attributesCount);
        glVertexAttribPointer(attributesCount, TEXTURE_DIMS_COUNT, GL_FLOAT,
                GL_FALSE, stride,
                (GLvoid*)((size_t)offsetStep * attributesCount));
    }

    glBindVertexArray(0);
}

void ModelCore::draw(
        ShaderProgram& shaderProgram, const glm::mat4& transformation,
        const std::vector<TexturePtr>& textures, const Material& material,
        std::function<void()> drawCall) {
    shaderProgram.use(transformation, textures);

    // apply textures to their texturing units
    for (const TexturePtr& texture : textures) {
        glActiveTexture(texture->getTexturingUnit());
        glBindTexture(texture->getTextureTarget(), texture->getId());
    }

    // apply material constants
    shaderProgram.setSupplementalUniformVector(
            MATERIAL_DIFFUSE_FACTOR_UNIFORM_VAR, material.diffuseFactors);
    shaderProgram.setSupplementalUniformVector(
            MATERIAL_SPECULAR_FACTOR_UNIFORM_VAR, material.specularFactors);
    shaderProgram.setSupplementalUniformFloatValue(
            MATERIAL_SHININESS_EXPONENT_FACTOR_UNIFORM_VAR,
            material.shininessExponent);

    // make draw call
    drawCall();

    // unbind textures from texturing units
    for (auto it = textures.crbegin(); it != textures.crend(); it++) {
        glActiveTexture((*it)->getTexturingUnit());
        glBindTexture((*it)->getTextureTarget(), 0);
    }

    glUseProgram(0);
}

int ModelCore::getNumberOfDimensions() { return DIMENSIONS_COUNT; }

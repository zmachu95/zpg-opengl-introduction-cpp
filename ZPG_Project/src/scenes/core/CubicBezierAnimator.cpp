// CubicBezierAnimator.cpp - Contains definition of CubicBezierAnimator class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#include "CubicBezierAnimator.h"

#include <glm/geometric.hpp>
#include <glm/glm.hpp>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <transformations/IDynamicTransformation.h>
#include <transformations/ITransformation.h>
#include <vector>

using namespace std::string_literals;

constexpr int CONTROL_POINTS_PER_SEGMENT = 4;

constexpr glm::mat4 CONTROL_POINTS_COEFFICIENTS_MATRIX{
        glm::vec4{-1.0f, 3.0f, -3.0f, 1.0f}, glm::vec4{3.0f, -6.0f, 3.0f, 0.0f},
        glm::vec4{-3.0f, 3.0f, 0.0f, 0.0f}, glm::vec4{1.0f, 0.0f, 0.0f, 0.0f}};

constexpr glm::vec3 WORLD_Y_AXIS{0.0f, 1.0f, 0.0f};

CubicBezierAnimator::CubicBezierAnimator(
        float speedFactor)
    : m_animatedObjects{}, m_controlPoints{}, m_speedFactor{speedFactor},
      m_t{0.0f} {}

void CubicBezierAnimator::setControlPoints(
        const std::vector<TransformationPtr>& controlPoints) {
    if (controlPoints.size() % CONTROL_POINTS_PER_SEGMENT != 0) {
        throw std::invalid_argument{
                "Number of supplied control points is not divisible by "s
                + std::to_string(CONTROL_POINTS_PER_SEGMENT) + "!\n"};
    }
    this->m_controlPoints = controlPoints;
}

void CubicBezierAnimator::setAnimatedObjects(
        std::initializer_list<DynamicPtr> objects) {
    this->m_animatedObjects = std::vector<DynamicPtr>{objects};
}

void CubicBezierAnimator::updateMovement(
        float deltaT) {
    updateCurveParameter(deltaT);
    glm::vec3 newPosition = this->calculatePoint();

    glm::vec3 xLocalAxisVector = this->calculateTangentDirection();
    glm::vec3 zLocalAxisVector =
            glm::normalize(glm::cross(xLocalAxisVector, WORLD_Y_AXIS));

    glm::mat4 newTransformation{glm::vec4{xLocalAxisVector, 0.0f},
            glm::vec4{WORLD_Y_AXIS, 0.0f}, glm::vec4{zLocalAxisVector, 0.0f},
            glm::vec4{newPosition, 1.0f}};

    for (DynamicPtr& animation : this->m_animatedObjects) {
        animation->setTransformation(newTransformation);
    }
}

glm::vec3 CubicBezierAnimator::calculatePoint() {
    int segmentIndex = this->getSegmentIndex();
    float t = this->m_t - segmentIndex;
    glm::vec4 parameterRowVector{t * t * t, t * t, t, 1.0f};

    return this->interpolatePoints(parameterRowVector, segmentIndex);
}

glm::vec3 CubicBezierAnimator::calculateTangentDirection() {
    int segmentIndex = this->getSegmentIndex();
    float t = this->m_t - segmentIndex;
    glm::vec4 parameterRowVector{3.0f * t * t, 2.0f * t, 1.0f, 0.0f};

    return glm::normalize(
            this->interpolatePoints(parameterRowVector, segmentIndex));
}

glm::vec3 CubicBezierAnimator::interpolatePoints(
        const glm::vec4& parameterRowVector, int segmentIndex) {
    glm::vec4 interpolationWeights =
            CONTROL_POINTS_COEFFICIENTS_MATRIX * parameterRowVector;
    glm::vec3 interpolatedPoint{0.0f};
    for (int i = 0; i < CONTROL_POINTS_PER_SEGMENT; i++) {
        int controlPointIndex = CONTROL_POINTS_PER_SEGMENT * segmentIndex + i;

        interpolatedPoint += getLocationFromTransformation(
                                     this->m_controlPoints[controlPointIndex])
                             * interpolationWeights[i];
    }

    return interpolatedPoint;
}

void CubicBezierAnimator::updateCurveParameter(
        float deltaT) {
    int segmentsCount =
            this->m_controlPoints.size() / CONTROL_POINTS_PER_SEGMENT;
    if (segmentsCount == 0) {
        return;
    }

    float newParameterValue = this->m_t + this->m_speedFactor * deltaT;
    this->m_t = newParameterValue
                - (newParameterValue > segmentsCount ? segmentsCount : 0);
}

glm::vec3 CubicBezierAnimator::getLocationFromTransformation(
        TransformationPtr& transformation) {
    glm::mat4 transformationMatrix = transformation->getMatrix();
    return glm::vec3{transformationMatrix[3]};
}

int CubicBezierAnimator::getSegmentIndex() const {
    float parameterRange = 1.0f;
    int segmentIndex = 0;

    while (segmentIndex < this->m_t) {
        if (segmentIndex + parameterRange >= this->m_t) {
            break;
        }

        segmentIndex += 1;
    }

    return (segmentIndex <= this->m_t ? segmentIndex : 0);
}

int CubicBezierAnimator::getControlPointsPerSegmentCount() {
    return CONTROL_POINTS_PER_SEGMENT;
}

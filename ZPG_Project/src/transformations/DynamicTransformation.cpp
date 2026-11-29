// DynamicTransformation.cpp - Contains definition of DynamicTransformation
// class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#include "DynamicTransformation.h"
#include "TransformationChangePublisher.h"
#include <glm/ext/matrix_float4x4.hpp>

DynamicTransformation::DynamicTransformation()
    : m_matrix{1.0f}, m_publisher{} {}

const glm::mat4& DynamicTransformation::getMatrix() { return this->m_matrix; }

void DynamicTransformation::setTransformation(
        const glm::mat4& transformation) {
    this->m_matrix = transformation;
    this->notifyListeners();
}

void DynamicTransformation::registerTransformationChangeListener(
        const TransformationChangeListenerPtr& listener) {
    this->m_publisher.registerTransformationChangeListener(listener);
}

void DynamicTransformation::notifyListeners() {
    this->m_publisher.notifyListeners();
}

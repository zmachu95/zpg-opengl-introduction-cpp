// DynamicTransformation.h - Contains declaration of DynamicTransformation
// class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include "ITransformationChangeListenable.h"
#include "TransformationChangePublisher.h"
#include <glm/mat4x4.hpp>
#include <transformations/IDynamicTransformation.h>

/**
 * @brief Allows setting of arbitrary transformation at runtime.
 */
class DynamicTransformation : public IDynamicTransformation,
                              public ITransformationChangeListenable {
  public:
    /**
     * @brief Standard DynamicTransformation constructor.
     */
    DynamicTransformation();

    ~DynamicTransformation() override = default;

    /**
     * @brief Gets the transformation matrix.
     * @return The transformation matrix.
     */
    const glm::mat4& getMatrix() override;

    /**
     * @brief Registers listener for transformation change event.
     * @param listener Listener to register.
     */
    void registerTransformationChangeListener(
            const TransformationChangeListenerPtr& listener) override;

    /**
     * @brief Sets the transformation matrix.
     * @param transformation The transformation matrix to set.
     */
    void setTransformation(const glm::mat4& transformation) override;

  private:
    glm::mat4 m_matrix;
    TransformationChangePublisher m_publisher;

    /**
     * @brief Notifies all listeners that the transformation matrix changed.
     */
    void notifyListeners();
};

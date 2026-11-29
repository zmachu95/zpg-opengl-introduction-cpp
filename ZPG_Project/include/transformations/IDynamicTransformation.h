// IDynamicTransformation.h - Contains declaration of IDynamicTransformation
// interface.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include <glm/fwd.hpp>
#include <transformations/ITransformation.h>

/**
 * @brief Interface for dynamic transformations - allows setting of arbitrary
 * transformation matrix.
 */
class IDynamicTransformation : public ITransformation {
  public:
    ~IDynamicTransformation() override = default;

    /**
     * @brief Sets the transformation matrix.
     * @param transformation The transformation matrix to set.
     */
    virtual void setTransformation(const glm::mat4& transformation) = 0;
};

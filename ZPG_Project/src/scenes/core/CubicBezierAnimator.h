// CubicBezierAnimator.h - Contains declaration of CubicBezierAnimator class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include <glm/fwd.hpp>
#include <glm/vec3.hpp>
#include <initializer_list>
#include <memory>
#include <vector>

class IDynamicTransformation;
class ITransformation;

using DynamicPtr = std::shared_ptr<IDynamicTransformation>;
using TransformationPtr = std::shared_ptr<ITransformation>;

/**
 * @brief Provides animation over Bezier cubic segments.
 */
class CubicBezierAnimator {
  public:
    /**
     * @brief CubicBezierAnimator standard constructor.
     * @param speedFactor The animation speed factor.
     */
    CubicBezierAnimator(float speedFactor);

    /*
     *
     */

    /**
     * @brief Gets the number of control points needed for a single segment.
     * @return The number of control points needed for a single segment.
     */
    static int getControlPointsPerSegmentCount();

    /*
     *
     */

    /**
     * @brief Sets the segments control points.
     * @param controlPoints Vector with control points represented as
     * transformations.
     * @throw std::invalid_argument - Thrown if the number of control points is
     * not a multiple of getControlPointsPerSegmentCount().
     */
    void setControlPoints(const std::vector<TransformationPtr>& controlPoints);

    /**
     * @brief Sets the objects to animate.
     * @param objects The objects represented as dynamic transformations.
     */
    void setAnimatedObjects(std::initializer_list<DynamicPtr> objects);

    /**
     * @brief Updates the animated movement.
     * @param deltaT Time difference since last drawn frame.
     */
    void updateMovement(float deltaT);

  private:
    std::vector<TransformationPtr> m_controlPoints;
    std::vector<DynamicPtr> m_animatedObjects;
    float m_t;
    float m_speedFactor;

    /**
     * @brief Calculates point on the Bezier curve for current parameter value.
     * @return Coordinates of calculated point.
     */
    glm::vec3 calculatePoint();

    /**
     * @brief Calculates tangent direction for current parameter value.
     * @return 3D vector with normalized tangent direction.
     */
    glm::vec3 calculateTangentDirection();

    /**
     * @brief Updates the parameter value.
     * @param deltaT Time difference since last drawn frame.
     */
    void updateCurveParameter(float deltaT);

    /**
     * @brief Calculates the curve segment index based on current parameter
     * value.
     * @return Curve segment index.
     */
    int getSegmentIndex() const;

    /**
     * @brief Performs interpolation of control points.
     * @param parameterRowVector Row vector with various powers of parameter
     * values.
     * @param segmentIndex Index of current curve segment.
     * @return Coordinates of interpolated point.
     */
    glm::vec3 interpolatePoints(
            const glm::vec4& parameterRowVector, int segmentIndex);

    /**
     * @brief Obtains location from transformation matrix.
     * @param transformation The transformation matrix.
     * @return 3D vector with location.
     */
    static glm::vec3 getLocationFromTransformation(
            TransformationPtr& transformation);
};

// BezierTestScene.h - Contains declaration of BezierTestScene class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#pragma once

#include "core/AbstractSceneTemplate.h"
#include "core/CubicBezierAnimator.h"
#include <vector>

/**
 * @brief Scene for demonstrating movement along Bezier curves.
 */
class BezierTestScene : public AbstractSceneTemplate {
  public:
    /**
     * @brief BezierTestScene standard constructor.
     * @param windowWidth Application window width in [px].
     * @param windowHeight Application window height in [px].
     */
    BezierTestScene(int windowWidth, int windowHeight);

    ~BezierTestScene() override = default;

  protected:
    /**
     * @brief Updates the scene contents.
     * @param deltaT Time elapsed since the last drawn frame.
     */
    void updateSceneContents(float deltaT) override;

  private:
    CubicBezierAnimator m_animator;

    /**
     * @brief Creates camera in the scene.
     * @param windowWidth Application window width in [px].
     * @param windowHeight Application window height in [px].
     * @return Pointer to camera object.
     */
    static CameraPtr createCamera(int windowWidth, int windowHeight);

    /**
     * @brief Checks whether control point with given index is the first or the
     * last.
     * @param index The index.
     * @return true if the control is either first or last, otherwise returns
     * false.
     */
    static bool isFirstOrLastControlPoint(int index);

    /**
     * @brief Generates positions for instanced trees.
     * @return Vector with position floats.
     */
    static std::vector<float> generateTreePositions();
};

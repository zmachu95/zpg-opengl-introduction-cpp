// BezierTestScene.cpp - Contains definition of BezierTestScene class.
//
// Coded by Zdenek Machu (MAC0690), November 2026

#include "BezierTestScene.h"

#include <cameras/CameraCommonSettings.h>
#include <cameras/PerspectiveCamera.h>
#include <drawables/DrawableObject.h>
#include <drawables/DrawableObjectFactory.h>
#include <memory>
#include <resources/models/bezier/track_curve.h>
#include <resources/models/tree.h>
#include <shaders/ShaderProgram.h>
#include <src/scenes/AbstractSceneTemplate.h>
#include <textures/ITexture.h>
#include <textures/TextureFactory.h>
#include <transformations/IDynamicTransformation.h>
#include <transformations/IGroupedTransformation.h>
#include <transformations/IRotation.h>
#include <transformations/IScale.h>
#include <transformations/ITranslation.h>
#include <vector>

BezierTestScene::BezierTestScene(
        int windowWidth, int windowHeight)
    : AbstractSceneTemplate{
              BezierTestScene::createCamera(windowWidth, windowHeight)},
      m_animator{0.5f} {
    ShaderProgram& objectsShaderProgram = this->addShaderProgramFromShaderFiles(
            "_templates\\basic.vert", "_templates\\lighting.frag", false);
    ShaderProgram& boundaryPointsProgram =
            this->addShaderProgramFromShaderFiles(
                    "bezier_test_scene\\boundary_point.vert",
                    "_templates\\lighting.frag", false);
    ShaderProgram& middlePointsProgram = this->addShaderProgramFromShaderFiles(
            "bezier_test_scene\\middle_point.vert", "_templates\\lighting.frag",
            false);

    DrawableObject& trackPlain = this->addDrawableObjectFromKnownModel(
            false, false, KnownModels::BEZIER_PLAIN, objectsShaderProgram);
    trackPlain.addTexture(TextureFactory::create2dTextureFromFile(
            "bezier\\need_for_zpg.png", TexturingUnit::UNIT0));

    DrawableObject& car = this->addDrawableObjectFromKnownModel(
            true, false, KnownModels::BEZIER_CAR, objectsShaderProgram);
    car.addTexture(TextureFactory::create2dTextureFromFile(
            "bezier\\car.png", TexturingUnit::UNIT0));
    DynamicPtr carTransformation = car.getTransformation()->addNewDynamic();

    // add spheres as Bezier curves control points
    std::vector<TransformationPtr> controlPointTransformations{};
    for (const auto& controlPointsSet : trackSegments) {
        for (int controlPointIdx = 0; controlPointIdx < controlPointsSet.size();
                controlPointIdx++) {
            DrawableObject& controlPoint =
                    this->addDrawableObjectFromKnownModel(true, false,
                            KnownModels::SPHERE,
                            (isFirstOrLastControlPoint(controlPointIdx)
                                            ? boundaryPointsProgram
                                            : middlePointsProgram));
            TranslationPtr translation =
                    controlPoint.getTransformation()->addNewTranslation();
            translation->translateTo(controlPointsSet[controlPointIdx].x,
                    controlPointsSet[controlPointIdx].y,
                    controlPointsSet[controlPointIdx].z);

            ScalePtr scale = controlPoint.getTransformation()->addNewScale();
            scale->setScaleTo(0.5f, 0.5f, 0.5f);

            controlPointTransformations.push_back(
                    controlPoint.getTransformation());
        }
    }

    this->m_animator.setControlPoints(controlPointTransformations);
    this->m_animator.setAnimatedObjects({carTransformation});

    ShaderProgram& instancedModelsShaderProgram =
            this->addShaderProgramFromShaderFiles(
                    "bezier_test_scene\\instanced_trees.vert",
                    "_templates\\lighting.frag", false);

    std::vector<float> treePositions = generateTreePositions();
    DrawableObject& instancedTree =
            this->addInstancedDrawableObjectFromKnownModel(true,
                    KnownModels::TREE, treePositions.data(),
                    treePositions.size(), instancedModelsShaderProgram);
}

void BezierTestScene::updateSceneContents(
        const float deltaT) {
    this->m_animator.updateMovement(deltaT);
}

CameraPtr BezierTestScene::createCamera(
        int windowWidth, int windowHeight) {
    return std::make_unique<PerspectiveCamera>(
            std::make_shared<CameraCommonSettings>(true, false, 4.0f, 10.0f),
            (float)windowWidth / windowHeight, glm::vec3{0.0f, 30.f, 100.0f},
            glm::vec3{0.0f, -0.5f, -0.5f}, 60.f, 0.1f, 500.0f);
}

bool BezierTestScene::isFirstOrLastControlPoint(
        int index) {
    int requiredControlPointsCount =
            CubicBezierAnimator::getControlPointsPerSegmentCount();
    int indexMod = index % requiredControlPointsCount;

    return indexMod == 0 || indexMod == (requiredControlPointsCount - 1);
}

std::vector<float> BezierTestScene::generateTreePositions() {
    std::vector<float> positions{};

    for (int x = -150; x < -70; x += 10) {
        for (int z = -150; z < 150; z += 10) {
            positions.push_back((float)x);
            positions.push_back(0.0f);
            positions.push_back((float)z);
        }
    }

    for (int x = 100; x < 150; x += 10) {
        for (int z = -150; z < 150; z += 10) {
            positions.push_back((float)x);
            positions.push_back(0.0f);
            positions.push_back((float)z);
        }
    }

    for (int x = -70; x < 100; x += 10) {
        for (int z = -150; z < -90; z += 10) {
            positions.push_back((float)x);
            positions.push_back(0.0f);
            positions.push_back((float)z);
        }
    }

    for (int x = -70; x < 100; x += 10) {
        for (int z = 90; z < 150; z += 10) {
            positions.push_back((float)x);
            positions.push_back(0.0f);
            positions.push_back((float)z);
        }
    }

    return positions;
}

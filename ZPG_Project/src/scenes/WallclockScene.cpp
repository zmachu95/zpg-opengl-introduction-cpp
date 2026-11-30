// WallclockScene.cpp - Contains definition of TriangleScene class.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#include "WallclockScene.h"
#include "core/AbstractSceneTemplate.h"

#include <cameras/PerspectiveCamera.h>
#include <drawables/DrawableObject.h>
#include <drawables/DrawableObjectFactory.h>
#include <memory>
#include <others/WallclockUtils.h>
#include <shaders/ShaderProgram.h>

WallclockScene::WallclockScene(
        int windowWidth, int windowHeight)
    : AbstractSceneTemplate{std::unique_ptr<PerspectiveCamera>{},
              std::unique_ptr<DrawableObject>{}} {
    this->m_shaderProgram = &this->addShaderProgramFromShaderFiles(
            "wallclock_scene\\clock.vert", "_templates\\basic.frag", false);
    DrawableObject& clock = this->addDrawableObjectFromKnownModel(
            false, false, KnownModels::CLOCK, *this->m_shaderProgram);
}

void WallclockScene::updateSceneContents(
        float deltaT) {
    Wallclock::updateClock(*this->m_shaderProgram);
}

// DrawableObjectFactory.cpp - Contains definition of DrawableObjectFactory
// class.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#include "InstancedModel.h"
#include "Model.h"
#include <drawables/DrawableObject.h>
#include <drawables/DrawableObjectFactory.h>
#include <memory>
#include <stdexcept>
#include <string>

#include <resources/models/bezier/bezier_plain.h>
#include <resources/models/bezier/car.h>
#include <resources/models/bushes.h>
#include <resources/models/clock.h>
#include <resources/models/earth.h>
#include <resources/models/eb408/case.h>
#include <resources/models/eb408/chair.h>
#include <resources/models/eb408/door.h>
#include <resources/models/eb408/doorFrame.h>
#include <resources/models/eb408/eb408.h>
#include <resources/models/eb408/monitor.h>
#include <resources/models/eb408/table.h>
#include <resources/models/eb408/whiteboard.h>
#include <resources/models/fiona.h>
#include <resources/models/gift.h>
#include <resources/models/mac0690.h>
#include <resources/models/moon.h>
#include <resources/models/plain.h>
#include <resources/models/satellite.h>
#include <resources/models/shrek.h>
#include <resources/models/sphere.h>
#include <resources/models/sun.h>
#include <resources/models/suzi_flat.h>
#include <resources/models/suzi_smooth.h>
#include <resources/models/toilet.h>
#include <resources/models/tree.h>
#include <resources/models/triangle.h>

using namespace std::string_literals;

DrawableObjectFactory DrawableObjectFactory::s_instance{};

DrawableObjectPtr DrawableObjectFactory::createDrawableObjectFromVerticesData(
        Byte id, int pointLightIndex, const float* verticesData,
        size_t arrayElementsCount, unsigned int attributesCount,
        bool uses2dTextures) {
    if (ModelPtr cachedModel = s_instance.m_modelsCache[verticesData].lock()) {
        return std::make_unique<DrawableObject>(
                cachedModel, id, pointLightIndex);
    }

    ModelPtr model = std::make_shared<Model>(Model::fromVerticesData(
            verticesData, arrayElementsCount, attributesCount, uses2dTextures));

    s_instance.m_modelsCache[verticesData] = model;
    return std::make_unique<DrawableObject>(model, id, pointLightIndex);
}

DrawableObjectPtr
DrawableObjectFactory::createInstancedDrawableObjectFromVerticesData(
        Byte id, const float* verticesData, size_t arrayElementsCount,
        unsigned int attributesCount, bool uses2dTextures,
        const float* positions, size_t positionElementsCount) {
    InstancedModelPtr instancedModel =
            std::make_shared<InstancedModel>(InstancedModel::fromVerticesData(
                    verticesData, arrayElementsCount, attributesCount,
                    uses2dTextures, positions, positionElementsCount));

    return std::make_unique<DrawableObject>(instancedModel, id);
}

DrawableObjectPtr DrawableObjectFactory::createKnownModel(
        Byte id, int pointLightIndex, KnownModels modelType) {
    switch (modelType) {
        case KnownModels::NONE:
            return std::make_unique<DrawableObject>(
                    std::shared_ptr<Model>{}, id, pointLightIndex);
        case KnownModels::BUSH:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, bushes,
                    sizeof(bushes) / sizeof(bushes[0]), 2, false);
        case KnownModels::CLOCK:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, clockModel,
                    sizeof(clockModel) / sizeof(clockModel[0]), 3, false);
        case KnownModels::EARTH:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, earth,
                    sizeof(earth) / sizeof(earth[0]), 3, false);
        case KnownModels::FIONA:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, fiona,
                    sizeof(fiona) / sizeof(fiona[0]), 2, true);
        case KnownModels::GIFT:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, gift, sizeof(gift) / sizeof(gift[0]),
                    2, false);
        case KnownModels::LOGIN:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, mac0690,
                    sizeof(mac0690) / sizeof(mac0690[0]), 2, false);
        case KnownModels::MOON:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, moon, sizeof(moon) / sizeof(moon[0]),
                    3, false);
        case KnownModels::PLAIN:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, plain,
                    sizeof(plain) / sizeof(plain[0]), 2, false);
        case KnownModels::SATELLITE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, satellite,
                    sizeof(satellite) / sizeof(satellite[0]), 2, false);
        case KnownModels::SHREK:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, shrek,
                    sizeof(shrek) / sizeof(shrek[0]), 2, true);
        case KnownModels::SPHERE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, sphere,
                    sizeof(sphere) / sizeof(sphere[0]), 2, false);
        case KnownModels::SUN:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, sun, sizeof(sun) / sizeof(sun[0]), 3,
                    false);
        case KnownModels::SUZI_FLAT:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, suziFlat,
                    sizeof(suziFlat) / sizeof(suziFlat[0]), 2, false);
        case KnownModels::SUZI_SMOOTH:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, suziSmooth,
                    sizeof(suziSmooth) / sizeof(suziSmooth[0]), 2, false);
        case KnownModels::TOILET:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, toilet,
                    sizeof(toilet) / sizeof(toilet[0]), 2, true);
        case KnownModels::TREE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, tree, sizeof(tree) / sizeof(tree[0]),
                    2, false);
        case KnownModels::TRIANGLE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, triangle,
                    sizeof(triangle) / sizeof(triangle[0]), 2, false);
        case KnownModels::EB408:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, eb408,
                    sizeof(eb408) / sizeof(eb408[0]), 2, true);
        case KnownModels::EB408_CASE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, computerCase,
                    sizeof(computerCase) / sizeof(computerCase[0]), 2, true);
        case KnownModels::EB408_CHAIR:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, chair,
                    sizeof(chair) / sizeof(chair[0]), 2, true);
        case KnownModels::EB408_DOOR:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, door, sizeof(door) / sizeof(door[0]),
                    2, true);
        case KnownModels::EB408_DOOR_FRAME:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, doorFrame,
                    sizeof(doorFrame) / sizeof(doorFrame[0]), 2, true);
        case KnownModels::EB408_MONITOR:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, monitor,
                    sizeof(monitor) / sizeof(monitor[0]), 2, true);
        case KnownModels::EB408_TABLE:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, table,
                    sizeof(table) / sizeof(table[0]), 2, true);
        case KnownModels::EB408_WHITEBOARD:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, whiteboard,
                    sizeof(whiteboard) / sizeof(whiteboard[0]), 2, true);
        case KnownModels::BEZIER_PLAIN:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, bezier_plain,
                    sizeof(bezier_plain) / sizeof(bezier_plain[0]), 2, true);
        case KnownModels::BEZIER_CAR:
            return DrawableObjectFactory::createDrawableObjectFromVerticesData(
                    id, pointLightIndex, car, sizeof(car) / sizeof(car[0]), 2,
                    true);
        default:
            throw std::invalid_argument("Option "s
                                        + std::to_string((int)modelType)
                                        + " is not implemented!");
    }
}

DrawableObjectPtr DrawableObjectFactory::createInstancedKnownModel(
        Byte id, KnownModels modelType, const float* positions,
        size_t positionElementsCount) {
    switch (modelType) {
        case KnownModels::NONE:
            return std::make_unique<DrawableObject>(
                    std::shared_ptr<InstancedModel>{}, id);
        case KnownModels::BUSH:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, bushes,
                            sizeof(bushes) / sizeof(bushes[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::CLOCK:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id,
                            clockModel,
                            sizeof(clockModel) / sizeof(clockModel[0]), 3,
                            false, positions, positionElementsCount);
        case KnownModels::EARTH:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, earth,
                            sizeof(earth) / sizeof(earth[0]), 3, false,
                            positions, positionElementsCount);
        case KnownModels::FIONA:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, fiona,
                            sizeof(fiona) / sizeof(fiona[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::GIFT:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, gift,
                            sizeof(gift) / sizeof(gift[0]), 2, false, positions,
                            positionElementsCount);
        case KnownModels::LOGIN:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, mac0690,
                            sizeof(mac0690) / sizeof(mac0690[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::MOON:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, moon,
                            sizeof(moon) / sizeof(moon[0]), 3, false, positions,
                            positionElementsCount);
        case KnownModels::PLAIN:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, plain,
                            sizeof(plain) / sizeof(plain[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::SATELLITE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, satellite,
                            sizeof(satellite) / sizeof(satellite[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::SHREK:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, shrek,
                            sizeof(shrek) / sizeof(shrek[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::SPHERE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, sphere,
                            sizeof(sphere) / sizeof(sphere[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::SUN:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, sun,
                            sizeof(sun) / sizeof(sun[0]), 3, false, positions,
                            positionElementsCount);
        case KnownModels::SUZI_FLAT:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, suziFlat,
                            sizeof(suziFlat) / sizeof(suziFlat[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::SUZI_SMOOTH:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id,
                            suziSmooth,
                            sizeof(suziSmooth) / sizeof(suziSmooth[0]), 2,
                            false, positions, positionElementsCount);
        case KnownModels::TOILET:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, toilet,
                            sizeof(toilet) / sizeof(toilet[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::TREE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, tree,
                            sizeof(tree) / sizeof(tree[0]), 2, false, positions,
                            positionElementsCount);
        case KnownModels::TRIANGLE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, triangle,
                            sizeof(triangle) / sizeof(triangle[0]), 2, false,
                            positions, positionElementsCount);
        case KnownModels::EB408:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, eb408,
                            sizeof(eb408) / sizeof(eb408[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::EB408_CASE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id,
                            computerCase,
                            sizeof(computerCase) / sizeof(computerCase[0]), 2,
                            true, positions, positionElementsCount);
        case KnownModels::EB408_CHAIR:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, chair,
                            sizeof(chair) / sizeof(chair[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::EB408_DOOR:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, door,
                            sizeof(door) / sizeof(door[0]), 2, true, positions,
                            positionElementsCount);
        case KnownModels::EB408_DOOR_FRAME:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, doorFrame,
                            sizeof(doorFrame) / sizeof(doorFrame[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::EB408_MONITOR:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, monitor,
                            sizeof(monitor) / sizeof(monitor[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::EB408_TABLE:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, table,
                            sizeof(table) / sizeof(table[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::EB408_WHITEBOARD:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id,
                            whiteboard,
                            sizeof(whiteboard) / sizeof(whiteboard[0]), 2, true,
                            positions, positionElementsCount);
        case KnownModels::BEZIER_PLAIN:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id,
                            bezier_plain,
                            sizeof(bezier_plain) / sizeof(bezier_plain[0]), 2,
                            true, positions, positionElementsCount);
        case KnownModels::BEZIER_CAR:
            return DrawableObjectFactory::
                    createInstancedDrawableObjectFromVerticesData(id, car,
                            sizeof(car) / sizeof(car[0]), 2, true, positions,
                            positionElementsCount);
        default:
            throw std::invalid_argument("Option "s
                                        + std::to_string((int)modelType)
                                        + " is not implemented!");
    }
}

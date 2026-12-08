/**
 * @file ModelFactory.h
 * @author Student (login: ZHA0067)
 * @brief Factory for creating scene and prop 3D models.
 */
#pragma once

#include <cstddef>
#include <vector>
#include "Model.h"

class ModelFactory {
public:
    enum Index : std::size_t {
        Triangle,
        Sphere,
        Plain,
        Tree,
        Bush,
        Gift,
        Watermark,
        Sun,
        Earth,
        Moon,
        Clock,
        Rocket,
        ShrekGround,
        Shrek,
        Fiona,
        Skybox,
        Classroom,
        DoorFrame,
        Door,
        Whiteboard,
        Table,
        OrangeChair,
        Count
    };

    static std::vector<Model*> createDefaultModels();
};

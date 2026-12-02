#pragma once

#include "Mesh.h"

class PrimitiveFactory 
{
public:
    static Mesh CreateCube(
        float width = 1.0f,
        float height = 1.0f,
        float depth = 1.0f
    );

    static Mesh CreatePyramid(
        float width = 1.0f,
        float height = 1.0f
    );

    static Mesh CreateOctahedron(
        float radius = 1.0f
    );

    static Mesh CreateSphere(
        float radius = 1.0f,
        uint32_t sectors = 32,
        uint32_t stacks = 16
    );

    static Mesh CreateCylinder(
        float radius = 1.0f,
        float height = 2.0f,
        uint32_t sectors = 32
    );

    static Mesh CreateCone(
        float radius = 1.0f,
        float height = 2.0f,
        uint32_t sectors = 32
    );

    static Mesh CreateTorus(
        float major_radius = 1.0f,
        float minor_radius = 0.3f,
        uint32_t sectors = 32,
        uint32_t stacks = 16
    );

    static Mesh CreatePlane(
        float width = 1.0f,
        float depth = 1.0f,
        uint32_t subdivisions_x = 1,
        uint32_t subdivisions_z = 1
    );
};

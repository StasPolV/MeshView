#pragma once

#include "Mesh.h"

class PrimitiveFactory 
{
public:
	static Mesh CreateCube();
	static Mesh CreatePyramid();
	static Mesh CreateOctahedron();
};

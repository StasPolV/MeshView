#pragma once

#include "Scene.h"

class TextureManager;

class SceneBuilder 
{
public:
	static void BuildDefaultScene(Scene& scene, TextureManager& texture_manager);
};

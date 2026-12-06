#pragma once

#include "Scene.h"

#include <string>

class TextureManager;

class SceneBuilder 
{
public:
	static void BuildDefaultScene(Scene& scene, TextureManager& texture_manager);
	static void ImportModelOnScene(Scene& scene, const std::string& model_path, TextureManager& texture_manager);
	static void AddPrimitiveOnScene(Scene& scene, const std::string& prim_type, TextureManager& texture_manager);
	static void AddLightOnScene(Scene& scene, const std::string& light_type);
};

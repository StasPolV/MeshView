#pragma once

#include "SceneObject.h"
#include "lights/DirLight.h"
#include "lights/PointLight.h"
#include "lights/SpotLight.h"
#include "lights/Light.h"

#include <vector>
#include <cstdlib>

class Scene 
{
public:
	void AddObject(SceneObject object);
	void DeleteObject(uint32_t id);

	void AddPointLight(const PointLight& light);
	void AddSpotLight(const SpotLight& light);

	// TODO: Make the light a scene object as well
	void DeletePointLight(std::size_t index);
	void DeleteSpotLight(std::size_t index);

	void SetDirLight(const DirLight& light);
private:
	uint32_t m_next_id = 1;

	std::vector<SceneObject> m_scene_objects;

	DirLight m_dir_light;
	std::vector<PointLight> m_point_lights;
	std::vector<SpotLight> m_spot_lights;
};

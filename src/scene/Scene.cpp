#include "Scene.h"

#include <algorithm>

void Scene::AddObject(SceneObject object) 
{
	uint32_t id = m_next_id++;

	object.SetId(id);

	m_scene_objects.push_back(std::move(object));
}

void Scene::DeleteObject(uint32_t id) 
{
	std::erase_if(m_scene_objects, [id](const SceneObject& obj) {
		return obj.Id() == id; });
}

void Scene::AddPointLight(const PointLight& light) 
{
	m_point_lights.push_back(light);
}

void Scene::AddSpotLight(const SpotLight& light) 
{
	m_spot_lights.push_back(light);
}

void Scene::DeletePointLight(std::size_t index) 
{
	if (index >= m_point_lights.size())
		return;

	m_point_lights.erase(m_point_lights.begin() + index);
}

void Scene::DeleteSpotLight(std::size_t index)
{
	if (index >= m_spot_lights.size())
		return;

	m_spot_lights.erase(m_spot_lights.begin() + index);
}

void Scene::SetDirLight(const DirLight& light) 
{
	m_dir_light = light;
}

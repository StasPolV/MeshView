#include "Scene.h"

#include <algorithm>

Scene::Scene(QObject* parent)
	: QObject(parent)
{

}

void Scene::GenerateUniqueName(SceneObject& obj) 
{
	std::string base_name = static_cast<std::string>(obj.GetName());
	std::string new_name = base_name;

	uint32_t counter = 1;
	while (m_object_names.contains(new_name)) 
	{
		if (counter > 1) 
		{
			new_name[new_name.size() - 1] = std::to_string(counter++)[0];
		}
		else 
		{
			new_name = new_name + "_" + std::to_string(counter++);
		}
	}

	obj.SetName(new_name);
	m_object_names.insert(new_name);
}

void Scene::AddObject(SceneObject object) 
{
	uint32_t id = m_next_id++;

	object.SetId(id);

	GenerateUniqueName(object);

	m_scene_objects.push_back(std::move(object));

	emit ObjectAdded(m_scene_objects.back());
}

void Scene::DeleteObject(uint32_t id)
{
	auto count = std::erase_if(m_scene_objects, [this, id](const SceneObject& obj) {
		bool success = (obj.Id() == id);
		if (success) 
		{
			m_object_names.erase(static_cast<std::string>(obj.GetName()));
		}
		return success; });

	if (count > 0) 
	{
		emit ObjectDeleted(id);
	}
}

void Scene::DeleteObjects(const std::vector<uint32_t>& ids) 
{
	if (ids.empty()) 
	{
		return;
	}

	std::vector<uint32_t> deleted_ids;

	std::erase_if(m_scene_objects,
		[this, &ids, &deleted_ids](const SceneObject& obj)
		{
			if (std::find(ids.begin(), ids.end(), obj.Id()) != ids.end())
			{
				m_object_names.erase(static_cast<std::string>(obj.GetName()));
				deleted_ids.push_back(obj.Id());
				return true;
			}

			return false;
		});

	if (!deleted_ids.empty()) 
	{
		emit ObjectsDeleted(deleted_ids);
	}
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

void Scene::SetLightMesh(std::unique_ptr<Mesh> mesh)
{
	m_light_mesh = std::move(mesh);
}

const Mesh* Scene::GetLightMesh() const
{
	return m_light_mesh.get();
}

const std::vector<SceneObject>& Scene::GetObjects() const 
{
	return m_scene_objects;
}

const std::vector<PointLight>& Scene::GetPointLights() const 
{
	return m_point_lights;
}

const std::vector<SpotLight>& Scene::GetSpotLights() const 
{
	return m_spot_lights;
}

const DirLight& Scene::GetDirLight() const 
{
	return m_dir_light;
}

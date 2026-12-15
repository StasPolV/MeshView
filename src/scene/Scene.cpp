#include "Scene.h"

#include <algorithm>
#include <format>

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
		new_name = std::format("{}_{}", base_name, counter++);
	}

	obj.SetName(new_name);
	m_object_names.insert(new_name);
}

void Scene::AddObject(std::unique_ptr<SceneObject> object) 
{
	if (!object) 
	{
		return;
	}

	uint32_t id = m_next_id++;

	object->SetId(id);

	GenerateUniqueName(*object);

	m_scene_objects.push_back(std::move(object));

	emit ObjectAdded(*m_scene_objects.back());
}

void Scene::DeleteObject(uint32_t id)
{
	auto count = std::erase_if(m_scene_objects, [this, id](const auto& obj) {
		bool success = (obj->Id() == id);
		if (success) 
		{
			m_object_names.erase(static_cast<std::string>(obj->GetName()));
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
		[this, &ids, &deleted_ids](const auto& obj)
		{
			if (std::find(ids.begin(), ids.end(), obj->Id()) != ids.end())
			{
				m_object_names.erase(static_cast<std::string>(obj->GetName()));
				deleted_ids.push_back(obj->Id());
				return true;
			}

			return false;
		});

	if (!deleted_ids.empty()) 
	{
		emit ObjectsDeleted(deleted_ids);
	}
}

const std::vector<std::unique_ptr<SceneObject>>& Scene::GetObjects() const 
{
	return m_scene_objects;
}

SceneObject* Scene::GetObjectById(uint32_t id)
{
	auto it = std::find_if(m_scene_objects.begin(), m_scene_objects.end(), [id](const auto& obj)
		{
			return obj->Id() == id;
		});

	return it != m_scene_objects.end() ? it->get() : nullptr;
}

const SceneObject* Scene::GetObjectById(uint32_t id) const
{
	auto it = std::find_if(m_scene_objects.begin(), m_scene_objects.end(), [id](const auto& obj)
		{
			return obj->Id() == id;
		});

	return it != m_scene_objects.end() ? it->get() : nullptr;
}

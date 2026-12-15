#pragma once

#include "SceneObject.h"
#include "lights/DirLight.h"
#include "lights/PointLight.h"
#include "lights/SpotLight.h"
#include "lights/Light.h"

#include <QObject>
#include <vector>
#include <cstdlib>
#include <unordered_set>

class Scene : public QObject
{
	Q_OBJECT
signals:
	void ObjectAdded(const SceneObject& obj);
	void ObjectDeleted(uint32_t id);
	void ObjectsDeleted(const std::vector<uint32_t>& ids);

public:
	Scene(QObject* parent = nullptr);

	void AddObject(std::unique_ptr<SceneObject> object);
	void DeleteObject(uint32_t id);
	void DeleteObjects(const std::vector<uint32_t>& ids);

	const std::vector<std::unique_ptr<SceneObject>>& GetObjects() const;
	const SceneObject* GetObjectById(uint32_t id) const;
	SceneObject* GetObjectById(uint32_t id);

private:
	void GenerateUniqueName(SceneObject& obj);

	uint32_t m_next_id = 1;

	std::vector<std::unique_ptr<SceneObject>> m_scene_objects;
	std::unordered_set<std::string> m_object_names;
};

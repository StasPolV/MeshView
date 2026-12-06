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

	void AddObject(SceneObject object);
	void DeleteObject(uint32_t id);
	void DeleteObjects(const std::vector<uint32_t>& ids);

	void AddPointLight(const PointLight& light);
	void AddSpotLight(const SpotLight& light);

	// TODO: Make the light a scene object as well
	void DeletePointLight(std::size_t index);
	void DeleteSpotLight(std::size_t index);

	void SetDirLight(const DirLight& light);

	void SetLightMesh(std::unique_ptr<Mesh> mesh);
	const Mesh* GetLightMesh() const;

	const std::vector<SceneObject>& GetObjects() const;
	const std::vector<PointLight>& GetPointLights() const;
	const std::vector<SpotLight>& GetSpotLights() const;
	const DirLight& GetDirLight() const;

private:
	void GenerateUniqueName(SceneObject& obj);

	uint32_t m_next_id = 1;

	std::vector<SceneObject> m_scene_objects;
	std::unordered_set<std::string> m_object_names;

	DirLight m_dir_light;
	std::vector<PointLight> m_point_lights;
	std::vector<SpotLight> m_spot_lights;

	std::unique_ptr<Mesh> m_light_mesh;
};

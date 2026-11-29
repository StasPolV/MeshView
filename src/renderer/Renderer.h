#pragma once

#include <glad/glad.h>
#include "Shader.h"
#include "Texture.h"
#include "../scene/Model.h"
#include "../scene/Mesh.h"
#include "../scene/lights/Light.h"
#include "../scene/lights/DirLight.h"
#include "../scene/lights/SpotLight.h"
#include "../scene/lights/PointLight.h"
#include "../scene/Material.h"
#include "../scene/Scene.h"

#include <memory>
#include <vector>

class Camera;

class Renderer 
{
public:
	void Initialize();
	void Render(const Scene* scene, const Camera* camera, float aspect_ratio);
	void Shutdown();

private:
	void BindMaterial(const Material& material);

	std::unique_ptr<Shader> m_model_shader;
	std::unique_ptr<Shader> m_light_shader;
};

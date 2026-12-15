#include "Renderer.h"

#include <QCoreApplication>
#include <QDir>

#include "../scene/Camera.h"
#include "../scene/Mesh.h"

#include <glm/glm.hpp>
#include <algorithm>

namespace 
{
    constexpr int MAX_POINT_LIGHTS_COUNT = 16;
    constexpr int MAX_SPOT_LIGHTS_COUNT = 16;
}

void Renderer::Initialize()
{
    QDir app_dir(QCoreApplication::applicationDirPath());

	glEnable(GL_DEPTH_TEST);

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	m_model_shader = std::make_unique<Shader>(app_dir.filePath("assets/shaders/model.vs").toStdString(), 
        app_dir.filePath("assets/shaders/model.fs").toStdString(), true);
    m_light_shader = std::make_unique<Shader>(app_dir.filePath("assets/shaders/light.vs").toStdString(),
        app_dir.filePath("assets/shaders/light.fs").toStdString(), true);

}

void Renderer::Render(const Scene* scene, const Camera* camera, float aspect_ratio)
{
    if (!scene || !camera || aspect_ratio <= 0.0f)
        return;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const auto& scene_objects = scene->GetObjects();
    std::vector<const PointLight*> point_lights;
    std::vector<const SpotLight*> spot_lights;
    const DirLight* dir_light = nullptr;

    for (const auto& object : scene_objects)
    {
        switch (object->GetType())
        {
        case ObjectType::PointLight:
            point_lights.push_back(
                static_cast<const PointLight*>(object.get())
            );
            break;

        case ObjectType::SpotLight:
            spot_lights.push_back(
                static_cast<const SpotLight*>(object.get())
            );
            break;

        case ObjectType::DirectionalLight:
            dir_light = static_cast<const DirLight*>(object.get());
            break;

        default:
            break;
        }
    }


    const int point_lights_count = static_cast<int>(
        std::min<std::size_t>(point_lights.size(), MAX_POINT_LIGHTS_COUNT));

    const int spot_lights_count = static_cast<int>(
        std::min<std::size_t>(spot_lights.size(), MAX_SPOT_LIGHTS_COUNT));

    m_model_shader->Use();

    glm::mat4 model(1.0f);

    glm::mat4 view(camera->GetViewMatrix());
    m_model_shader->SetMat4("view", view);

    glm::mat4 projection = glm::perspective(glm::radians(camera->Zoom()), aspect_ratio, 0.1f, 100.0f);
    m_model_shader->SetMat4("projection", projection);

    m_model_shader->SetVec3("viewPos", camera->Position());

    // Directional Light
    if (dir_light) 
    {
        m_model_shader->SetVec3("dirLight.ambient", dir_light->ambient);
        m_model_shader->SetVec3("dirLight.diffuse", dir_light->diffuse);
        m_model_shader->SetVec3("dirLight.specular", dir_light->specular);
        m_model_shader->SetVec3("dirLight.direction", dir_light->direction);
    }

    // Point Lights
    m_model_shader->SetInt("PointLightsCount", point_lights_count);

    for (int i = 0; i < point_lights_count; ++i)
    {
        const auto* light = point_lights[i];

        std::string prefix = "PointLights[" + std::to_string(i) + "].";

        m_model_shader->SetVec3((prefix + "ambient").c_str(), light->ambient);
        m_model_shader->SetVec3((prefix + "diffuse").c_str(), light->diffuse);
        m_model_shader->SetVec3((prefix + "specular").c_str(), light->specular);
        m_model_shader->SetVec3((prefix + "position").c_str(), light->GetTransform().position);
        m_model_shader->SetFloat((prefix + "constant").c_str(), light->constant);
        m_model_shader->SetFloat((prefix + "linear").c_str(), light->linear);
        m_model_shader->SetFloat((prefix + "quadratic").c_str(), light->quadratic);
    }

    // Spot Lights
    m_model_shader->SetInt("SpotLightsCount", spot_lights_count);

    for (int i = 0; i < spot_lights_count; ++i)
    {
        const auto* light = spot_lights[i];

        std::string prefix = "SpotLights[" + std::to_string(i) + "].";

        // Camera flashlight
        glm::vec3 position = (i == 0) ? camera->Position() : light->GetTransform().position;
        glm::vec3 direction = (i == 0) ? camera->Front() : light->direction;

        m_model_shader->SetVec3((prefix + "ambient").c_str(), light->ambient);
        m_model_shader->SetVec3((prefix + "diffuse").c_str(), light->diffuse);
        m_model_shader->SetVec3((prefix + "specular").c_str(), light->specular);
        m_model_shader->SetVec3((prefix + "position").c_str(), position);
        m_model_shader->SetVec3((prefix + "direction").c_str(), direction);
        m_model_shader->SetFloat((prefix + "constant").c_str(), light->constant);
        m_model_shader->SetFloat((prefix + "linear").c_str(), light->linear);
        m_model_shader->SetFloat((prefix + "quadratic").c_str(), light->quadratic);
        m_model_shader->SetFloat((prefix + "cut_off").c_str(), light->cut_off);
        m_model_shader->SetFloat((prefix + "outer_cut_off").c_str(), light->outer_cut_off);
    }

    // Scene Objects
    for (const auto& object : scene_objects)
    {
        if (object->GetType() != ObjectType::Mesh)
            continue;

        if (!object->IsVisible())
            continue;

        const auto& object_model = object->GetModel();

        if (!object_model)
            continue;

        model = object->GetTransform().GetModelMatrix();

        m_model_shader->SetMat4("model", model);

        for (const Mesh& mesh : object_model->GetMeshes())
        {
            BindMaterial(object_model->GetMaterial(mesh.GetMaterialIndex().value()));

            mesh.Draw();
        }
    }

    // Lights Visualization
    m_light_shader->Use();

    m_light_shader->SetMat4("view", view);
    m_light_shader->SetMat4("projection", projection);

    // Point Lights Visualization
    for (int i = 0; i < point_lights_count; ++i)
    {
        const auto* light = point_lights[i];

        m_light_shader->SetMat4("model", light->GetTransform().GetModelMatrix());
        m_light_shader->SetVec3("LightColor", light->specular);

        auto model = light->GetModel();
        if (model) 
        {
            model->Draw();
        }
    }

    // Spot Lights Visualization
    for (int i = 1; i < spot_lights_count; ++i)
    {
        const auto* light = spot_lights[i];

        m_light_shader->SetMat4("model", light->GetTransform().GetModelMatrix());
        m_light_shader->SetVec3("LightColor", light->specular);

        auto model = light->GetModel();
        if (model)
        {
            model->Draw();
        }
    }
}

void Renderer::Shutdown() 
{
    m_model_shader.reset();
    m_light_shader.reset();
}

void Renderer::BindMaterial(const Material& material)
{
        material.diffuse_map->Bind(0);
        m_model_shader->SetInt("material.diffuse_map", 0);

        material.specular_map->Bind(1);
        m_model_shader->SetInt("material.specular_map", 1);

        m_model_shader->SetFloat("material.shininess", material.shininess);
}

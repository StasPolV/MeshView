#include "SceneBuilder.h"

#include "PrimitiveFactory.h"
#include <QDir>
#include <QCoreApplication>

#include "../resources/TextureManager.h"

void SceneBuilder::BuildDefaultScene(Scene& scene, TextureManager& texture_manager)
{
	QDir app_dir(QCoreApplication::applicationDirPath());

    // Textures
    auto dark_wood_diffuse = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_diffuse.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto dark_wood_specular = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_specular.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);

    auto gold_diffuse = texture_manager.Load(app_dir.filePath("assets/textures/gold_diffuse.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto gold_specular = texture_manager.Load(app_dir.filePath("assets/textures/gold_specular.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);

    auto marble_diffuse = texture_manager.Load(app_dir.filePath("assets/textures/marble_diffuse.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto marble_specular = texture_manager.Load(app_dir.filePath("assets/textures/marble_specular.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);

    // Materials
    auto dark_wood = std::make_shared<Material>(dark_wood_diffuse, dark_wood_specular, 32.0f);
    auto gold = std::make_shared<Material>(gold_diffuse, gold_specular, 32.0f);
    auto marble = std::make_shared<Material>(marble_diffuse, marble_specular, 32.0f);

    // Models
    auto gold_cube = std::make_shared<Model>(PrimitiveFactory::CreateCube(), gold);
    auto marble_pyramid = std::make_shared<Model>(PrimitiveFactory::CreatePyramid(), marble);
    auto dark_wood_octahedron = std::make_shared<Model>(PrimitiveFactory::CreateOctahedron(), dark_wood);

    auto scrap_robot = std::make_shared<Model>(app_dir.filePath("assets/models/scrap_robot.obj").toStdString(), *dark_wood.get(), texture_manager);
    auto starfighter = std::make_shared<Model>(app_dir.filePath("assets/models/starfighter.obj").toStdString(), *dark_wood.get(), texture_manager);
    auto treasure_chest= std::make_shared<Model>(app_dir.filePath("assets/models/treasure_chest.obj").toStdString(), *dark_wood.get(), texture_manager);

    glm::vec3 model_global_positions[] = {
        glm::vec3(0.0f),
        glm::vec3(2.0f, 0.5f, -2.0f),
        glm::vec3(-3.0f, 1.0f, 0.0f),
        glm::vec3(3.0f, 2.0f, -1.0f),
        glm::vec3(-4.0f, 0.5f, -4.0f),
        glm::vec3(1.0f, 1.5f, -6.0f)
    };

    auto cube = std::make_shared<Model>(PrimitiveFactory::CreateCube(3.0f, 3.0f, 3.0f), gold);
    auto torus = std::make_shared<Model>(PrimitiveFactory::CreateTorus(), gold);
    auto plane = std::make_shared<Model>(PrimitiveFactory::CreatePlane(), gold);
    auto sphere = std::make_shared<Model>(PrimitiveFactory::CreateSphere(), gold);

    // Scene Objects
    SceneObject obj_1("gold_cube", gold_cube, Transform(model_global_positions[0]));
    SceneObject obj_2("marble_pyramid", marble_pyramid, Transform(model_global_positions[1]));
    SceneObject obj_3("dark_wood_octahedron", dark_wood_octahedron, Transform(model_global_positions[2]));

    SceneObject obj_4("scrap_robot", scrap_robot, Transform(model_global_positions[3]));
    SceneObject obj_5("starfighter", starfighter, Transform(model_global_positions[4]));
    SceneObject obj_6("treasure_chest", treasure_chest, Transform(model_global_positions[5]));

    SceneObject obj_7("Test_cube", cube, Transform(glm::vec3(0.0f, 10.0f, -1.0f)));
    SceneObject obj_8("Test_torus", torus, Transform(glm::vec3(3.0f, 10.0f, -1.0f)));
    SceneObject obj_9("Test_plane", plane, Transform(glm::vec3(6.0f, 10.0f, -1.0f)));
    SceneObject obj_10("Test_sphere", sphere, Transform(glm::vec3(9.0f, 10.0f, -1.0f)));

    scene.AddObject(obj_1);
    scene.AddObject(obj_2);
    scene.AddObject(obj_3);
    scene.AddObject(obj_4);
    scene.AddObject(obj_5);
    scene.AddObject(obj_6);
    scene.AddObject(obj_7);
    scene.AddObject(obj_8);
    scene.AddObject(obj_9);
    scene.AddObject(obj_10);

    glm::vec3 point_light_positions[] = {
        glm::vec3(3.0f,  3.0f,  3.0f),
        glm::vec3(-3.0f,  3.0f,  3.0f),
        glm::vec3(-3.0f,  3.0f, -3.0f),
        glm::vec3(3.0f,  3.0f, -3.0f)
    };

    glm::vec3 point_light_colors[] = {
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(1.0f, 0.3f, 0.3f),
        glm::vec3(0.3f, 1.0f, 0.3f),
        glm::vec3(0.3f, 0.3f, 1.0f)
    };

    for (int i = 0; i < 4; ++i)
    {
        PointLight light;

        light.position = point_light_positions[i];

        light.ambient = point_light_colors[i] * 0.02f;
        light.diffuse = point_light_colors[i] * 0.8f;
        light.specular = point_light_colors[i] * 1.0f;

        light.constant = 1.0f;
        light.linear = 0.09f;
        light.quadratic = 0.032f;

        scene.AddPointLight(light);
    }

    glm::vec3 spot_light_positions[] = {
        glm::vec3(0.0f, 0.0f, 3.0f), // Camera flashlight, update every frame
        glm::vec3(-4.0f, 5.0f, 3.0f),
        glm::vec3(4.0f, 4.0f, -3.0f)
    };

    glm::vec3 target(0.0f);

    glm::vec3 spot_light_directions[] = {
        glm::vec3(0.0f, 0.0f, -1.0f), // Camera flashlight, update every frame
        glm::normalize(target - spot_light_positions[1]),
        glm::normalize(target - spot_light_positions[2])
    };

    glm::vec3 spot_light_colors[] = {
        glm::vec3(1.0f, 0.88f, 0.65f),
        glm::vec3(1.0f, 0.8f, 0.5f),
        glm::vec3(1.0f, 0.9f, 0.6f)
    };

    float spot_light_cutoffs[] = {
        glm::cos(glm::radians(12.5f)),
        glm::cos(glm::radians(17.5f)),
        glm::cos(glm::radians(20.0f))
    };

    float spot_light_outer_cutoffs[] = {
        glm::cos(glm::radians(17.5f)),
        glm::cos(glm::radians(25.0f)),
        glm::cos(glm::radians(27.5f))
    };

    for (int i = 0; i < 3; ++i)
    {
        SpotLight light;

        light.position = spot_light_positions[i];
        light.direction = spot_light_directions[i];

        light.ambient = spot_light_colors[i] * 0.02f;
        light.diffuse = spot_light_colors[i] * 0.8f;
        light.specular = spot_light_colors[i] * 1.0f;

        light.constant = 1.0f;
        light.linear = 0.09f;
        light.quadratic = 0.032f;

        light.cut_off = spot_light_cutoffs[i];
        light.outer_cut_off = spot_light_outer_cutoffs[i];

        scene.AddSpotLight(light);
    }

    // Light visualization mesh
    scene.SetLightMesh(
        std::make_unique<Mesh>(PrimitiveFactory::CreateCube())
    );
}

void SceneBuilder::ImportModelOnScene(Scene& scene, const std::string& model_path, TextureManager& texture_manager) 
{
    // TODO: create and save materials in one place (create MaterialManager)
    QDir app_dir(QCoreApplication::applicationDirPath());

    auto dark_wood_diffuse = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_diffuse.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto dark_wood_specular = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_specular.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto dark_wood = std::make_shared<Material>(dark_wood_diffuse, dark_wood_specular, 32.0f);

    auto model = std::make_shared<Model>(model_path, *dark_wood, texture_manager);

    auto it = model_path.rfind('/');
    auto it2 = model_path.rfind('.');
    std::string obj_name = model_path.substr(it + 1, (it2 - it - 1));
    SceneObject obj(obj_name, model, Transform(glm::vec3(0.0f))); // TODO: think about naming
    scene.AddObject(obj);
}

void SceneBuilder::AddPrimitiveOnScene(Scene& scene, const std::string& prim_type, TextureManager& texture_manager) 
{
    // TODO: create and save materials in one place (create MaterialManager)
    QDir app_dir(QCoreApplication::applicationDirPath());

    auto dark_wood_diffuse = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_diffuse.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto dark_wood_specular = texture_manager.Load(app_dir.filePath("assets/textures/dark_wood_specular.png").toStdString(), GL_REPEAT, GL_REPEAT,
        GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST);
    auto dark_wood = std::make_shared<Material>(dark_wood_diffuse, dark_wood_specular, 32.0f);

    std::shared_ptr<Model> prim;
    std::string name;

    if (prim_type == "cube")
    {
        prim = std::make_shared<Model>(PrimitiveFactory::CreateCube(), dark_wood);
        name = "Cube";
    }
    else if (prim_type == "sphere")
    {
        prim = std::make_shared<Model>(PrimitiveFactory::CreateSphere(), dark_wood);
        name = "Sphere";
    }
    else if (prim_type == "cylinder")
    {
        prim = std::make_shared<Model>(PrimitiveFactory::CreateCylinder(), dark_wood);
        name = "Cylinder";
    }
    else if (prim_type == "plane")
    {
        prim = std::make_shared<Model>(PrimitiveFactory::CreatePlane(), dark_wood);
        name = "Plane";
    }

    SceneObject obj(name, prim, Transform(glm::vec3(0.0f)));
    scene.AddObject(obj);
}

void SceneBuilder::AddLightOnScene(Scene& scene, const std::string& light_type) 
{
    glm::vec3 light_color(1.0f);
    if (light_type == "point") 
    {
        PointLight light;

        light.position = glm::vec3(0.0f);

        light.ambient = light_color * 0.02f;
        light.diffuse = light_color * 0.8f;
        light.specular = light_color * 1.0f;

        light.constant = 1.0f;
        light.linear = 0.09f;
        light.quadratic = 0.032f;

        scene.AddPointLight(light);
    }
}

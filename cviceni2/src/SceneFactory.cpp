/**
 * @file SceneFactory.cpp
 * @author Student (login: ZHA0067)
 * @brief Implementation of SceneFactory building the application scenes.
 */
#include "SceneFactory.h"
#include "ModelFactory.h"
#include "TextureLoader.h"
#include "Translation.h"
#include "Scale.h"
#include "CompositeTransformation.h"

#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <cmath>

namespace {
    float randomFloat(float minVal, float maxVal) {
        return minVal + static_cast<float>(std::rand()) /
            (static_cast<float>(RAND_MAX) / (maxVal - minVal));
    }

    glm::mat4 vegetationMatrix(const glm::vec3& position, float angle, float size) {
        glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
        matrix = glm::rotate(matrix, glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
        return glm::scale(matrix, glm::vec3(size));
    }

    std::shared_ptr<CompositeTransformation> createVegetationTransform(const glm::vec3& position, float angle, float size) {
        auto transform = std::make_shared<CompositeTransformation>();
        transform->add(std::make_shared<Translation>(position));
        transform->add(std::make_shared<Rotation>(glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f)));
        transform->add(std::make_shared<Scale>(size));
        return transform;
    }

    std::shared_ptr<CompositeTransformation> createTableTransform(float x, float y, float z, float uniformScale = 0.3f) {
        auto comp = std::make_shared<CompositeTransformation>();
        comp->add(std::make_shared<Translation>(x, y, z));
        comp->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
        comp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
        comp->add(std::make_shared<Scale>(uniformScale));
        return comp;
    }

    std::shared_ptr<CompositeTransformation> createChairTransform(float x, float y, float z, float uniformScale = 0.3f) {
        auto comp = std::make_shared<CompositeTransformation>();
        comp->add(std::make_shared<Translation>(x, y, z));
        comp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
        comp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
        comp->add(std::make_shared<Scale>(uniformScale));
        return comp;
    }
}

static void addWatermark(Scene* scene, const SceneBuildContext& ctx, SceneFactory::Index index) {
    if (!scene || ctx.models.size() <= ModelFactory::Watermark) return;
    Model* model = ctx.models[ModelFactory::Watermark];
    ShaderProgram* shader = ctx.shaders.uniformColorShader;
    if (!model || !shader) return;

    auto wmComp = std::make_shared<CompositeTransformation>();

    if (index == SceneFactory::SolarSystem) {
        wmComp->add(std::make_shared<Rotation>(glm::radians(-25.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
        wmComp->add(std::make_shared<Translation>(11.5f, -7.5f, 3.5f));
        wmComp->add(std::make_shared<Scale>(1.55f, 1.55f, 0.001f));
    }
    else if (index == SceneFactory::Forest || index == SceneFactory::NightForest) {
        wmComp->add(std::make_shared<Rotation>(glm::radians(-18.5f), glm::vec3(1.0f, 0.0f, 0.0f)));
        wmComp->add(std::make_shared<Translation>(-4.0f, 3.5f, 0.0f));
        wmComp->add(std::make_shared<Scale>(0.6f, 0.6f, 0.001f));
    }
    else if (index == SceneFactory::LightingModels) {
        wmComp->add(std::make_shared<Translation>(2.0f, -1.5f, 0.0f));
        wmComp->add(std::make_shared<Scale>(0.6f, 0.6f, 0.001f));
    }
    else if (index == SceneFactory::Classroom) {
        wmComp->add(std::make_shared<Translation>(-1.1f, 0.8f, 1.5f));
        wmComp->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
        wmComp->add(std::make_shared<Scale>(0.15f, 0.15f, 0.001f));
    }
    else {
        wmComp->add(std::make_shared<Translation>(1.5f, -0.75f, 0.0f));
        wmComp->add(std::make_shared<Scale>(0.1f, 0.1f, 0.001f));
    }

    scene->addObject(new DrawableObject(model, shader, wmComp, glm::vec3(0.0f, 0.0f, 1.0f)));
}

static Scene* createTriangleScene(const SceneBuildContext& ctx, SceneBuildResult& res) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("1: Triangle");

    auto comp1 = std::make_shared<CompositeTransformation>();
    comp1->add(std::make_shared<Translation>(-0.85f, 0.0f, 0.0f));
    res.triRotLocal = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    comp1->add(res.triRotLocal);
    comp1->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Triangle], shaders.vertexColorShader, comp1));

    auto comp2 = std::make_shared<CompositeTransformation>();
    res.triRotOrbit = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    comp2->add(res.triRotOrbit);
    comp2->add(std::make_shared<Translation>(0.85f, 0.0f, 0.0f));
    comp2->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Triangle], shaders.vertexColorShader, comp2));

    addWatermark(scene, ctx, SceneFactory::Triangle);
    return scene;
}

static Scene* createSphereScene(const SceneBuildContext& ctx) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("2: Sphere");
    auto sphereComp = std::make_shared<CompositeTransformation>();
    sphereComp->add(std::make_shared<Scale>(0.85f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.normalColorShader, sphereComp));
    addWatermark(scene, ctx, SceneFactory::Sphere);
    return scene;
}

static Scene* createForestScene(const SceneBuildContext& ctx, GLuint grassTex) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("3: Forest");

    auto plainComp = std::make_shared<CompositeTransformation>();
    plainComp->add(std::make_shared<Translation>(0.0f, -0.65f, 0.0f));
    plainComp->add(std::make_shared<Scale>(15.0f, 1.0f, 15.0f));
    scene->addObject(new DrawableObject(models[ModelFactory::Plain], shaders.multiLightShader, plainComp, glm::vec3(0.55f, 0.75f, 0.55f), grassTex));

    const int treeCount = 85;
    for (int i = 0; i < treeCount; ++i) {
        float posX = randomFloat(-13.5f, 13.5f);
        float posZ = randomFloat(-13.5f, 13.5f);

        if (std::abs(posX) < 1.5f && std::abs(posZ) < 1.5f) {
            posX += (posX >= 0.0f ? 2.5f : -2.5f);
        }

        float posY = -0.65f;
        float rotAngle = randomFloat(0.0f, 360.0f);
        float scaleVal = randomFloat(0.24f, 0.52f);

        glm::vec3 treeFoliageColor(
            randomFloat(0.08f, 0.22f),
            randomFloat(0.42f, 0.68f),
            randomFloat(0.10f, 0.20f)
        );

        auto transform = createVegetationTransform(glm::vec3(posX, posY, posZ), rotAngle, scaleVal);
        auto* tree = new DrawableObject(models[ModelFactory::Tree], shaders.multiLightShader, transform, treeFoliageColor);
        tree->setIsTree(true);
        scene->addObject(tree);
    }

    const int bushCount = 35;
    for (int i = 0; i < bushCount; ++i) {
        float posX = randomFloat(-13.0f, 13.0f);
        float posZ = randomFloat(-13.0f, 13.0f);
        float posY = -0.65f;
        float rotAngle = randomFloat(0.0f, 360.0f);
        float scaleVal = randomFloat(0.9f, 1.4f);

        glm::vec3 bushColor(0.15f, randomFloat(0.55f, 0.75f), 0.18f);
        auto transform = createVegetationTransform(glm::vec3(posX, posY, posZ), rotAngle, scaleVal);
        scene->addObject(new DrawableObject(models[ModelFactory::Bush], shaders.multiLightShader, transform, bushColor));
    }

    auto forestClock1 = std::make_shared<CompositeTransformation>();
    forestClock1->add(std::make_shared<Translation>(-3.2f, 1.5f, 1.0f));
    forestClock1->add(std::make_shared<Rotation>(glm::radians(25.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
    forestClock1->add(std::make_shared<Scale>(1.1f, 1.1f, -1.1f));
    scene->addObject(new DrawableObject(models[ModelFactory::Clock], shaders.clockShader, forestClock1));

    auto forestClock2 = std::make_shared<CompositeTransformation>();
    forestClock2->add(std::make_shared<Translation>(3.5f, 2.3f, -2.5f));
    forestClock2->add(std::make_shared<Rotation>(glm::radians(-40.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
    forestClock2->add(std::make_shared<Scale>(1.6f, 1.6f, -1.6f));
    scene->addObject(new DrawableObject(models[ModelFactory::Clock], shaders.clockShader, forestClock2));

    addWatermark(scene, ctx, SceneFactory::Forest);
    return scene;
}

static Scene* createLoginModelScene(const SceneBuildContext& ctx) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("4: Model ZHA0067");
    auto loginComp = std::make_shared<CompositeTransformation>();
    loginComp->add(std::make_shared<Scale>(0.85f));
    scene->addObject(new DrawableObject(models[ModelFactory::Watermark], shaders.normalColorShader, loginComp));
    return scene;
}

static Scene* createSolarSystemScene(const SceneBuildContext& ctx, SceneBuildResult& res) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("5: Solar System");

    auto sunComp = std::make_shared<CompositeTransformation>();
    res.sunSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    sunComp->add(res.sunSelfRotation);
    sunComp->add(std::make_shared<Scale>(1.6f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sun], shaders.vertexColorShader, sunComp));

    auto earthComp = std::make_shared<CompositeTransformation>();
    res.earthOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    res.earthSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    earthComp->add(res.earthOrbitRotation);
    earthComp->add(std::make_shared<Translation>(7.0f, 0.0f, 0.0f));
    earthComp->add(res.earthSelfRotation);
    earthComp->add(std::make_shared<Scale>(0.6f));
    scene->addObject(new DrawableObject(models[ModelFactory::Earth], shaders.blinnColorShader, earthComp));

    auto moonComp = std::make_shared<CompositeTransformation>();
    res.moonOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    res.moonSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    moonComp->add(res.earthOrbitRotation);
    moonComp->add(std::make_shared<Translation>(7.0f, 0.0f, 0.0f));
    moonComp->add(res.moonOrbitRotation);
    moonComp->add(std::make_shared<Translation>(1.5f, 0.0f, 0.0f));
    moonComp->add(res.moonSelfRotation);
    moonComp->add(std::make_shared<Scale>(0.22f));
    scene->addObject(new DrawableObject(models[ModelFactory::Moon], shaders.blinnColorShader, moonComp));

    auto rocketComp = std::make_shared<CompositeTransformation>();
    res.rocketOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    res.rocketSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    rocketComp->add(res.earthOrbitRotation);
    rocketComp->add(std::make_shared<Translation>(7.0f, 0.0f, 0.0f));
    rocketComp->add(res.rocketOrbitRotation);
    rocketComp->add(std::make_shared<Translation>(2.2f, 0.4f, 0.0f));
    rocketComp->add(res.rocketSelfRotation);
    rocketComp->add(std::make_shared<Scale>(0.12f));
    res.rocketTex = loadTexture("textures/rocket.png");
    scene->addObject(new DrawableObject(models[ModelFactory::Rocket], shaders.textureShader, rocketComp, glm::vec3(1.0f), res.rocketTex));

    addWatermark(scene, ctx, SceneFactory::SolarSystem);
    return scene;
}

static Scene* createClockScene(const SceneBuildContext& ctx) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("6: Clock");
    auto clockComp = std::make_shared<CompositeTransformation>();
    clockComp->add(std::make_shared<Scale>(1.15f, 1.15f, -1.15f));
    scene->addObject(new DrawableObject(models[ModelFactory::Clock], shaders.clockShader, clockComp));
    addWatermark(scene, ctx, SceneFactory::Clock);
    return scene;
}

static Scene* createLightingScene(const SceneBuildContext& ctx) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("7: Lighting Models");
    const glm::vec3 lightPosition(0.0f);
    for (ShaderProgram* shader : {shaders.lambertShader, shaders.phongShader, shaders.blinnShader}) {
        shader->use();
        shader->setUniform("lightPosition", lightPosition);
    }

    auto topComp = std::make_shared<CompositeTransformation>();
    topComp->add(std::make_shared<Translation>(0.0f, 2.0f, 0.0f));
    topComp->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.phongShader, topComp));

    auto bottomComp = std::make_shared<CompositeTransformation>();
    bottomComp->add(std::make_shared<Translation>(0.0f, -2.0f, 0.0f));
    bottomComp->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.phongShader, bottomComp));

    auto leftComp = std::make_shared<CompositeTransformation>();
    leftComp->add(std::make_shared<Translation>(-2.0f, 0.0f, 0.0f));
    leftComp->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.phongShader, leftComp));

    auto rightComp = std::make_shared<CompositeTransformation>();
    rightComp->add(std::make_shared<Translation>(2.0f, 0.0f, 0.0f));
    rightComp->add(std::make_shared<Scale>(0.65f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.phongShader, rightComp));

    addWatermark(scene, ctx, SceneFactory::LightingModels);
    return scene;
}

static Scene* createShrekScene(const SceneBuildContext& ctx, SceneBuildResult& res, GLuint grassTex) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("8: Shrek Scene");

    GLuint fionaTex = loadTexture("textures/fiona.png");

    std::vector<const char*> skyboxFaces = {
        "textures/posx.jpg",
        "textures/negx.jpg",
        "textures/posy.jpg",
        "textures/negy.jpg",
        "textures/posz.jpg",
        "textures/negz.jpg"
    };
    res.skyboxTex = loadCubemap(skyboxFaces);

    auto groundComp = std::make_shared<CompositeTransformation>();
    groundComp->add(std::make_shared<Translation>(0.0f, -1.0f, 0.0f));
    groundComp->add(std::make_shared<Scale>(15.0f, 1.0f, 15.0f));

    auto shrekComp = std::make_shared<CompositeTransformation>();
    shrekComp->add(std::make_shared<Translation>(0.0f, -1.0f, 0.0f));
    shrekComp->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    shrekComp->add(std::make_shared<Scale>(0.75f));

    auto fionaComp = std::make_shared<CompositeTransformation>();
    fionaComp->add(std::make_shared<Translation>(-2.0f, -1.0f, 0.0f));
    fionaComp->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    fionaComp->add(std::make_shared<Scale>(0.75f));

    scene->addObject(new DrawableObject(models[ModelFactory::ShrekGround], shaders.textureShader, groundComp, glm::vec3(1.0f), grassTex));
    scene->addObject(new DrawableObject(models[ModelFactory::Shrek], shaders.textureShader, shrekComp, glm::vec3(1.0f), res.shrekTex));
    scene->addObject(new DrawableObject(models[ModelFactory::Fiona], shaders.textureShader, fionaComp, glm::vec3(1.0f), fionaTex));

    addWatermark(scene, ctx, SceneFactory::Shrek);
    return scene;
}

static Scene* createClassroomScene(const SceneBuildContext& ctx, SceneBuildResult& res) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("9: EB408 Model");

    auto ebComp = std::make_shared<CompositeTransformation>();
    ebComp->add(std::make_shared<Translation>(0.0f, 0.0f, 0.0f));
    ebComp->add(std::make_shared<Scale>(0.3f));

    auto doorFrameComp = std::make_shared<CompositeTransformation>();
    doorFrameComp->add(std::make_shared<Translation>(-0.73f, 0.0f, 2.35f));
    doorFrameComp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    doorFrameComp->add(std::make_shared<Scale>(0.003f));

    auto doorComp = std::make_shared<CompositeTransformation>();
    doorComp->add(std::make_shared<Translation>(-0.73f, 0.0f, 2.35f));
    doorComp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    doorComp->add(std::make_shared<Scale>(0.003f));

    auto wbComp = std::make_shared<CompositeTransformation>();
    wbComp->add(std::make_shared<Translation>(-1.1f, 0.085f, 0.85f));
    wbComp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    wbComp->add(std::make_shared<Scale>(0.3f));

    auto shrekebComp = std::make_shared<CompositeTransformation>();
    shrekebComp->add(std::make_shared<Translation>(-0.8f, 0.085f, 1.5f));
    shrekebComp->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    shrekebComp->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    shrekebComp->add(std::make_shared<Scale>(0.3f));

    GLuint ebTex = loadTexture("textures/T_EB408.png");
    GLuint doorTex = loadTexture("textures/T_door_basecolor.png");
    GLuint wbTex = loadTexture("textures/T_Whiteboard_BaseColor.png");
    res.tableTex = loadTexture("textures/T_Table_BaseColor.png");
    res.ocTex = loadTexture("textures/T_OrangeChair_BaseColor.png");

    scene->addObject(new DrawableObject(models[ModelFactory::Classroom], shaders.textureShader, ebComp, glm::vec3(1.0f), ebTex));
    scene->addObject(new DrawableObject(models[ModelFactory::DoorFrame], shaders.textureShader, doorFrameComp, glm::vec3(1.0f), doorTex));
    scene->addObject(new DrawableObject(models[ModelFactory::Door], shaders.textureShader, doorComp, glm::vec3(1.0f), doorTex));
    scene->addObject(new DrawableObject(models[ModelFactory::Whiteboard], shaders.textureShader, wbComp, glm::vec3(1.0f), wbTex));
    scene->addObject(new DrawableObject(models[ModelFactory::Shrek], shaders.textureShader, shrekebComp, glm::vec3(1.0f), res.shrekTex));

    const int numRows = 3;
    const int tablesPerRow = 3;

    const float startX = -0.45f;
    const float startZ = 0.35f;

    const float stepX = 0.5f;
    const float stepZ = 0.45f;

    const float chairOffsetX = 0.18f;
    const float chairOffsetZ = 0.0f;

    for (int r = 0; r < numRows; ++r) {
        for (int c = 0; c < tablesPerRow; ++c) {
            float posX = startX + c * stepX;
            float posZ = startZ + r * stepZ;

            scene->addObject(new DrawableObject(
                models[ModelFactory::Table], shaders.textureShader, createTableTransform(posX, 0.0f, posZ), glm::vec3(1.0f), res.tableTex));

            scene->addObject(new DrawableObject(
                models[ModelFactory::OrangeChair], shaders.textureShader, createChairTransform(posX + chairOffsetX, 0.0f, posZ + chairOffsetZ), glm::vec3(1.0f), res.ocTex));
        }
    }

    addWatermark(scene, ctx, SceneFactory::Classroom);
    return scene;
}

static Scene* createNightForestScene(const SceneBuildContext& ctx, SceneBuildResult& res, GLuint grassTex) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    Scene* scene = new Scene("10: Night Forest Demo");

    std::vector<const char*> nightSkyboxFaces = {
        "textures/skybox-dawn-880-px.png",
        "textures/skybox-dawn-880-nx.png",
        "textures/skybox-dawn-880-py.png",
        "textures/skybox-dawn-880-ny.png",
        "textures/skybox-dawn-880-pz.png",
        "textures/skybox-dawn-880-nz.png"
    };
    res.nightSkyboxTex = loadCubemap(nightSkyboxFaces);

    auto demoGroundComp = std::make_shared<CompositeTransformation>();
    demoGroundComp->add(std::make_shared<Translation>(0.0f, -0.65f, 0.0f));
    demoGroundComp->add(std::make_shared<Scale>(16.0f, 1.0f, 16.0f));
    scene->addObject(new DrawableObject(models[ModelFactory::Plain], shaders.multiLightShader, demoGroundComp, glm::vec3(0.55f, 0.75f, 0.55f), grassTex));

    auto moonSkyComp = std::make_shared<CompositeTransformation>();
    moonSkyComp->add(std::make_shared<Translation>(14.0f, 26.0f, -18.0f));
    moonSkyComp->add(std::make_shared<Scale>(2.2f));
    scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.uniformColorShader, moonSkyComp, glm::vec3(0.95f, 0.96f, 0.85f)));

    for (const auto& firefly : SceneFactory::nightForestFireflies) {
        auto ffComp = std::make_shared<CompositeTransformation>();
        ffComp->add(std::make_shared<Translation>(firefly.position));
        ffComp->add(std::make_shared<Scale>(0.055f));
        scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.uniformColorShader, ffComp, firefly.color));
    }

    const int nightTreeCount = 75;
    std::vector<InstanceData> nightTrees;
    nightTrees.reserve(nightTreeCount);
    for (int i = 0; i < nightTreeCount; ++i) {
        float posX = randomFloat(-14.5f, 14.5f);
        float posZ = randomFloat(-14.5f, 14.5f);

        if (std::abs(posX) < 2.2f && std::abs(posZ) < 2.5f) {
            posX += (posX >= 0.0f ? 2.8f : -2.8f);
        }

        const float angle = randomFloat(0.0f, 360.0f);
        const float size = randomFloat(0.28f, 0.55f);

        glm::vec3 foliageColor(
            randomFloat(0.10f, 0.22f),
            randomFloat(0.45f, 0.70f),
            randomFloat(0.12f, 0.22f)
        );

        nightTrees.push_back({vegetationMatrix(glm::vec3(posX, -0.65f, posZ), angle, size), foliageColor});
    }
    auto* nightTreeBatch = new DrawableObject(models[ModelFactory::Tree], shaders.multiLightShader, nightTrees);
    nightTreeBatch->setIsTree(true);
    scene->addObject(nightTreeBatch);

    const int nightBushCount = 10000;
    std::vector<InstanceData> nightBushes;
    nightBushes.reserve(nightBushCount);
    for (int i = 0; i < nightBushCount; ++i) {
        float posX = randomFloat(-14.0f, 14.0f);
        float posZ = randomFloat(-14.0f, 14.0f);

        const float angle = randomFloat(0.0f, 360.0f);
        const float size = randomFloat(0.9f, 1.4f);

        glm::vec3 bushColor(0.14f, randomFloat(0.50f, 0.72f), 0.16f);
        nightBushes.push_back({vegetationMatrix(glm::vec3(posX, -0.65f, posZ), angle, size), bushColor});
    }
    scene->addObject(new DrawableObject(models[ModelFactory::Bush], shaders.multiLightShader, nightBushes));

    addWatermark(scene, ctx, SceneFactory::NightForest);
    return scene;
}

static Scene* createBezierScene(const SceneBuildContext& ctx, SceneBuildResult& res) {
    const auto& models = ctx.models;
    const auto& shaders = ctx.shaders;

    res.bezierTranslation = std::make_shared<BezierTranslation>(BezierTranslation::ControlPoints{
        std::make_shared<Translation>(-3.5f, -1.25f, 0.0f),
        std::make_shared<Translation>(-3.1f, -0.15f, 0.0f),
        std::make_shared<Translation>(-1.0f, 0.95f, 0.0f),
        std::make_shared<Translation>(0.0f, 0.95f, 0.0f),
        std::make_shared<Translation>(1.0f, -0.25f, 0.0f),
        std::make_shared<Translation>(2.3f, -1.7f, 0.0f),
        std::make_shared<Translation>(3.5f, -0.5f, 0.0f)
    });

    Scene* scene = new Scene("11: Bezier Spline");
    for (const auto& point : res.bezierTranslation->getControlPoints()) {
        auto marker = std::make_shared<CompositeTransformation>();
        marker->add(point);
        marker->add(std::make_shared<Scale>(0.12f));
        scene->addObject(new DrawableObject(models[ModelFactory::Sphere], shaders.uniformColorShader, marker, glm::vec3(0.25f, 0.75f, 1.0f)));
    }
    scene->selectByID(1);

    auto movingRocket = std::make_shared<CompositeTransformation>();
    movingRocket->add(res.bezierTranslation);
    movingRocket->add(std::make_shared<Scale>(0.26f));
    scene->addObject(new DrawableObject(models[ModelFactory::Rocket], shaders.textureShader, movingRocket, glm::vec3(1.0f), res.rocketTex));
    return scene;
}

SceneFactory::CameraPose SceneFactory::getInitialCameraPose(std::size_t sceneIndex) {
    switch (sceneIndex) {
        case Triangle:       return {{0.0f, 0.0f,  2.5f}};
        case Sphere:         return {{0.0f, 0.0f,  2.5f}};
        case Forest:         return {{0.0f, 1.5f,  5.0f}};
        case LoginModel:     return {{0.0f, 0.0f,  2.5f}};
        case SolarSystem:    return {{0.0f, 5.0f, 15.0f}};
        case Clock:          return {{0.0f, 0.0f,  2.35f}};
        case LightingModels: return {{0.0f, 0.0f,  6.0f}};
        case Shrek:          return {{0.0f, 0.0f,  2.5f}};
        case Classroom:      return {{0.0f, 0.0f,  2.5f}};
        case NightForest:    return {{0.0f, 2.2f,  8.0f}};
        case BezierSpline:   return {{0.0f, 0.0f,  7.0f}};
        default:             return {{0.0f, 0.0f,  2.5f}};
    }
}

SceneBuildResult SceneFactory::createDefaultScenes(const SceneBuildContext& ctx) {
    SceneBuildResult res;
    const GLuint grassTex = loadTexture("textures/grass.png");
    res.shrekTex = loadTexture("textures/shrek.png");

    res.scenes.resize(Count);
    res.scenes[Triangle] = createTriangleScene(ctx, res);
    res.scenes[Sphere] = createSphereScene(ctx);
    res.scenes[Forest] = createForestScene(ctx, grassTex);
    res.scenes[LoginModel] = createLoginModelScene(ctx);
    res.scenes[SolarSystem] = createSolarSystemScene(ctx, res);
    res.scenes[Clock] = createClockScene(ctx);
    res.scenes[LightingModels] = createLightingScene(ctx);
    res.scenes[Shrek] = createShrekScene(ctx, res, grassTex);
    res.scenes[Classroom] = createClassroomScene(ctx, res);
    res.scenes[NightForest] = createNightForestScene(ctx, res, grassTex);
    res.scenes[BezierSpline] = createBezierScene(ctx, res);
    return res;
}

/**
 * @file Application.cpp
 * @author Student (login: ZHA0067)
 * @brief Application lifecycle coordinator with static scenes and scene switcher.
 */

#include "Application.h"
#include <iostream>
#include <glm/gtc/constants.hpp>
#include <ctime>


static Application* getApp(GLFWwindow* window) {
    return static_cast<Application*>(glfwGetWindowUserPointer(window));
}

void Application::error_callback(int error, const char* description) {
    std::cerr << "GLFW Error [" << error << "]: " << description << std::endl;
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (auto* app = getApp(window)) {
        app->inputController.onKeyboard(
            window, key, action, app->camera,
            app->scenes, app->activeSceneIndex,
            app->scenePicker, app->movingController, app->lightController,
            app->getActiveBezierTranslation()
        );
    }
}

void Application::window_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    if (auto* app = getApp(window)) {
        app->windowWidth = width;
        app->windowHeight = height;
        if (app->camera && height > 0) {
            app->camera->setAspect(static_cast<float>(width) / static_cast<float>(height));
        }
    }
}

void Application::cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
    if (auto* app = getApp(window)) {
        app->inputController.onMouseMove(xpos, ypos, app->camera);
    }
}
void Application::mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (auto* app = getApp(window)) {
        app->inputController.onMouseButton(window, button, action, app->scenePicker);
    }
}

Application::~Application() {
    for (Scene* s : scenes) delete s;
    scenes.clear();
    if (rocketTex != 0) glDeleteTextures(1, &rocketTex);

    for (Model* m : models) delete m;
    models.clear();

    for (ShaderProgram* sp : shaders.allShaders) delete sp;

	delete camera;
	camera = nullptr;

    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

void Application::initialization() {
    glfwSetErrorCallback(error_callback);

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_STENCIL_BITS, 8);

    window = glfwCreateWindow(windowWidth, windowHeight, "ZPG (ZHA0067)", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwSetWindowUserPointer(window, this);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    glfwSetKeyCallback(window, key_callback);
    glfwSetWindowSizeCallback(window, window_size_callback);
    glfwSetCursorPosCallback(window, cursor_pos_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version:   " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    float aspect = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    const auto pose = SceneFactory::getInitialCameraPose(activeSceneIndex);
    camera = new Camera(pose.position, pose.alpha, pose.fi, aspect);

    int maxUnits = 0;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxUnits);
    std::cout << "Texture units available in Fragment Shader: " << maxUnits << std::endl;

    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
}

void Application::createModels() {
    for (Model* m : models) {
        delete m;
    }
    models.clear();

    models = ModelFactory::createDefaultModels();
}

void Application::createShaders() {
    for (ShaderProgram* sp : shaders.allShaders) {
        delete sp;
    }

    shaders = ShaderFactory::createDefaultShaders();

    for (ShaderProgram* sp : shaders.allShaders) {
        if (camera && sp) {
            camera->attach(sp);
        }
    }
}

void Application::createScenes() {
    movingController.clear();
    for (Scene* s : scenes) {
        delete s;
    }
    scenes.clear();
    if (rocketTex != 0) glDeleteTextures(1, &rocketTex);

    SceneBuildContext ctx{models, shaders};

    SceneBuildResult res = SceneFactory::createDefaultScenes(ctx);

    scenes = std::move(res.scenes);
    bezierTranslation = std::move(res.bezierTranslation);
    animRefs = {
            res.triRotLocal, res.triRotOrbit,
            res.sunSelfRotation, res.earthOrbitRotation, res.earthSelfRotation,
            res.moonOrbitRotation, res.moonSelfRotation,
            res.rocketOrbitRotation, res.rocketSelfRotation
    };

    skyboxTex = res.skyboxTex;
    shrekTex = res.shrekTex;
    tableTex = res.tableTex;
    ocTex = res.ocTex;
    nightSkyboxTex = res.nightSkyboxTex;
    rocketTex = res.rocketTex;
}

BezierTranslation* Application::getActiveBezierTranslation() const {
    if (activeSceneIndex == SceneFactory::BezierSpline) return bezierTranslation.get();
    return nullptr;
}

void Application::run() {
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        inputController.processContinuousInput(window, camera, deltaTime);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        animationController.update(currentFrame, animRefs, shaders.clockShader);
        lightController.update(activeSceneIndex, shaders.multiLightShader, camera);

        if (activeSceneIndex == SceneFactory::LightingModels) {
            const glm::vec3 cameraPosition = camera->getPosition();
            for (ShaderProgram* shader : {shaders.phongShader, shaders.blinnShader}) {
                shader->use();
                shader->setUniform("cameraPosition", cameraPosition);
            }
        }
        else if (activeSceneIndex == SceneFactory::SolarSystem) {
            shaders.blinnColorShader->use();
            shaders.blinnColorShader->setUniform("cameraPosition", camera->getPosition());
        }

        const bool nightSkybox = activeSceneIndex == SceneFactory::NightForest ||
                                 activeSceneIndex == SceneFactory::BezierSpline;
        if (activeSceneIndex == SceneFactory::Shrek || activeSceneIndex == SceneFactory::Classroom || nightSkybox) {
            const GLuint activeSkybox = nightSkybox ? nightSkyboxTex : skyboxTex;
            skyboxRenderer.render(shaders.skyboxShader, activeSkybox, models[ModelFactory::Skybox]);
        }

        movingController.update(activeSceneIndex, deltaTime);
        if (auto* curve = getActiveBezierTranslation()) {
            curve->update(deltaTime);
        }

        if (activeSceneIndex < scenes.size() && scenes[activeSceneIndex] != nullptr) {
            scenes[activeSceneIndex]->render();
        }

        scenePicker.update(
            window, camera, scenes[activeSceneIndex], activeSceneIndex,
            models, shaders,
            shrekTex, tableTex, ocTex, movingController
        );

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

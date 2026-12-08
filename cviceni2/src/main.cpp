/**
 * @file main.cpp
 * @author Student (login: ZHA0067)
 * @brief Main entry point of the ZPG OpenGL application.
 */
#include "Application.h"

int main(void)
{
    Application* app = new Application();
    
    app->initialization();
    app->createShaders();
    app->createModels();
    app->createScenes();
    app->run();

    delete app;
    return 0;
}
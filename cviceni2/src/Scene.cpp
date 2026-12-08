/**
 * @file Scene.cpp
 * @author Student (login: ZHA0067)
 * @brief Implementation of Scene container.
 */
#include "Scene.h"
#include <iostream>
#include <algorithm>

Scene::Scene(const std::string& sceneName) : name(sceneName), nextID(1), selectedObject(nullptr) {}

Scene::~Scene() {
    for (DrawableObject* obj : objects) {
        delete obj;
    }
    objects.clear();
    selectedObject = nullptr;
}

bool Scene::addObject(DrawableObject* object) {
    if (object == nullptr) return false;
    const GLuint id = object->getID();
    if (id == 0 || id > 255 || getObjectByID(id) != nullptr) {
        while (nextID <= 255 && getObjectByID(nextID) != nullptr) ++nextID;
        if (nextID > 255) {
            std::cerr << "Warning: Stencil buffer ID limit (255) reached in scene: " << name << std::endl;
            delete object;
            return false;
        }
        object->setID(nextID++);
    }

    objects.push_back(object);
    return true;
}

bool Scene::removeObjectByID(GLuint id) {
    if (id == 0) return false;

    for (auto it = objects.begin(); it != objects.end(); ++it) {
        DrawableObject* obj = *it;
        if (obj != nullptr && obj->getID() == id) {
            if (selectedObject == obj) {
                selectedObject = nullptr;
            }
            delete obj;
            objects.erase(it);
            nextID = std::min(nextID, id);
            return true;
        }
    }
    return false;
}

void Scene::render() const {
    for (const DrawableObject* obj : objects) {
        if (obj != nullptr) {
            obj->draw();
        }
    }
}

void Scene::selectByID(GLuint id) {
    selectedObject = getObjectByID(id);
}

DrawableObject* Scene::getObjectByID(GLuint id) const {
    if (id == 0) return nullptr;

    for (DrawableObject* obj : objects) {
        if (obj != nullptr && obj->getID() == id) {
            return obj;
        }
    }
    return nullptr;
}

DrawableObject* Scene::getSelectedObject() const {
    return selectedObject;
}

GLuint Scene::getSelectedID() const {
    return selectedObject ? selectedObject->getID() : 0;
}

const std::string& Scene::getName() const {
    return name;
}

const std::vector<DrawableObject*>& Scene::getObjects() const {
    return objects;
}

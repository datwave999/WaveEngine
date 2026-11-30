#include "ECS/Scene.h"

Entity Scene::CreateEntity() {
    return Entity(&registry);
}

bool Scene::DestroyEntity(entt::entity entity) {
    if (!registry.valid(entity)) {
        return false;
    }

    if (activeCamera == entity) {
        activeCamera = entt::null;
    }
    registry.destroy(entity);
    return true;
}

bool Scene::SetActiveCamera(entt::entity entity) {
    if (entity != entt::null && !registry.valid(entity)) {
        return false;
    }

    activeCamera = entity;
    return true;
}

entt::entity Scene::GetActiveCamera() const {
    return registry.valid(activeCamera) ? activeCamera : entt::null;
}

void Scene::SetDirectionalLight(glm::vec3 direction, glm::vec3 color, float diffuseIntensity, float ambientIntensity) {
    directionalLight = { direction, color, diffuseIntensity, ambientIntensity };
}

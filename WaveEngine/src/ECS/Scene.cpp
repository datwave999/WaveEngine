#include "ECS/Scene.h"
#include "Core/Application.h"
#include "Core/Window.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/TransformComponent.h"

namespace Wave {

Scene::Scene(Application* app) : app(app) {}

Entity Scene::CreateEntity() {
    return Entity(&registry);
}

bool Scene::DestroyEntity(Entity entity) {
    if (!entity.BelongsTo(registry) || !entity) {
        return false;
    }

    const auto id = static_cast<entt::entity>(entity);
    if (static_cast<entt::entity>(activeCamera) == id) {
        ClearActiveCamera();
    }

    registry.destroy(id);
    return true;
}

bool Scene::SetActiveCamera(Entity camera) {

    if (!camera.BelongsTo(registry) || !camera || !camera.HasComponent<CameraComponent>() || !camera.HasComponent<TransformComponent>()) {
        return false;
    }

    activeCamera = camera;
    frameReady = false;
    return true;
}

void Scene::ClearActiveCamera() {
    activeCamera = {};
    frameReady = false;
}

void Scene::SetDirectionalLight(glm::vec3 direction, glm::vec3 color, float diffuseIntensity, float ambientIntensity) {
    lightSystem.SetDirectionalLight(direction, color, diffuseIntensity, ambientIntensity);
    frameReady = false;
}

void Scene::Update() {
    frameReady = false;

    const Window* window = app ? app->GetWindow() : nullptr;
    if (!window || !window->getNativeWindow()) return;

    transformSystem.UpdateScene(registry);
    if (!cameraSystem.UpdateScene(activeCamera, window->getWidth(), window->getHeight())) return;
    lightSystem.UpdateScene(registry, activeCamera.GetComponent<TransformComponent>().position);

    frameReady = true;
}

void Scene::Render() {
    if (!frameReady) return;

    const Window* window = app ? app->GetWindow() : nullptr;
    if (!window || !window->getNativeWindow()) return;

    cameraSystem.UploadScene();
    lightSystem.UploadScene();
    renderSystem.RenderScene(registry, app->GetAssets(), activeCamera.GetComponent<TransformComponent>().position);
}

} // namespace Wave

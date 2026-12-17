#pragma once

#include "ECS/Entity.h"
#include "ECS/Systems/CameraSystem.h"
#include "ECS/Systems/LightSystem.h"
#include "ECS/Systems/RenderSystem.h"
#include "ECS/Systems/TransformSystem.h"
#include <glm/vec3.hpp>

namespace Wave {

class Application;

class Scene {
public:
    struct DirectionalLightSettings {
        glm::vec3 direction{ 0.0f, -1.0f, 0.0f };
        glm::vec3 color{ 0.0f };
        float diffuseIntensity = 0.0f;
        float ambientIntensity = 0.0f;
    };

    explicit Scene(Application* app);

    // Entity wrappers hold a pointer to this scene's registry. No copies or moves.
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(Scene&&) = delete;

    Entity CreateEntity();
    bool DestroyEntity(Entity entity);

    bool SetActiveCamera(Entity camera);
    void ClearActiveCamera();
    Entity GetActiveCamera() const { return activeCamera; };

    void SetDirectionalLight(glm::vec3 direction, glm::vec3 color, float diffuseIntensity, float ambientIntensity);

    void Update();
    void Render();

private:
    Application* app;

    entt::registry registry;
    Entity activeCamera;

    bool frameReady = false;

    CameraSystem cameraSystem;
    TransformSystem transformSystem;
    LightSystem lightSystem;
    RenderSystem renderSystem;
};

} // namespace Wave

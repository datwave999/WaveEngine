#pragma once

#include "ECS/Entity.h"
#include <glm/vec3.hpp>

class Scene {
public:
    struct DirectionalLightSettings {
        glm::vec3 direction{ 0.0f, -1.0f, 0.0f };
        glm::vec3 color{ 0.0f };
        float diffuseIntensity = 0.0f;
        float ambientIntensity = 0.0f;
    };

    Scene() = default;
    // Entity wrappers hold a pointer to this scene's registry.
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(Scene&&) = delete;

    Entity CreateEntity();
    bool DestroyEntity(entt::entity entity);

    // IDs are local to this scene. Pass entt::null to clear the active camera.
    bool SetActiveCamera(entt::entity entity);
    entt::entity GetActiveCamera() const;

    void SetDirectionalLight(glm::vec3 direction, glm::vec3 color, float diffuseIntensity, float ambientIntensity);
    const DirectionalLightSettings& GetDirectionalLight() const { return directionalLight; }

    entt::registry& GetRegistry() { return registry; }
    const entt::registry& GetRegistry() const { return registry; }

private:
    entt::registry registry;
    entt::entity activeCamera{ entt::null };
    DirectionalLightSettings directionalLight;
};

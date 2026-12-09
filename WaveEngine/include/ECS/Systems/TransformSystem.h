#pragma once

#include <entt/entt.hpp>
#include "ECS/Components/TransformComponent.h"

namespace Wave {

class Entity;

class TransformSystem {
public:
    void UpdateScene(entt::registry& registry);

    // Transform Mutators
    static void Translate(TransformComponent& t, glm::vec3 offset);
    static void TranslateRelative(TransformComponent& t, glm::vec3 offset);
    static void Rotate(TransformComponent& t, float degrees, glm::vec3 axis);
    static void RotateRelative(TransformComponent& t, float degrees, glm::vec3 axis);

    // Setters
    static void SetPosition(TransformComponent& t, glm::vec3 newPos);
    static void SetRotation(TransformComponent& t, glm::quat newRotation);
    static void SetRotation(TransformComponent& t, float pitchX, float yawY, float rollZ);
    static void SetScale(TransformComponent& t, glm::vec3 newScale);

    // Directional Helpers
    static glm::vec3 GetForward(const TransformComponent& t);
    static glm::vec3 GetRight(const TransformComponent& t);
    static glm::vec3 GetUp(const TransformComponent& t);

    // Entity overloads, require valid Entity with TransformComponent
    static void Translate(Entity entity, glm::vec3 offset);
    static void TranslateRelative(Entity entity, glm::vec3 offset);
    static void Rotate(Entity entity, float degrees, glm::vec3 axis);
    static void RotateRelative(Entity entity, float degrees, glm::vec3 axis);

    static void SetPosition(Entity entity, glm::vec3 newPos);
    static void SetRotation(Entity entity, glm::quat newRotation);
    static void SetRotation(Entity entity, float pitchX, float yawY, float rollZ);
    static void SetScale(Entity entity, glm::vec3 newScale);

    static glm::vec3 GetForward(Entity entity);
    static glm::vec3 GetRight(Entity entity);
    static glm::vec3 GetUp(Entity entity);
};

} // namespace Wave

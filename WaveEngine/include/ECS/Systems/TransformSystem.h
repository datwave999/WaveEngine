#pragma once

#include <entt/entt.hpp>
#include "ECS/Components/TransformComponent.h"

namespace Wave {

class TransformSystem {
public:
    void UpdateScene(entt::registry& registry);

    // Transform Mutators
    static void Translate(TransformComponent& t, glm::vec3 offset);
    static void MoveRelative(TransformComponent& t, glm::vec3 offset);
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
};

} // namespace Wave

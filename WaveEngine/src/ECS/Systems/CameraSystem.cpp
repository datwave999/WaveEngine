#include "ECS/Systems/CameraSystem.h"

#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Entity.h"
#include "Graphics/Buffer.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cmath>

struct CameraMatrices {
    glm::mat4 projection;
    glm::mat4 view;
};

CameraSystem::CameraSystem() = default;
CameraSystem::~CameraSystem() = default;

void CameraSystem::InitUBO() {
    cameraUBO = std::make_unique<Buffer>(GL_UNIFORM_BUFFER, sizeof(CameraMatrices), nullptr, GL_DYNAMIC_DRAW);
}

void CameraSystem::Update(Entity camera, int framebufferWidth, int framebufferHeight) {
    if (!camera || framebufferWidth <= 0 || framebufferHeight <= 0) {
        return;
    }

    if (!camera.HasComponent<TransformComponent>() || !camera.HasComponent<CameraComponent>()) {
        return;
    }

    const auto& transform = camera.GetComponent<TransformComponent>();
    const auto& lens = camera.GetComponent<CameraComponent>();
    if (!(lens.verticalFov > 0.0f && lens.verticalFov < 180.0f &&
          lens.nearClip > 0.0f && lens.farClip > lens.nearClip) || !std::isfinite(lens.farClip)) {
        return;
    }

    // A camera's view is the inverse of its pose. Entity scale does not affect the view.
    const glm::mat4 inverseRotation = glm::mat4_cast(glm::conjugate(glm::normalize(transform.rotation)));
    const glm::mat4 inverseTranslation = glm::translate(glm::mat4(1.0f), -transform.position);
    const float aspect = static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight);

    CameraMatrices matrices;
    matrices.projection = glm::perspective(glm::radians(lens.verticalFov), aspect, lens.nearClip, lens.farClip);
    matrices.view = inverseRotation * inverseTranslation;

    if (!cameraUBO) {
        InitUBO();
    }

    cameraUBO->updateData(0, sizeof(matrices), &matrices);
    cameraUBO->bindBase(0);
    cameraUBO->unbind();
}

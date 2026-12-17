#pragma once

#include <glm/mat4x4.hpp>

#include "Graphics/Buffer.h"

namespace Wave {

class Entity;

class CameraSystem {
public:
    CameraSystem();

    bool UpdateScene(Entity camera, int framebufferWidth, int framebufferHeight);
    void UploadScene();

private:
    struct CameraMatrices {
        glm::mat4 projection{ 1.0f };
        glm::mat4 view{ 1.0f };
    } matrices;

    Buffer cameraUBO;
};

} // namespace Wave

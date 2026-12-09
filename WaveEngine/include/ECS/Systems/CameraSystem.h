#pragma once

#include <glm/mat4x4.hpp>
#include <memory>

namespace Wave {

class Buffer;
class Entity;

class CameraSystem {
public:
    CameraSystem();
    ~CameraSystem();

    bool UpdateScene(Entity camera, int framebufferWidth, int framebufferHeight);
    void UploadScene();

private:
    struct CameraMatrices {
        glm::mat4 projection;
        glm::mat4 view;
    } matrices;

    std::unique_ptr<Buffer> cameraUBO;
};

} // namespace Wave

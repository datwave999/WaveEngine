#pragma once

#include <memory>

class Buffer;
class Entity;

class CameraSystem {
public:
    CameraSystem();
    ~CameraSystem();

    // Supply the camera and framebuffer for the upcoming draw with an OpenGL context current.
    void Update(Entity camera, int framebufferWidth, int framebufferHeight);

private:
    void InitUBO();

    std::unique_ptr<Buffer> cameraUBO;
};

#pragma once

namespace Wave {

struct CameraComponent {
    float verticalFov{ 60.0f };
    float nearClip{ 0.1f };
    float farClip{ 100.0f };
};

} // namespace Wave

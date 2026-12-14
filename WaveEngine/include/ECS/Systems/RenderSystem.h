#pragma once
#include <entt/entt.hpp>
#include "Resources/AssetManager.h"
#include <vector>

namespace Wave {

struct RenderCommand {
    uint32_t shaderHandle;
    uint32_t materialHandle;
    uint32_t meshHandle;
    glm::mat4 modelMatrix;
    glm::mat3 normalMatrix;
};

class RenderSystem {
public:
    void RenderScene(entt::registry& registry, AssetManager& assets, glm::vec3 cameraPos);

private:
    std::vector<RenderCommand> renderQueue;
};

} // namespace Wave

#pragma once

#include "WaveEngine.h"

#include <cstdint>
#include <unordered_map>
#include <string>

class PlayLayer : public Wave::Layer {
public:
    PlayLayer(Wave::Application* app);
    ~PlayLayer() override;

    // Layer Interface Overrides
    void Initialize() override;
    void Update(float dt) override;
    void Render() override;
    bool blocksRenderingBelow() const override { return true; }
    bool blocksUpdatesBelow() const override { return false; }

private:
    // ECS
    Wave::Scene scene;

    // Fly camera
    Wave::Entity camera;
    void UpdateFlyCamera(float dt);

    // Shaders
    uint32_t coreShaderHandle = INT32_MAX;

    // entities we want to animate in Update() are stored
    std::unordered_map<std::string, Wave::Entity> entities;
    float sceneTime = 0.0f;

    // Dynamic Model Loading
    void LoadModelFromConsole(uint32_t shaderHandle);
};

#pragma once

#include "WaveEngine.h"

#include <cstdint>
#include <unordered_map>
#include <string>

class PlayState : public Wave::State {
public:
    PlayState(Wave::Application* app);
    ~PlayState() override;

    // State Interface Overrides
    void Initialize() override;
    void Update(float dt) override;
    void Render() override;
    bool isOpaque() const override { return true; }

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

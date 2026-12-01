#pragma once

#include "Core/State.h"
#include <cstdint>
#include <unordered_map>
#include <string>

#include "ECS/Scene.h"

class PlayState : public State {
public:
    PlayState(Application* app);
    ~PlayState() override;

    // State Interface Overrides
    void Initialize() override;
    void Update(float dt) override;
    void Render() override;
    bool isOpaque() const override { return true; }

private:
    // ECS
    Scene scene;

    // Fly camera
    Entity camera;
    void UpdateFlyCamera(float dt);

    // Shaders
    uint32_t coreShaderHandle = INT32_MAX;

    // entities we want to animate in Update() are stored
    std::unordered_map<std::string, Entity> entities;
    float sceneTime = 0.0f;

    // Dynamic Model Loading
    void LoadModelFromConsole(uint32_t shaderHandle);
};

#pragma once

#include "WaveEngine.h"

#include <cstdint>

class PauseLayer : public Wave::Layer {
public:
    PauseLayer(Wave::Application* app);
    ~PauseLayer() override;

    void Initialize() override;
    void Update(float dt) override;
    void Render() override;

    bool blocksRenderingBelow() const override { return false; }
    bool blocksUpdatesBelow() const override { return true; }

private:
    uint32_t overlayShaderHandle;
    uint32_t overlayMeshHandle;
};

#pragma once

#include "WaveEngine.h"

#include <cstdint>

class PauseState : public Wave::State {
public:
    PauseState(Wave::Application* app);
    ~PauseState() override;

    void Initialize() override;
    void Update(float dt) override;
    void Render() override;
    bool isOpaque() const override { return false; }

private:
    uint32_t overlayShaderHandle;
    uint32_t overlayMeshHandle;
};
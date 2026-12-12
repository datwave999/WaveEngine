#pragma once

#include <vector>
#include <memory>
#include "Resources/AssetManager.h"
#include "Core/Layer.h"
#include "Core/GlfwRuntime.h"

namespace Wave {

// Forward Declarations
class Window;

class Application {
public:
    Application();
    ~Application();

    // --- Core Lifecycle ---
    bool Initialize();
    void Run();
    void Shutdown();

    // --- Layer Management ---
    void PushLayer(std::unique_ptr<Layer> layer);
    void PopLayer();

    // --- Accessors for Layers ---
    Window* GetWindow() const { return window.get(); }
    AssetManager& GetAssets() { return assets; }

private:
    // --- Internal Loop ---
    void Update(float dt);
    void Render();

    // --- Time & FPS ---
    int frameCount;
    float fpsTimer;
    double lastFrameTime;

    // --- Core Systems ---
    GlfwRuntime glfwRuntime;
    std::unique_ptr<Window> window;
    AssetManager assets;

    // --- Layer Stack ---
    std::vector<std::unique_ptr<Layer>> layers;
};

} // namespace Wave

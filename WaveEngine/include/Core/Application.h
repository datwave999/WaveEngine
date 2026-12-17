#pragma once

#include <vector>
#include <memory>
#include <deque>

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

        // No copying or moving the Application
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

    // --- Core Lifecycle ---
    bool Initialize();
    void Run();
    void Shutdown();

    // --- Layer Management ---
    template <typename LayerType>
    LayerID PushLayer() {
        layerChanges.push_back({ LayerChange::Type::Push, ++createLayerID, std::make_unique<LayerType>(this) });
        return createLayerID;
    }

    void RemoveLayer(LayerID id) {
        layerChanges.push_back({ LayerChange::Type::Remove, id, nullptr });
    }

    void ManageLayers();

    // --- Accessors for Layers ---
    Window* GetWindow() const { return window.get(); }
    AssetManager& GetAssets() { return assets; }

private:
    // --- Internal Loop ---
    void Update(float dt);
    void Render();

    // --- Time & FPS ---
    int frameCount;
    double fpsTimer;
    double lastFrameTime;

    // --- Core Systems ---
    GlfwRuntime glfwRuntime;
    std::unique_ptr<Window> window;
    AssetManager assets;

    // --- Layer Management ---
    struct LayerChange {
        enum class Type { Push, Remove };

        Type type;
        LayerID id;
        std::unique_ptr<Layer> layer;
    };

    std::vector<std::unique_ptr<Layer>> layers;
    std::deque<LayerChange> layerChanges;
    LayerID createLayerID = 0;
};

} // namespace Wave

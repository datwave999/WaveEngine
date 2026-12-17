#pragma once

#include <cstdint>

namespace Wave {

class Application;

using LayerID = std::uint64_t;

class Layer {
    friend class Application;

public:
    explicit Layer(Application* application) : app(application) {}
    virtual ~Layer() = default;

    // Block copying and moving for all derived Layers.
    Layer(const Layer&) = delete;
    Layer& operator=(const Layer&) = delete;
    Layer(Layer&&) = delete;
    Layer& operator=(Layer&&) = delete;

    // Called once when the layer is added to the stack
    virtual void Initialize() = 0;

    // Called every frame (logic & input)
    virtual void Update(float dt) = 0;

    // Called every frame (graphics)
    virtual void Render() = 0;

    // Stop rendering layers below an Opaque layer
    virtual bool blocksRenderingBelow() const { return false; }
    // Stop updating layers below 
    virtual bool blocksUpdatesBelow() const { return false; }

protected:
    Application* app;
    LayerID selfID = 0;
};

} // namespace Wave

#pragma once

namespace Wave {

class Application;

class Layer {
public:
    Layer(Application* application) : app(application) {}
    virtual ~Layer() = default;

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
};

} // namespace Wave

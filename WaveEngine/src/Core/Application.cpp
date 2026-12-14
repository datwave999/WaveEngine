#include "Core/Application.h"

#include <iostream>
#include <format>
#include <STB/stb_image.h>  

#include "Core/Window.h"
#include "Core/Input.h" 

namespace Wave {

Application::Application() : lastFrameTime(0.0), frameCount(0), fpsTimer(0.0) {
}

Application::~Application() {
    Shutdown(); 
}

// --- Initialization ---
bool Application::Initialize() {

    if (glfwRuntime.Initialize() == false) return false;

    // 1. Create Window
    window = std::make_unique<Window>(1920, 1080, "WaveEngine");
    if (window->getNativeWindow() == nullptr) {
        std::cout << "Failed to initialize Window!" << std::endl;
        return false;
    }

    assets.Initialize();

    // 2. Global Engine Settings
    glEnable(GL_DEPTH_TEST);
    glfwSwapInterval(0); // VSync (0 = Off, 1 = On)
    stbi_set_flip_vertically_on_load(true); // OpenGL expects 0.0 on Y axis to be bottom


    return true;
}

// --- Layer Management ---
void Application::ManageLayers() {
    while (!layerChanges.empty()) {
        LayerChange change = std::move(layerChanges.front());
        layerChanges.pop_front();

        switch (change.type) {
        case LayerChange::Type::Push:
            change.layer->selfID = change.id;
            change.layer->Initialize();
            layers.push_back(std::move(change.layer));
            break;

        case LayerChange::Type::Remove:
            for (auto it = layers.begin(); it != layers.end(); ++it) {
                if ((*it)->selfID == change.id) {
                    layers.erase(it);
                    break;
                }
            }
            break;
        }
    }
}

// --- Internal Engine Logic ---
void Application::Update(float dt) {

    // Updates all layers till updates get blocked
    for (int i = (int)layers.size() - 1; i >= 0; i--) {
        layers[i]->Update(dt);
        window->GetInput().UpdateConsumption();
        if (layers[i]->blocksUpdatesBelow()) {
            break;
        }
    }

    ManageLayers();
}

// --- Rendering Graphics ---
void Application::Render() {
    // Clear screen
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Render all layers from highest opaque layer to top
    int startIndex = 0;
    for (int i = (int)layers.size() - 1; i >= 0; i--) {
        if (layers[i]->blocksRenderingBelow()) {
            startIndex = i;
            break;
        }
    }
    for (int i = startIndex; i < layers.size(); i++) layers[i]->Render();
}


// --- Main Engine Loop ---
void Application::Run() {

    // Push first Layers and Set frame time before running
    ManageLayers();
    lastFrameTime = glfwGetTime();

    while (!window->shouldClose() && !layers.empty()) {
        glfwRuntime.PollEvents();

        // 1. Calculate Delta Time 
        double currentFrameTime = glfwGetTime();
        double dt = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        // 2. FPS count
        fpsTimer += dt;
        ++frameCount;

        if (dt > 0.1) dt = 0.1; // Cap at 100ms

        if (fpsTimer >= 1.0) {
            double fps = frameCount / fpsTimer;
            double frameTime = 1000.0 * fpsTimer / frameCount;

            std::string newTitle = std::format(
                "WaveEngine | FPS: {:.0f} | Frame Time: {:.2f} ms",
                fps, frameTime
            );

            window->setWindowTitle(newTitle.c_str());

            fpsTimer = 0.0;
            frameCount = 0;
        }

        // 3. Execute Engine Phases
        Update(static_cast<float>(dt));
        Render();

        // 4. End of Frame Tasks
        window->GetInput().EndFrame();
        window->swapBuffers();  
    }
}

// --- Memory Cleanup ---
void Application::Shutdown() {
    layerChanges.clear();
    // Destroy all layers
    layers.clear();
}

} // namespace Wave

#include "PlayState.h"
#include "PauseState.h" // To push onto stack when we pause
#include "Core/Application.h"
#include "Core/Window.h"
#include "Core/Input.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/RenderComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/LightComponents.h"
#include "Resources/StandardMeshes.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>

PlayState::PlayState(Application* app) : State(app) {}

PlayState::~PlayState() {}

void PlayState::Initialize() {
    // 1. Setup Input & Camera
    app->GetWindow()->SetCursorCaptured(true);

    camera = scene.CreateEntity();
    camera.AddComponent<TransformComponent>(glm::vec3(0.0f, 1.8f, 11.0f));
    camera.AddComponent<CameraComponent>();

    // 2. Grab AssetManager from Application
    AssetManager& assets = app->GetAssets(); 

    // 3. Compile Shaders & pre-warm shaders
    coreShaderHandle = assets.LoadShader("core", "assets/Shaders/core.vert", "assets/Shaders/core.frag");
    uint32_t unlitShaderHandle = assets.LoadShader("unlit", "assets/Shaders/unlit.vert", "assets/Shaders/unlit.frag");
    assets.LoadShader("overlay", "assets/Shaders/overlay.vert", "assets/Shaders/overlay.frag");

    // 4. Get Meshes
    auto cubeMesh = assets.CreateMesh("cube", StandardMeshes::CreateCube(1.0f));
    auto sphereMesh = assets.CreateMesh("sphere", StandardMeshes::CreateSphere());
    
    // Colors for Textures and Lighting
    const glm::vec3 blueColour(0.025f, 0.08f, 1.0f);
    const glm::vec3 sedanLightColour(1.0f, 0.04f, 0.03f);
    const glm::vec3 raceLightColour(0.03f, 1.0f, 0.2f);
    const glm::vec3 displayLightColour(1.0f, 0.05f, 0.65f);

    // 5. Get Textures 
    auto obamaTex = assets.LoadTexture("obama", "assets/Textures/obama_sandwich.jpg");
    auto pedestalTex = assets.LoadTexture("woodCrate", "assets/Textures/wood_crate.jpg");
    auto whiteTex = assets.CreateTexture("showcaseWhite", glm::vec4(0.85f, 0.85f, 0.85f, 1.0f));
    auto blueTex = assets.CreateTexture("showcaseBlue", glm::vec4(blueColour, 1.0f));
    auto redTex = assets.CreateTexture("sedanLightColour", glm::vec4(sedanLightColour, 1.0f));
    auto greenTex = assets.CreateTexture("raceLightColour", glm::vec4(raceLightColour, 1.0f));
    auto displayLightTex = assets.CreateTexture("displayLightColour", glm::vec4(displayLightColour, 1.0f));

    // 6. Get Materials
    auto obamaMat = assets.CreateMaterial("obamaSandwich", obamaTex, UINT32_MAX, 64.0f, 1.0f, coreShaderHandle);
    auto pedestalMat = assets.CreateMaterial("displayBase", pedestalTex, UINT32_MAX, 16.0f, 0.15f, coreShaderHandle);
    auto sphereMat = assets.CreateMaterial("glossySphere", whiteTex, UINT32_MAX, 128.0f, 0.8f, coreShaderHandle);

    auto blueMat = assets.CreateMaterial("blueMat", blueTex, UINT32_MAX, 1.0f, 1.0f, unlitShaderHandle);
    auto redMat = assets.CreateMaterial("redMat", redTex, UINT32_MAX, 1.0f, 1.0f, unlitShaderHandle);
    auto greenMat = assets.CreateMaterial("greenMat", greenTex, UINT32_MAX, 1.0f, 1.0f, unlitShaderHandle);
    auto displayLightMat = assets.CreateMaterial("displayLightMat", displayLightTex, UINT32_MAX, 1.0f, 1.0f, unlitShaderHandle);

    // 7. Models
    auto obamaModel = assets.CreateModel("obamaCube", cubeMesh, obamaMat);
    auto sphereModel = assets.CreateModel("glossySphere", sphereMesh, sphereMat);
    auto baseModel = assets.CreateModel("displayBase", cubeMesh, pedestalMat);

    auto sedanModel = assets.LoadModel("sedan", "assets/Models/sedan/sedan.obj", coreShaderHandle);
    auto raceModel = assets.LoadModel("race", "assets/Models/race/race.obj", coreShaderHandle);
    auto backpackModel = assets.LoadModel("backpack", "assets/Models/backpack/backpack.obj", coreShaderHandle, true);
    auto sponzaModel = assets.LoadModel("sponza", "assets/Models/sponza/sponza.obj", coreShaderHandle);
    auto blueLightModel = assets.CreateModel("blueLight", sphereMesh, blueMat);
    auto redLightModel = assets.CreateModel("redLight", sphereMesh, redMat);
    auto greenLightModel = assets.CreateModel("greenLight", sphereMesh, greenMat);
    auto displayLightModel = assets.CreateModel("displayLight", sphereMesh, displayLightMat);
    auto flashLightModel = assets.LoadModel("flashlight", "assets/Models/flashlight/silencer-small.fbx", unlitShaderHandle);

    // Set Directional Light, Dim Yellowish Light
    scene.SetDirectionalLight(glm::normalize(glm::vec3(-0.2f, -1.0f, -0.3f)), glm::vec3(0.35f, 0.34f, 0.30f), 0.40f, 0.15f);
    const auto& directionalLight = scene.GetDirectionalLight();
    lightSystem.SetDirectionalLight(directionalLight.direction, directionalLight.color,
        directionalLight.diffuseIntensity, directionalLight.ambientIntensity);

    // 8. Create Entities

        // sponza model
    entities["sponza"] = scene.CreateEntity();
    entities["sponza"].AddComponent<TransformComponent>(glm::vec3(35.6229f, 2.5062f, -65.00175f) * 0.025f, glm::angleAxis(glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.025f));
    entities["sponza"].AddComponent<RenderComponent>(sponzaModel);

        // Display Bases (wooden crates)
    const float displayPositions[] = { -3.5f, 0.0f, 3.5f };
    for (int i = 0; i < 3; ++i) {
        Entity base = scene.CreateEntity();
        base.AddComponent<TransformComponent>(glm::vec3(displayPositions[i], 0.3f, 0.0f), glm::quat(1, 0, 0, 0), glm::vec3(1.8f, 0.6f, 1.8f));
        base.AddComponent<RenderComponent>(baseModel);
    }
        
        // Displayed Entities
    entities["obamaCube"] = scene.CreateEntity();
    entities["obamaCube"].AddComponent<TransformComponent>(glm::vec3(0.0f, 1.5f, 0.0f), glm::quat(glm::radians(glm::vec3(15.0f, 0.0f, 10.0f))), glm::vec3(1.0f));
    entities["obamaCube"].AddComponent<RenderComponent>(obamaModel);

    entities["sphere"] = scene.CreateEntity();
    entities["sphere"].AddComponent<TransformComponent>(glm::vec3(-3.5f, 1.1f, 0.0f));
    entities["sphere"].AddComponent<RenderComponent>(sphereModel);

    entities["sedan"] = scene.CreateEntity();
    entities["sedan"].AddComponent<TransformComponent>(glm::vec3(-3.5f, 0.0f, -5.0f), glm::angleAxis(glm::radians(20.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(1.0f));
    entities["sedan"].AddComponent<RenderComponent>(sedanModel);

    entities["race"] = scene.CreateEntity();
    entities["race"].AddComponent<TransformComponent>(glm::vec3(3.5f, 0.0f, -5.0f), glm::angleAxis(glm::radians(-20.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(1.0f));
    entities["race"].AddComponent<RenderComponent>(raceModel);

    entities["backpack"] = scene.CreateEntity();
    entities["backpack"].AddComponent<TransformComponent>(glm::vec3(3.5f, 1.296407f, 0.377251f), glm::quat(1, 0, 0, 0), glm::vec3(0.4f));
    entities["backpack"].AddComponent<RenderComponent>(backpackModel);

        // Point Lights
    entities["blueLight"] = scene.CreateEntity();
    entities["blueLight"].AddComponent<TransformComponent>(glm::vec3(2.0f, 2.0f, 0.0f), glm::quat(1, 0, 0, 0), glm::vec3(0.15f));
    entities["blueLight"].AddComponent<RenderComponent>(blueLightModel);
    entities["blueLight"].AddComponent<PointLightComponent>(blueColour, 16.0f, 3.0f, 0.0f, 1.2f);

    entities["bigLight"] = scene.CreateEntity();
    entities["bigLight"].AddComponent<TransformComponent>(glm::vec3(0.0f, 2.0f, 15.0f), glm::quat(1, 0, 0, 0), glm::vec3(0.35f));
    entities["bigLight"].AddComponent<RenderComponent>(blueLightModel);
    entities["bigLight"].AddComponent<PointLightComponent>(blueColour, 100.0f, 1.0f, 0.0f, 0.8f);

    entities["sedanLight"] = scene.CreateEntity();
    entities["sedanLight"].AddComponent<TransformComponent>(glm::vec3(-2.78f, 0.8f, -3.03f), glm::quat(1, 0, 0, 0), glm::vec3(0.15f));
    entities["sedanLight"].AddComponent<RenderComponent>(redLightModel);
    entities["sedanLight"].AddComponent<PointLightComponent>(sedanLightColour, 12.0f, 2.2f, 0.0f, 1.0f);

    entities["raceLight"] = scene.CreateEntity();
    entities["raceLight"].AddComponent<TransformComponent>(glm::vec3(2.78f, 0.8f, -3.03f), glm::quat(1, 0, 0, 0), glm::vec3(0.15f));
    entities["raceLight"].AddComponent<RenderComponent>(greenLightModel);
    entities["raceLight"].AddComponent<PointLightComponent>(raceLightColour, 12.0f, 2.2f, 0.0f, 1.0f);

    entities["displayLight"] = scene.CreateEntity();
    entities["displayLight"].AddComponent<TransformComponent>(glm::vec3(0.0f, 1.5f, 1.2f), glm::quat(1, 0, 0, 0), glm::vec3(0.15f));
    entities["displayLight"].AddComponent<RenderComponent>(displayLightModel);
    entities["displayLight"].AddComponent<PointLightComponent>(displayLightColour, 9.0f, 2.0f, 0.0f, 1.0f);

        // Rotating Yellow SpotLight
    entities["flashlight"] = scene.CreateEntity();
    entities["flashlight"].AddComponent<TransformComponent>(glm::vec3(0.0f, 6.0f, -2.0f), glm::quat(glm::radians(glm::vec3(-60.0f, -90.0f, 0.0f))), glm::vec3(0.05f));
    entities["flashlight"].AddComponent<RenderComponent>(flashLightModel);
    entities["flashlight"].AddComponent<SpotLightComponent>(glm::vec3(1.0f, 0.82f, 0.08f), 15.0f, 22.5f, 45.0f, 2.8f, 0.0f, 1.2f);

    sceneTime = 0.0f;
}

void PlayState::Update(float dt) {
    const Input& input = app->GetWindow()->GetInput();

    // --- PAUSE LOGIC ---
    if (input.keyWentDown(GLFW_KEY_ESCAPE)) {
        app->PushState(std::make_unique<PauseState>(app));
        return; 
    }

    // Dynamic Model Loading
    if (input.keyWentDown(GLFW_KEY_L)) {
        LoadModelFromConsole(coreShaderHandle);
    }

    UpdateFlyCamera(dt);

    // --- GAME LOGIC ---
    sceneTime = std::fmod(sceneTime + dt, 2.0f * 3.14159265f / 0.5f);

    auto& obamaTc = entities["obamaCube"].GetComponent<TransformComponent>();
    transformSystem.Rotate(obamaTc, 35.0f * dt, glm::vec3(0.0f, 1.0f, 0.0f));
    
    auto& blueLightTc = entities["blueLight"].GetComponent<TransformComponent>();
    transformSystem.SetPosition(blueLightTc, glm::vec3(2.0f * std::cos(sceneTime * 0.5f), 2.0f, 2.0f * std::sin(sceneTime * 0.5f)));

    auto& displayLightTc = entities["displayLight"].GetComponent<TransformComponent>();
    transformSystem.SetPosition(displayLightTc, glm::vec3(3.5f * std::sin(sceneTime * 0.5f), 1.5f, 1.2f));

    auto& flashLightTc = entities["flashlight"].GetComponent<TransformComponent>();
    transformSystem.Rotate(flashLightTc, 60.0f * dt, glm::vec3(0.0f, 1.0f, 0.0f));

    // Update Systems
    auto& registry = scene.GetRegistry();
    transformSystem.Update(registry);
    lightSystem.Update(registry, camera.GetComponent<TransformComponent>().position);
    cameraSystem.Update(camera, app->GetWindow()->getWidth(), app->GetWindow()->getHeight());
}

void PlayState::Render() {
    renderSystem.Render(scene.GetRegistry(), app->GetAssets(), camera.GetComponent<TransformComponent>().position);
}

void PlayState::UpdateFlyCamera(float dt) {
    const Input& input = app->GetWindow()->GetInput();

    auto& transform = camera.GetComponent<TransformComponent>();
    auto& lens = camera.GetComponent<CameraComponent>();

    constexpr float movementSpeed = 5.0f;
    constexpr float mouseSensitivity = 0.05f;
    const glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

    // Keyboard movement
    const float speedMultiplier = input.keyHeld(GLFW_KEY_LEFT_SHIFT) ? 3.0f : 1.0f;
    const float distance = movementSpeed * speedMultiplier * dt;
    const glm::vec3 forward = transformSystem.GetForward(transform);
    const glm::vec3 right = transformSystem.GetRight(transform);

    if (input.keyHeld(GLFW_KEY_W)) transformSystem.Translate(transform, forward * distance);
    if (input.keyHeld(GLFW_KEY_S)) transformSystem.Translate(transform, -forward * distance);
    if (input.keyHeld(GLFW_KEY_A)) transformSystem.Translate(transform, -right * distance);
    if (input.keyHeld(GLFW_KEY_D)) transformSystem.Translate(transform, right * distance);
    if (input.keyHeld(GLFW_KEY_SPACE)) transformSystem.Translate(transform, worldUp * distance);
    if (input.keyHeld(GLFW_KEY_LEFT_CONTROL)) transformSystem.Translate(transform, -worldUp * distance);

    // Mouse look: yaw about world up and pitch about the camera's local right axis.
    const double dx = input.getDX();
    const double dy = input.getDY();
    if (dx != 0.0 || dy != 0.0) {
        const float currentPitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));
        const float pitchLimit = glm::radians(89.0f);
        const float pitchChange = glm::radians(static_cast<float>(dy) * mouseSensitivity);
        const float nextPitch = std::clamp(currentPitch + pitchChange, -pitchLimit, pitchLimit);

        const glm::quat yaw = glm::angleAxis(glm::radians(-static_cast<float>(dx) * mouseSensitivity), worldUp);
        const glm::quat pitch = glm::angleAxis(nextPitch - currentPitch, glm::vec3(1.0f, 0.0f, 0.0f));
        transformSystem.SetRotation(transform, glm::normalize(yaw * transform.rotation * pitch));
    }

    // Scroll zoom
    lens.verticalFov = std::clamp(lens.verticalFov - static_cast<float>(input.getScrollDY()) * 2.0f, 1.0f, 110.0f);
}

void PlayState::LoadModelFromConsole(uint32_t shaderHandle)
{
    // Input key, location and flipUVs to spawn new model
    std::string key;
    std::string path;
    std::string flipUVs;

    std::cout << "\nCache key: " << std::flush;
    if (!std::getline(std::cin, key)) return;

    std::cout << "Model path: " << std::flush;
    if (!std::getline(std::cin, path)) return;

    std::cout << "Flip UVs (0 or 1): " << std::flush;
    if (!std::getline(std::cin, flipUVs)) return;

    if (key.empty() || path.empty() || (flipUVs != "0" && flipUVs != "1")) {
        std::cout << "Enter a nonempty key/path and 0 or 1 in FlipUVs!\n";
        return;
    }

    // Load The Model Dynamically
    const uint32_t modelHandle = app->GetAssets().LoadModel(key, path, coreShaderHandle, flipUVs == "1");

    if (modelHandle == UINT32_MAX) return;

    // Spawn the model in front of the camera.
    const auto& cameraTransform = camera.GetComponent<TransformComponent>();
    const glm::vec3 position = cameraTransform.position + transformSystem.GetForward(cameraTransform) * 3.0f;

    Entity object = scene.CreateEntity();
    object.AddComponent<TransformComponent>(position);
    object.AddComponent<RenderComponent>(modelHandle);

    std::cout << "Spawned: " << key << '\n';
}

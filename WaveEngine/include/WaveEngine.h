#pragma once

// Application lifecycle, window, and input
#include "Core/Application.h"
#include "Core/Input.h"
#include "Core/State.h"
#include "Core/Window.h"

// Scenes, entities, and components
#include "ECS/Entity.h"
#include "ECS/Scene.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/LightComponents.h"
#include "ECS/Components/RenderComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Systems/TransformSystem.h"

// Assets, built-in meshes, and shaders
#include "Graphics/Shader.h"
#include "Resources/AssetData.h"
#include "Resources/AssetManager.h"
#include "Resources/StandardMeshes.h"

namespace Wave {
    // The client implements this to register its initial state after engine initialization.
    void ConfigureApplication(Application& app);
}

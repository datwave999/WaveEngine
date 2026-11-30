#include "Core/Application.h"
#include "PlayState.h"

#include <memory>

#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

int main() {
#ifdef _DEBUG
    // Memory Leaks check
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

    Application app;
    if (!app.Initialize()) {
        return 1;
    }

    app.PushState(std::make_unique<PlayState>(&app));
    app.Run();

    return 0;
}

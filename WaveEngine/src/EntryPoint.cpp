#include "WaveEngine.h"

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

    Wave::Application app;
    if (!app.Initialize()) return 1;

    Wave::ConfigureApplication(app);
    app.Run();

    return 0;
}
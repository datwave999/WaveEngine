#include "WaveEngine.h"
#include "PlayState.h"

void Wave::ConfigureApplication(Wave::Application& app)
{
	app.PushState(std::make_unique<PlayState>(&app));
}
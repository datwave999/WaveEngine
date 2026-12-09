#include "WaveEngine.h"
#include "PlayState.h"

void Wave::ConfigureApplication(Application& app) 
{
	app.PushState(std::make_unique<PlayState>(&app));
}
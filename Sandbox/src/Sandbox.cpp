#include "WaveEngine.h"
#include "PlayLayer.h"

void Wave::ConfigureApplication(Wave::Application& app)
{
	app.PushLayer(std::make_unique<PlayLayer>(&app));
}
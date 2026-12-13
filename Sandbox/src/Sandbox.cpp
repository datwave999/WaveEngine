#include "WaveEngine.h"
#include "PlayLayer.h"

void Wave::ConfigureApplication(Application& app)
{
	app.PushLayer<PlayLayer>();
}
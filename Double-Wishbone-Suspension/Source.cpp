#include "Game.h"

#define Simulation Game::Instance()
int main(int, char**)
{
	if (Simulation->Initialize())
	{
		Simulation->Runloop();
	}
	Simulation->Shutdown();
	return 0;
}
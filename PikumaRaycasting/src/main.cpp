#include "display.h"

#include <SDL.h>
#include <iostream>

Display display;
bool isRunning = true;
int prevFrameTime = 0;

void ProcessInput()
{
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type)
	{
	case SDL_QUIT:
		isRunning = false;
		break;
	case SDL_KEYDOWN:
		if (event.key.keysym.sym == SDLK_ESCAPE)
			isRunning = false;
		break;
	}
}

void Setup()
{
	display.colorBuffer = std::make_unique<uint32_t[]>(display.windowWidth * display.windowHeight);

	display.colorBufferTexture = SDL_CreateTexture(
		display.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
		display.windowWidth, display.windowHeight);
}

void Update()
{
	// Frame rate limiting
	int timeToWait = display.frameTargetTime - (SDL_GetTicks() - prevFrameTime);
	if (timeToWait > 0 && timeToWait <= display.frameTargetTime)
	{
		SDL_Delay(timeToWait);
	}
	prevFrameTime = SDL_GetTicks();
}

void Render()
{
	display.ClearColorBuffer(0xFF000000);

	// TODO: raycasting rendering goes here

	display.RenderColorBuffer();
	SDL_RenderPresent(display.renderer);
}

int main(int argc, char* argv[])
{
	isRunning = display.InitWindow();

	Setup();

	while (isRunning)
	{
		ProcessInput();
		Update();
		Render();
	}

	display.DestroyWindow();

	std::cout << "Application closed successfully!" << std::endl;
	return 0;
}

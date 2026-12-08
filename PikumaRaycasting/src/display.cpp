#include "display.h"

#include <cmath>

bool Display::InitWindow()
{
	// Init SDL
	{
		std::cout << "Initializing SDL..." << std::endl;

		if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
		{
			std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
			return false;
		}
	}

	// Create SDL window
	{
		std::cout << "Creating SDL window..." << std::endl;

		window = SDL_CreateWindow("Raycasting",
			SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
			windowWidth, windowHeight, SDL_WINDOW_BORDERLESS);

		if (!window)
		{
			std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
			SDL_Quit();
			return false;
		}
	}

	// Create SDL renderer
	{
		renderer = SDL_CreateRenderer(window, -1,
			SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	}

	return true;
}

void Display::DestroyWindow()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Display::RenderColorBuffer()
{
	SDL_UpdateTexture(
		colorBufferTexture, NULL, colorBuffer.get(), windowWidth * sizeof(uint32_t));
	SDL_RenderCopy(renderer, colorBufferTexture, NULL, NULL);
}

void Display::ClearColorBuffer(uint32_t color)
{
	for (int y = 0; y < windowHeight; ++y)
	{
		for (int x = 0; x < windowWidth; ++x)
		{
			colorBuffer[windowWidth * y + x] = color;
		}
	}
}

void Display::DrawPixel(int x, int y, uint32_t color)
{
	if (x >= 0 && x < windowWidth && y >= 0 && y < windowHeight)
		colorBuffer[y * windowWidth + x] = color;
}

void Display::DrawRectangle(int x, int y, int w, int h, uint32_t color)
{
	for (int i = 0; i < w; ++i)
	{
		for (int j = 0; j < h; ++j)
		{
			DrawPixel(x + i, y + j, color);
		}
	}
}

void Display::DrawLine(int x0, int y0, int x1, int y1, uint32_t color)
{
	int deltaX = x1 - x0;
	int deltaY = y1 - y0;

	int longestSideLength = (std::abs(deltaX) >= std::abs(deltaY)) ? std::abs(deltaX) : std::abs(deltaY);

	if (longestSideLength == 0)
	{
		DrawPixel(x0, y0, color);
		return;
	}

	float xInc = deltaX / static_cast<float>(longestSideLength);
	float yInc = deltaY / static_cast<float>(longestSideLength);

	float currentX = static_cast<float>(x0);
	float currentY = static_cast<float>(y0);

	for (int i = 0; i <= longestSideLength; ++i)
	{
		DrawPixel(static_cast<int>(std::round(currentX)), static_cast<int>(std::round(currentY)), color);
		currentX += xInc;
		currentY += yInc;
	}
}

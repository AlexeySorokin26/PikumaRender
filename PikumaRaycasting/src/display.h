#pragma once

#include <SDL.h>

#include <memory>
#include <cstdint>
#include <iostream>

class Display {
public:
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	std::unique_ptr<uint32_t[]> colorBuffer;
	SDL_Texture* colorBufferTexture = nullptr;
	int windowWidth = 800;
	int windowHeight = 600;
	const int FPS = 30;
	const float frameTargetTime = (1000.0f / FPS);

public:
	bool InitWindow();
	void DestroyWindow();
	void RenderColorBuffer();
	void ClearColorBuffer(uint32_t color);
	void DrawPixel(int x, int y, uint32_t color);
	void DrawRectangle(int x, int y, int w, int h, uint32_t color);
	void DrawLine(int x0, int y0, int x1, int y1, uint32_t color);
};

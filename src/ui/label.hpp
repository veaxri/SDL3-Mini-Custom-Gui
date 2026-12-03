#pragma once

namespace UI
{
	//This should only be used inside rendering loop.
	void DisplayText(SDL_Renderer* renderer, std::string text, float x, float y, float size, SDL_Color color = {255, 255, 255, 255});
}
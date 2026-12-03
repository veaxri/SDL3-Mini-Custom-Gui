#include "../core/application.hpp"
#include "label.hpp"

namespace UI
{
	void DisplayText(SDL_Renderer* renderer, std::string text, float x, float y, float size, SDL_Color color)
	{
		TTF_Font* font = TTF_OpenFont("../assets/fonts/Roboto-Regular.ttf", size);
		SDL_Surface* textSurface = TTF_RenderText_Blended(font, text.c_str(), 0, color);
		SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
		SDL_FRect rect = { x, y + 40, (float)textSurface->w, (float)textSurface->h };
		SDL_RenderTexture(renderer, textTexture, nullptr, &rect);
		SDL_DestroyTexture(textTexture);
		SDL_DestroySurface(textSurface);
		TTF_CloseFont(font);
	}
}
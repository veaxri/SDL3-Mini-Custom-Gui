#pragma once

namespace UI
{
	class Titlebar
	{
	public:
		Titlebar();
		~Titlebar();

		void Initialize(SDL_Window* window);
		void UpdateOnResize(SDL_Window* window);
		void Render(SDL_Renderer* renderer);
		void SetText(std::string text);
		void MouseMove(SDL_Event* event);
		void MouseButtonDown();
		void MouseButtonUp();
		void MouseLeftWindow();

	private:
		bool m_CloseButtonHovered = false;
		bool m_MaximizeButtonHovered = false;
		bool m_MinimizeButtonHovered = false;

		bool m_CloseButtonDown = false;
		bool m_MaximizeButtonDown = false;
		bool m_MinimizeButtonDown = false;

		SDL_FRect m_CloseButtonRect = { 750.0f, 0.0f, 50.0f, 45.0f };
		SDL_FRect m_MaximizeButtonRect = { 700.0f, 0.0f, 50.0f, 45.0f };
		SDL_FRect m_MinimizeButtonRect = { 650.0f, 0.0f, 50.0f, 45.0f };

		std::string m_TitleText = "";
		TTF_Font* m_TitleFont = nullptr;
		SDL_FRect m_TitleRect = {};
		SDL_Surface* m_TitleSurface = nullptr;
		SDL_Texture* m_TitleTexture = nullptr;
		SDL_Color m_TitleTextColor = { 255, 255, 255, 255 };
		SDL_FRect m_TitlebarRect = { 0.0f, 0.0f, 800.0f, 45.0f };

		SDL_FRect m_ApplicationIconRect = { 10, 11, 25, 25 };
		SDL_Surface* m_ApplicationIconSurface = nullptr;
		SDL_Texture* m_ApplicationIconTexture = nullptr;

		SDL_FRect m_CloseImageRect = { 759.0f, 8.0f, 30.0f, 30.0f };
		SDL_Surface* m_CloseImageSurface = nullptr;
		SDL_Texture* m_CloseImageTexture = nullptr;

		SDL_FRect m_MaximizeImageRect = { 716.0f, 13.0f, 20.0f, 20.0f };
		SDL_Surface* m_MaximizeImageSurface = nullptr;
		SDL_Texture* m_MaximizeImageTexture = nullptr;

		SDL_FRect m_MinimizeImageRect = { 664.0f, 12.0f, 22.5f, 25.0f };
		SDL_Surface* m_MinimizeImageSurface = nullptr;
		SDL_Texture* m_MinimizeImageTexture = nullptr;
	};
}
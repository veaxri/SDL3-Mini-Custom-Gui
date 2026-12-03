#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>

#include <iostream>
#include <dwmapi.h>

#include "../ui/titlebar.hpp"
#include "../ui/label.hpp"

#pragma comment(lib, "Dwmapi.lib")

namespace Workspace
{
	class Application
	{
	public:
		Application(std::string title);

		bool Initialize();
		void Start();
		void Shutdown();
		SDL_Window* GetWindow();
		SDL_Renderer* GetRenderer();
		HWND GetWindowHandle();

	private:
		bool m_Running = false;
		std::string m_Title = "";
		SDL_Window* m_Window = nullptr;
		SDL_Renderer* m_Renderer = nullptr;

		UI::Titlebar m_Titlebar;

		void HandleEvent();
		void Render();
	};
}
#include "application.hpp"

SDL_Event event{};
HWND windowHandle = nullptr;

extern int width, height;

namespace Workspace
{
	Application::Application(std::string title) : m_Title(title) {};
	
	bool Application::Initialize()
	{
		if (!SDL_Init(SDL_INIT_VIDEO) || !TTF_Init())
		{
			std::cerr << "Initialization failed\n";
			return false;
		}
		return true;
	}

	void Application::Start()
	{
		SDL_WindowFlags flags = SDL_WINDOW_BORDERLESS | SDL_WINDOW_RESIZABLE;
		m_Window = SDL_CreateWindow(m_Title.c_str(), 800, 640, flags);
		SDL_SetWindowMinimumSize(m_Window, 800, 640);
		m_Renderer = SDL_CreateRenderer(m_Window, "opengl");
		SDL_SetRenderVSync(m_Renderer, 1);

		windowHandle = (HWND)SDL_GetPointerProperty(
			SDL_GetWindowProperties(m_Window),
			SDL_PROP_WINDOW_WIN32_HWND_POINTER,
			nullptr
		);

		DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_ROUND;
		DwmSetWindowAttribute(
			windowHandle, DWMWA_WINDOW_CORNER_PREFERENCE,
			&preference, sizeof(preference)
		);

		m_Titlebar.Initialize(m_Window);
		m_Titlebar.SetText(m_Title);

		m_Running = true;
		while (m_Running)
		{
			HandleEvent();
			Render();
		}
	}

	void Application::HandleEvent()
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_EVENT_QUIT:
				m_Running = false;
				break;

			case SDL_EVENT_WINDOW_RESIZED:
				m_Titlebar.UpdateOnResize(m_Window);
				break;

			case SDL_EVENT_MOUSE_MOTION:
				m_Titlebar.MouseMove(&event);
				break;

			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				m_Titlebar.MouseButtonDown();
				break;

			case SDL_EVENT_MOUSE_BUTTON_UP:
				m_Titlebar.MouseButtonUp();
				break;

			case SDL_EVENT_WINDOW_MOUSE_LEAVE:
				m_Titlebar.MouseLeftWindow();
				break;
			}
		}
	}

	void Application::Render()
	{
		SDL_SetRenderDrawColor(m_Renderer, 25, 25, 25, 255);
		SDL_RenderClear(m_Renderer);

		m_Titlebar.Render(m_Renderer);
		UI::DisplayText(m_Renderer, "triangle omgg", 20.0f, 20.0f, 24.0f);

		SDL_Vertex vertices[3];

		float centerX = width / 2.0f - 400.0f;
		float centerY = height / 2.0f - 320.0f;

		vertices[0].position = { 400 + centerX, 180 + centerY };
		vertices[0].color = { 1.0f, 0.25f, 0.25f, 1.0f };

		vertices[1].position = { 200 + centerX, 480 + centerY };
		vertices[1].color = { 0.25f, 1.0f, 0.25f, 1.0f };

		vertices[2].position = { 600 + centerX, 480 + centerY };
		vertices[2].color = { 0.25f, 0.25f, 1.0f, 1.0f };

		SDL_RenderGeometry(m_Renderer, nullptr, vertices, 3, nullptr, 0);

		SDL_RenderPresent(m_Renderer);
	}

	SDL_Window* Application::GetWindow()
	{
		if (m_Window) return m_Window;
	}

	SDL_Renderer* Application::GetRenderer()
	{
		if (m_Renderer) return m_Renderer;
	}

	HWND Application::GetWindowHandle()
	{
		if (windowHandle) return windowHandle;
	}

	void Application::Shutdown()
	{
		if (m_Renderer)
		{
			SDL_DestroyRenderer(m_Renderer);
			m_Renderer = nullptr;
		}

		if (m_Window)
		{
			SDL_DestroyWindow(m_Window);
			m_Window = nullptr;
		}

		TTF_Quit();
		SDL_Quit();
		exit(0);
	}
}
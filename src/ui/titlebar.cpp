#include "../core/application.hpp"
#include "titlebar.hpp"

int width = 800, height = 640;
float mouseX = 0, mouseY = 0;

extern Workspace::Application application;

static SDL_HitTestResult SDLCALL WindowHitTest(SDL_Window* window, const SDL_Point* point, void* data)
{
	const int border = 4;
	int buttonsStart = width - (50.0f * 3.0f);
	bool left = point->x < border;
	bool right = point->x >= width - border;
	bool top = point->y < border;
	bool bottom = point->y >= height - border;

	if (top && left) return SDL_HITTEST_RESIZE_TOPLEFT;
	if (top && right) return SDL_HITTEST_RESIZE_TOPRIGHT;
	if (bottom && left) return SDL_HITTEST_RESIZE_BOTTOMLEFT;
	if (bottom && right) return SDL_HITTEST_RESIZE_BOTTOMRIGHT;
	if (left) return SDL_HITTEST_RESIZE_LEFT;
	if (right) return SDL_HITTEST_RESIZE_RIGHT;
	if (top) return SDL_HITTEST_RESIZE_TOP;
	if (bottom) return SDL_HITTEST_RESIZE_BOTTOM;
	if (point->x > buttonsStart) return SDL_HITTEST_NORMAL;
	if (point->y < 45) return SDL_HITTEST_DRAGGABLE;

	return SDL_HITTEST_NORMAL;
}

namespace UI
{
	Titlebar::Titlebar() = default;
	Titlebar::~Titlebar() = default;

	void Titlebar::Initialize(SDL_Window* window)
	{
		m_ApplicationIconSurface = IMG_Load("../assets/icons/ApplicationIcon.jpg");
		m_ApplicationIconTexture = SDL_CreateTextureFromSurface(application.GetRenderer(), m_ApplicationIconSurface);
		SDL_DestroySurface(m_ApplicationIconSurface);
		m_ApplicationIconSurface = nullptr;

		m_CloseImageSurface = IMG_Load("../assets/icons/CloseButton.png");
		m_CloseImageTexture = SDL_CreateTextureFromSurface(application.GetRenderer(), m_CloseImageSurface);
		SDL_DestroySurface(m_CloseImageSurface);
		m_CloseImageSurface = nullptr;

		m_MinimizeImageSurface = IMG_Load("../assets/icons/minus.png");
		m_MinimizeImageTexture = SDL_CreateTextureFromSurface(application.GetRenderer(), m_MinimizeImageSurface);
		SDL_DestroySurface(m_MinimizeImageSurface);
		m_MinimizeImageSurface = nullptr;

		SDL_SetWindowHitTest(window, WindowHitTest, nullptr);
	}

	void Titlebar::Render(SDL_Renderer* renderer)
	{
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderFillRect(renderer, &m_TitlebarRect);
		m_TitleFont = TTF_OpenFont("../assets/fonts/Roboto-Regular.ttf", 20.0f);

		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		if (m_CloseButtonDown)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 128);
		else if (m_CloseButtonHovered)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 64);
		else
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 0);
		SDL_RenderFillRect(renderer, &m_CloseButtonRect);

		if (m_MaximizeButtonDown)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 128);
		else if (m_MaximizeButtonHovered)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 64);
		else
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 0);
		SDL_RenderFillRect(renderer, &m_MaximizeButtonRect);

		if (m_MinimizeButtonDown)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 128);
		else if (m_MinimizeButtonHovered)
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 64);
		else
			SDL_SetRenderDrawColor(renderer, 128, 128, 128, 0);
		SDL_RenderFillRect(renderer, &m_MinimizeButtonRect);

		SDL_RenderTexture(renderer, m_ApplicationIconTexture, nullptr, &m_ApplicationIconRect);
		SDL_RenderTexture(renderer, m_CloseImageTexture, nullptr, &m_CloseImageRect);

		if (SDL_GetWindowFlags(application.GetWindow()) & SDL_WINDOW_MAXIMIZED)
			m_MaximizeImageSurface = IMG_Load("../assets/icons/RestoreButton.png");
		else
			m_MaximizeImageSurface = IMG_Load("../assets/icons/MaximizeButton.png");
		m_MaximizeImageTexture = SDL_CreateTextureFromSurface(renderer, m_MaximizeImageSurface);
		SDL_RenderTexture(renderer, m_MaximizeImageTexture, nullptr, &m_MaximizeImageRect);
		SDL_DestroySurface(m_MaximizeImageSurface);

		SDL_RenderTexture(renderer, m_MinimizeImageTexture, nullptr, &m_MinimizeImageRect);

		m_TitleSurface = TTF_RenderText_Blended(m_TitleFont, m_TitleText.c_str(), 0, m_TitleTextColor);
		m_TitleTexture = SDL_CreateTextureFromSurface(renderer, m_TitleSurface);
		m_TitleRect = { ((float)width - 200.0f) / 2.0f, 11.0f, (float)m_TitleSurface->w, (float)m_TitleSurface->h};
		SDL_RenderTexture(renderer, m_TitleTexture, nullptr, &m_TitleRect);
		SDL_DestroyTexture(m_TitleTexture);
		SDL_DestroySurface(m_TitleSurface);
		TTF_CloseFont(m_TitleFont);
	}

	void Titlebar::UpdateOnResize(SDL_Window* window)
	{
		SDL_GetWindowSize(window, &width, &height);
		m_CloseButtonRect.x = (float)width - 50.0f;
		m_CloseImageRect.x = (float)width - 41.0f;

		m_MaximizeButtonRect.x = (float)width - 100.0f;
		m_MaximizeImageRect.x = (float)width - 84.0f;

		m_MinimizeButtonRect.x = (float)width - 150.0f;
		m_MinimizeImageRect.x = (float)width - 136.0f;

		m_TitlebarRect.w = (float)width;
	}

	void Titlebar::SetText(std::string text)
	{
		m_TitleText = text;
	}

	void Titlebar::MouseMove(SDL_Event* event)
	{
		mouseX = event->motion.x;
		mouseY = event->motion.y;

		m_CloseButtonHovered = mouseX >= m_CloseButtonRect.x && mouseX <= m_CloseButtonRect.x + m_CloseButtonRect.w &&
			mouseY >= m_CloseButtonRect.y && mouseY <= m_CloseButtonRect.y + m_CloseButtonRect.h;

		m_MaximizeButtonHovered = mouseX >= m_MaximizeButtonRect.x && mouseX <= m_MaximizeButtonRect.x + m_MaximizeButtonRect.w &&
			mouseY >= m_MaximizeButtonRect.y && mouseY <= m_MaximizeButtonRect.y + m_MaximizeButtonRect.h;

		m_MinimizeButtonHovered = mouseX >= m_MinimizeButtonRect.x && mouseX <= m_MinimizeButtonRect.x + m_MinimizeButtonRect.w &&
			mouseY >= m_MinimizeButtonRect.y && mouseY <= m_MinimizeButtonRect.y + m_MinimizeButtonRect.h;
	}

	void Titlebar::MouseButtonDown()
	{
		if (m_CloseButtonHovered) m_CloseButtonDown = true;
		if (m_MaximizeButtonHovered) m_MaximizeButtonDown = true;
		if (m_MinimizeButtonHovered) m_MinimizeButtonDown = true;
	}

	void Titlebar::MouseButtonUp()
	{
		if (m_CloseButtonDown)
		{
			application.Shutdown();
			SDL_DestroyTexture(m_ApplicationIconTexture);
			SDL_DestroyTexture(m_CloseImageTexture);
			m_CloseButtonDown = false;
		}

		if (m_MaximizeButtonDown)
		{
			
			if (SDL_GetWindowFlags(application.GetWindow()) & SDL_WINDOW_MAXIMIZED)
				SDL_RestoreWindow(application.GetWindow());
			else
				SDL_MaximizeWindow(application.GetWindow());
			m_MaximizeButtonDown = false;
		}

		if (m_MinimizeButtonDown)
		{
			SDL_MinimizeWindow(application.GetWindow());
			m_MinimizeButtonDown = false;
		}
	}

	void Titlebar::MouseLeftWindow()
	{
		m_CloseButtonHovered = false;
		m_MaximizeButtonHovered = false;
		m_MinimizeButtonHovered = false;
	}
}
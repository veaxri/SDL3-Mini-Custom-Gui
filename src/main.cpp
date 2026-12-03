#include "core/application.hpp"

Workspace::Application application("SDL3 Workspace");

int main(void)
{
	if (!application.Initialize())
		return 1;

	application.Start();
	return 0;
}
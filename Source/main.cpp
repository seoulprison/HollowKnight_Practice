#include <memory>

#include "Core/Game.h"

int main()
{
	// Game은 텍스처/사운드 등 멤버가 많아서 스택 대신 힙에 만든다.
	auto game = std::make_unique<Game>();

	if (!game->Init())
	{
		return -1;
	}

	game->Run();
	return 0;
}

#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Knight.h"

using namespace sf;

class BattleUI
{public: 
	BattleUI();
	RectangleShape HealthBar;
	RectangleShape SoulBar;
	RectangleShape MaxSoulBar;

	void Render(RenderWindow& window, Knight& knight);
};


#include <iostream>
#include <SFML/Graphics.hpp>
#include "Hornet.h"
#include "Knight.h"
#include "BattleUI.h"
using namespace std;
using namespace sf;

Knight knight(100.f, 620.f);
Hornet hornet(950.f, 620.f);
BattleUI battleui;

enum class GameState
{
	InBattle,
	Victory,
	Defeat
};

int main()
{
	//메인 화면이 켜지고 꺼질때 까지 루프
	sf::RenderWindow window(sf::VideoMode({1280, 720}), "HollowKnight");
	window.setFramerateLimit(60);

	//시계 시작
	Clock clock;
	
	//현재 게임 상태 변수
	GameState gamestate;
	gamestate = GameState::InBattle;
	
	//메인 루프
	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();	
		}

		if (gamestate == GameState::InBattle)
		{
			knight.Update(deltaTime, hornet);
			hornet.Update(deltaTime, knight.GetPosition(), knight.IsInAir());
			if (knight.isKnightAlive() == false)
			{
				gamestate = GameState::Defeat;
			}
			else if (knight.isKnightAlive() == true && hornet.isHornetAlive() == false)
			{
				gamestate = GameState::Victory;
			}
		}
		if (gamestate == GameState::Defeat || gamestate == GameState::Victory)
		{
			if (Keyboard::isKeyPressed(Keyboard::Key::R))
			{
				hornet.HornetReset(950.f, 620.f);
				knight.Reset(100.f, 620.f);
				gamestate = GameState::InBattle;
			}
		}

		//렌더링
		window.clear(Color::Black);

		knight.Render(window);
		hornet.Render(window);
		battleui.Render(window, knight);

		window.display();
	}
	return 0;
}
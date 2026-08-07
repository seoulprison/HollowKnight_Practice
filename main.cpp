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
	MainMenu,
	InBattle,
	Victory,
	Defeat,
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
	gamestate = GameState::MainMenu;

	//폰트를 위한 함수
	Font menuFont;
	Text titleText(menuFont);
	Text startText(menuFont);

	menuFont.openFromFile("Assets/Font/TrajanPro-Regular.ttf");

	titleText.setString("HOLLOW KNIGHT");
	titleText.setCharacterSize(56);
	titleText.setFillColor(Color::White);
	titleText.setPosition(Vector2f(390.f, 220.f));

	startText.setString("PRESS ENTER TO START");
	startText.setCharacterSize(30);
	startText.setFillColor(Color::White);
	startText.setPosition(Vector2f(390.f, 110.f));

	
	//메인 루프
	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();	
		}

		//현재 게임상태가 메인메뉴일때
		if (gamestate == GameState::MainMenu)
		{
			if (Keyboard::isKeyPressed(Keyboard::Key::Enter))
			{
				knight.Reset(100.f, 620.f);
				hornet.HornetReset(950.f, 620.f);

				gamestate = GameState::InBattle;
			}

			if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
			{
				window.close();
			}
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

		if (gamestate == GameState::MainMenu)
		{
			window.draw(titleText);
			window.draw(startText);
		}

		window.display();
	}
	return 0;
}
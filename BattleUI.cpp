#include "BattleUI.h"
#include "Knight.h"
#include <iostream>

using namespace std;
using namespace sf;

BattleUI::BattleUI()
{
	//일반 체력 바
	HealthBar.setSize(Vector2f(18.f, 18.f));
	HealthBar.setFillColor(Color::White);
	HealthBar.setPosition(Vector2f(30.f, 25.f));

	//영혼 바
	SoulBar.setSize(Vector2f(150.f, 15.f));
	SoulBar.setFillColor(Color::Blue);
	SoulBar.setPosition(Vector2f(30.f, 55.f));

	//최대 영혼 바
	MaxSoulBar.setSize(Vector2f(150.f, 15.f));
	MaxSoulBar.setFillColor(Color::White);
	MaxSoulBar.setPosition(Vector2f(30.f, 55.f));
}

void BattleUI::Render(RenderWindow& window, Knight& knight)
{
	int knighthp = knight.knighthealth();
	float knightMaxSouls = knight.knightMaxSoul();
	float knightSouls = (knight.knightsoul() / knight.knightMaxSoul()) * 150.f;
	
	window.draw(MaxSoulBar);
		
	for (int i = 1; i <= 6; i++)
	{
		if (i <= knighthp)
		{
			HealthBar.setFillColor(Color::White);
		}
		else
		{
			HealthBar.setFillColor(Color::Red);
		}
		HealthBar.setPosition(Vector2f(30.f + 20.f * (i - 1), 25.f));
		window.draw(HealthBar);
	}
	SoulBar.setSize(Vector2f(knightSouls, 15.f));
	window.draw(SoulBar);
	
	
}

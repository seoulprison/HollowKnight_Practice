#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "Knight/Knight.h"
#include "Shade/Shade.h"

class BattleUI
{
private:
	//HUD
	sf::Texture HudTexture;
	sf::Texture BrokenHudTexture;

	sf::Sprite HudSprite;
	sf::Sprite BrokenHudSprite;

	// 소울 UI
	sf::Texture soulOrbTexture;
	sf::Texture soulGlowTexture;

	sf::Sprite soulOrbSprite;
	sf::Sprite soulGlowSprite;

	sf::CircleShape soulEmptyBackground;

	// 체력 애니메이션 프레임
	std::vector<sf::Texture> healthIdleFrames;
	std::vector<sf::Texture> healthBreakFrames;
	std::vector<sf::Texture> healthRefillFrames;

	enum class HealthEffectState
	{
		None,
		Break,
		Refill
	};

	HealthEffectState healthEffectState =
		HealthEffectState::None;

	// 이전 프레임의 기사 체력
	int previousHealth = -1;

	// 현재 Break 또는 Refill이 재생되는 가면 번호
	int effectMaskIndex = -1;

	std::size_t idleFrame = 0;
	std::size_t effectFrame = 0;

	sf::Clock idleClock;
	sf::Clock effectClock;

	float idleFrameDuration = 0.08f;
	float effectFrameDuration = 0.08f;

	bool LoadFrames(
		std::vector<sf::Texture>& frames,
		const std::string& folderPath,
		const std::string& filePrefix,
		int frameCount);

	void UpdateHealthAnimation(int currentHealth);

	void RenderHealth(
		sf::RenderWindow& window,
		int currentHealth);

	void RenderSoul(
		sf::RenderWindow& window,
		Knight& knight);

	void RenderHUD(
		sf::RenderWindow& window,
		Knight& knight,
		Shade& shade
	);

public:
	BattleUI();

	void Render(
		sf::RenderWindow& window,
		Knight& knight,
		Shade& shade,
		bool shadeExists);
};
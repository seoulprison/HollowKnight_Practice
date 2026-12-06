#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "Knight.h"
#include "Shade.h"

using namespace sf;

class BattleUI
{
private:
	//HUD
	Texture HudTexture;
	Texture BrokenHudTexture;

	Sprite HudSprite;
	Sprite BrokenHudSprite;

	// 소울 UI
	Texture soulOrbTexture;
	Texture soulGlowTexture;

	Sprite soulOrbSprite;
	Sprite soulGlowSprite;

	CircleShape soulEmptyBackground;

	// 체력 애니메이션 프레임
	std::vector<Texture> healthIdleFrames;
	std::vector<Texture> healthBreakFrames;
	std::vector<Texture> healthRefillFrames;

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

	Clock idleClock;
	Clock effectClock;

	float idleFrameDuration = 0.08f;
	float effectFrameDuration = 0.08f;

	bool LoadFrames(
		std::vector<Texture>& frames,
		const std::string& folderPath,
		const std::string& filePrefix,
		int frameCount);

	void UpdateHealthAnimation(int currentHealth);

	void RenderHealth(
		RenderWindow& window,
		int currentHealth);

	void RenderSoul(
		RenderWindow& window,
		Knight& knight);

	void RenderHUD(
		RenderWindow& window,
		Knight& knight,
		Shade& shade
	);

public:
	BattleUI();

	void Render(
		RenderWindow& window,
		Knight& knight,
		Shade& shade,
		bool shadeExists);
};
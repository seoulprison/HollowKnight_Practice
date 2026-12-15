#include "UI/BattleUI.h"
#include "Knight/Knight.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;
using namespace sf;

BattleUI::BattleUI()
	: soulOrbSprite(soulOrbTexture),
	soulGlowSprite(soulGlowTexture),
	HudSprite(HudTexture),
	BrokenHudSprite(BrokenHudTexture)
{
	//HUD 로드
	if (!HudTexture.loadFromFile(
		"Assets/HollowKnihgtanimation/Knight_Sprite/HUD/"
		"HUD_FullSoul.png"))
	{
		cout << "HUD로드 실패" << endl;
	}
	
	//Broken HUD 로드
	if (!BrokenHudTexture.loadFromFile(
		"Assets/HollowKnihgtanimation/Knight_Sprite/HUD/"
		"HUD_BrokenSoul.png"))
	{
		cout << "Broken HUD 로드 실패" << endl;
	}

	HudSprite.setTexture(HudTexture, true);
	BrokenHudSprite.setTexture(BrokenHudTexture, true);
	
	// 
	// 소울 오브 로드
	if (!soulOrbTexture.loadFromFile(
		"Assets/Inventory & UI/"
		"soul_orb_full_v020000.png"))
	{
		cout << "소울 오브 로드 실패" << endl;
	}

	if (!soulGlowTexture.loadFromFile(
		"Assets/Inventory & UI/"
		"soul_orb_glow0015.png"))
	{
		cout << "소울 글로우 로드 실패" << endl;
	}

	soulOrbSprite.setTexture(
		soulOrbTexture,
		true);

	soulGlowSprite.setTexture(
		soulGlowTexture,
		true);

	float soulScale = 0.62f;

	soulOrbSprite.setScale(
		Vector2f(soulScale, soulScale));

	soulGlowSprite.setScale(
		Vector2f(soulScale, soulScale));

	// 빈 소울 오브 배경
	soulEmptyBackground.setRadius(37.f);

	soulEmptyBackground.setOrigin(
		Vector2f(37.f, 37.f));

	soulEmptyBackground.setPosition(
		Vector2f(66.f, 65.f));

	soulEmptyBackground.setFillColor(
		Color(25, 25, 35));

	soulEmptyBackground.setOutlineColor(
		Color(160, 160, 175));

	soulEmptyBackground.setOutlineThickness(2.f);

	// 체력 Idle 45프레임
	if (!LoadFrames(
		healthIdleFrames,
		"Assets/HollowKnihgtanimation/"
		"Knight_Sprite/Knight_Health",
		"Health Idle",
		45))
	{
		cout << "Health Idle 로드 실패" << endl;
	}

	// 체력 Break 6프레임
	if (!LoadFrames(
		healthBreakFrames,
		"Assets/HollowKnihgtanimation/"
		"Knight_Sprite/Knight_Health_Break",
		"Health Break",
		6))
	{
		cout << "Health Break 로드 실패" << endl;
	}

	// 체력 Refill 6프레임
	if (!LoadFrames(
		healthRefillFrames,
		"Assets/HollowKnihgtanimation/"
		"Knight_Sprite/Knight_Health_refill",
		"Health Refill",
		6))
	{
		cout << "Health Refill 로드 실패" << endl;
	}
}
bool BattleUI::LoadFrames(
	std::vector<Texture>& frames,
	const std::string& folderPath,
	const std::string& filePrefix,
	int frameCount)
{
	frames.clear();
	frames.reserve(frameCount);

	for (int i = 0; i < frameCount; i++)
	{
		std::ostringstream fileName;

		fileName
			<< folderPath
			<< "/"
			<< filePrefix
			<< "_"
			<< std::setw(3)
			<< std::setfill('0')
			<< i
			<< ".png";

		frames.emplace_back();

		if (!frames.back().loadFromFile(
			fileName.str()))
		{
			cout
				<< "HUD 프레임 로드 실패: "
				<< fileName.str()
				<< endl;

			frames.pop_back();
			return false;
		}
	}

	return true;
}

void BattleUI::UpdateHealthAnimation(
	int currentHealth)
{
	// 최초 실행 시 현재 체력을 기준으로 설정
	if (previousHealth < 0)
	{
		previousHealth = currentHealth;
	}

	// 체력이 감소함
	if (currentHealth < previousHealth)
	{
		healthEffectState =
			HealthEffectState::Break;

		// 사라지는 가면 번호
		effectMaskIndex =
			previousHealth - 1;

		effectFrame = 0;
		effectClock.restart();
	}
	// 체력이 증가함
	else if (currentHealth > previousHealth)
	{
		healthEffectState =
			HealthEffectState::Refill;

		// 새로 생성되는 가면 번호
		effectMaskIndex =
			currentHealth - 1;

		effectFrame = 0;
		effectClock.restart();
	}

	previousHealth = currentHealth;

	// 모든 살아 있는 가면의 Idle 애니메이션
	if (!healthIdleFrames.empty() &&
		idleClock.getElapsedTime().asSeconds()
		>= idleFrameDuration)
	{
		idleFrame++;

		if (idleFrame >= healthIdleFrames.size())
		{
			idleFrame = 0;
		}

		idleClock.restart();
	}

	// Break 또는 Refill 애니메이션
	if (healthEffectState !=
		HealthEffectState::None)
	{
		const std::vector<Texture>* effectFrames =
			nullptr;

		if (healthEffectState ==
			HealthEffectState::Break)
		{
			effectFrames = &healthBreakFrames;
		}
		else
		{
			effectFrames = &healthRefillFrames;
		}

		if (effectFrames->empty())
		{
			healthEffectState =
				HealthEffectState::None;

			return;
		}

		float elapsed =
			effectClock
			.getElapsedTime()
			.asSeconds();

		effectFrame =
			static_cast<std::size_t>(
				elapsed / effectFrameDuration);

		if (effectFrame >= effectFrames->size())
		{
			healthEffectState =
				HealthEffectState::None;

			effectMaskIndex = -1;
			effectFrame = 0;
		}
	}
}

void BattleUI::RenderHealth(
	RenderWindow& window,
	int currentHealth)
{
	if (healthIdleFrames.empty())
	{
		return;
	}

	const int maximumHealth = 5;

	float startX = 126.f;
	float startY = 57.f;
	float spacing = 36.f;
	float maskScale = 0.5f;

	for (int i = 0; i < maximumHealth; i++)
	{
		bool drawEffect = healthEffectState != HealthEffectState::None && i == effectMaskIndex;

		// 현재 가면에 Break/Refill 출력
		if (drawEffect)
		{
			const std::vector<Texture>* effectFrames = nullptr;

			if (healthEffectState == HealthEffectState::Break)
			{
				effectFrames = &healthBreakFrames;
			}
			else
			{
				effectFrames = &healthRefillFrames;
			}

			if (!effectFrames->empty() && effectFrame < effectFrames->size())
			{
				Sprite effectSprite((*effectFrames)[effectFrame]);

				effectSprite.setScale(
					Vector2f(
						maskScale,
						maskScale));

				effectSprite.setPosition(
					Vector2f(
						startX + spacing * i,
						startY));

				window.draw(effectSprite);
			}

			continue;
		}

		// 살아 있는 체력만 Idle 가면 출력
		if (i < currentHealth)
		{
			Sprite idleSprite(
				healthIdleFrames[idleFrame]);

			idleSprite.setScale(
				Vector2f(
					maskScale,
					maskScale));

			idleSprite.setPosition(
				Vector2f(
					startX + spacing * i,
					startY));

			window.draw(idleSprite);
		}
	}
}

void BattleUI::RenderSoul(
	RenderWindow& window,
	Knight& knight)
{
	float currentSoul =
		knight.knightsoul();

	const float uiMaximumSoul = 99.f; 

	float soulRatio = 0.f;

	if (uiMaximumSoul > 0.f)
	{
		soulRatio =
			currentSoul / uiMaximumSoul;
	}

	soulRatio = std::clamp(
		soulRatio,
		0.f,
		1.f);

	const int textureWidth = 130;
	const int textureHeight = 125;

	int visibleHeight =
		static_cast<int>(
			textureHeight * soulRatio);

	int cropTop =
		textureHeight - visibleHeight;

	float soulScale = 0.62f;

	float orbX = 61.f;
	float orbY = 48.f;

	//window.draw(soulEmptyBackground);

	if (visibleHeight <= 0)
	{
		return;
	}

	IntRect soulRect(
		Vector2i(0, cropTop),
		Vector2i(
			textureWidth,
			visibleHeight));

	soulOrbSprite.setTextureRect(soulRect);
	soulGlowSprite.setTextureRect(soulRect);

	float croppedScreenY =
		cropTop * soulScale;

	soulOrbSprite.setPosition(
		Vector2f(
			orbX,
			orbY + croppedScreenY));

	soulGlowSprite.setPosition(
		Vector2f(
			orbX,
			orbY + croppedScreenY));

	window.draw(soulOrbSprite);

	soulGlowSprite.setColor(
		Color(255, 255, 255, 120));

	window.draw(soulGlowSprite);
}

void BattleUI::RenderHUD(RenderWindow& window, Knight& knight, Shade& shade)
{
	HudSprite.setScale(Vector2f(0.7f, 0.7f));
	HudSprite.setPosition(Vector2f(25.f, 10.f));

	BrokenHudSprite.setScale(Vector2f(0.65f, 0.65f));
	BrokenHudSprite.setPosition(Vector2f(18.f, 16.f));

}


void BattleUI::Render(
	RenderWindow& window,
	Knight& knight,
	Shade& shade,
	bool shadeExists)
{
	int currentHealth =
		knight.knighthealth();

	if (shadeExists && shade.IsAlive())
	{
		window.draw(BrokenHudSprite);
	}
	else
	{
		window.draw(HudSprite);
	}

	UpdateHealthAnimation(currentHealth);

	RenderSoul(window, knight);
	RenderHealth(window, currentHealth);
	RenderHUD(window, knight, shade);
}
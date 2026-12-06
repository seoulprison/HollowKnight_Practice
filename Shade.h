#pragma once

#include <SFML/Graphics.hpp>

#include "ShadeAnimation.h"

using namespace sf;

class Shade
{
private:
	// 기사와 같은 크기의 피격 히트박스
	RectangleShape m_shape;

	// SFML 3 Sprite 생성을 위한 기본 Texture
	Texture shadeTexture;
	Sprite shadeSprite;

	ShadeAnimation shadeAnimation;

	bool m_isAlive;
	bool m_isDefeated;

	int m_hp;

	float m_speed;
	float m_spawnY;
	float m_hoverTime;

	Clock m_attackClock;
	float m_attackCooldown;

	Clock m_damageClock;
	float m_damageCooldown;

	void UpdateSpritePosition();

public:
	Shade(float startX, float startY);

	void Update(
		float deltaTime,
		const Vector2f& playerPos);

	void Render(RenderWindow& window);

	void TakeDamage();

	bool IsAlive() const;
	bool IsDefeated() const;

	bool CanDamageKnight() const;
	void RestartAttackCooldown();

	bool CanTakeDamage() const;
	void RestartDamageCooldown();

	FloatRect GetGlobalBounds() const;
	Vector2f GetPosition() const;

	void shadeReset(
		float startX,
		float startY);
};
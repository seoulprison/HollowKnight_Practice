#pragma once

#include <SFML/Graphics.hpp>

#include "Shade/ShadeAnimation.h"

class Shade
{
private:
	// 기사와 같은 크기의 피격 히트박스
	sf::RectangleShape m_shape;

	// SFML 3 Sprite 생성을 위한 기본 Texture
	sf::Texture shadeTexture;
	sf::Sprite shadeSprite;

	ShadeAnimation shadeAnimation;

	bool m_isAlive;
	bool m_isDefeated;

	int m_hp;

	float m_speed;
	float m_spawnY;
	float m_hoverTime;

	sf::Clock m_attackClock;
	float m_attackCooldown;

	sf::Clock m_damageClock;
	float m_damageCooldown;

	void UpdateSpritePosition();

public:
	Shade(float startX, float startY);

	void Update(
		float deltaTime,
		const sf::Vector2f& playerPos);

	void Render(sf::RenderWindow& window);

	void TakeDamage();

	bool IsAlive() const;
	bool IsDefeated() const;

	bool CanDamageKnight() const;
	void RestartAttackCooldown();

	bool CanTakeDamage() const;
	void RestartDamageCooldown();

	sf::FloatRect GetGlobalBounds() const;
	sf::Vector2f GetPosition() const;

	void shadeReset(
		float startX,
		float startY);
};
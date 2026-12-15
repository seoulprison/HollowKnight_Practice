#include "Shade/Shade.h"

#include <cmath>
#include <iostream>

using namespace sf;
using namespace std;

Shade::Shade(float startX, float startY)
	: shadeSprite(shadeTexture),
	m_isAlive(true),
	m_isDefeated(false),
	m_hp(3),
	m_speed(90.f),
	m_spawnY(startY),
	m_hoverTime(0.f),
	m_attackCooldown(1.f),
	m_damageCooldown(0.35f)
{
	// 기사와 같은 히트박스
	m_shape.setSize(
		Vector2f(40.f, 55.f));

	m_shape.setOrigin(
		Vector2f(0.f, 40.f));

	m_shape.setPosition(
		Vector2f(startX, startY));

	// 실제 게임에서는 히트박스를 숨김
	m_shape.setFillColor(
		Color::Transparent);

	m_shape.setOutlineColor(
		Color::Transparent);

	// 디버그할 때만 아래 두 줄 사용
	/*
	m_shape.setFillColor(
		Color(255, 0, 0, 80));

	m_shape.setOutlineColor(
		Color::Red);
	*/

	if (!shadeAnimation.LoadAppear(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/shade_appear",
		44))
	{
		cout << "Shade Appear 로드 실패" << endl;
	}

	if (!shadeAnimation.LoadIdle(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/Shade_Idle",
		12))
	{
		cout << "Shade Idle 로드 실패" << endl;
	}

	if (!shadeAnimation.LoadTurnToFly(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/Shade_Turn_To_Fly",
		9))
	{
		cout << "Shade TurnToFly 로드 실패" << endl;
	}

	if (!shadeAnimation.LoadFly(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/Shade_Fly",
		5))
	{
		cout << "Shade Fly 로드 실패" << endl;
	}

	if (!shadeAnimation.LoadTurnToIdle(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/Shade_TurnToIdle",
		16))
	{
		cout << "Shade TurnToIdle 로드 실패" << endl;
	}

	if (!shadeAnimation.LoadDeath(
		"Assets/HollowKnihgtanimation/"
		"Shade_Sprite/Shade_Death",
		12))
	{
		cout << "Shade Death 로드 실패" << endl;
	}

	shadeAnimation.Reset(shadeSprite);

	// 원본 프레임 크기 431x287
	// 실제 그림의 중심과 아래쪽을 기준으로 설정
	shadeSprite.setOrigin(
		Vector2f(215.5f, 232.f));

	shadeSprite.setScale(
		Vector2f(0.8f, 0.8f));

	UpdateSpritePosition();
}

void Shade::UpdateSpritePosition()
{
	Vector2f shadePosition =
		m_shape.getPosition();

	shadeSprite.setPosition(Vector2f(shadePosition.x + 20.f, shadePosition.y));
}

void Shade::Update(float deltaTime, const Vector2f& playerPos)
{
	if (m_isDefeated)
	{
		return;
	}

	shadeAnimation.Update(deltaTime, shadeSprite);

	ShadeAnimationState animationState = shadeAnimation.GetState();

	// 사망 애니메이션 완료
	if (animationState == ShadeAnimationState::Death)
	{
		if (shadeAnimation.IsFinished())
		{
			m_isDefeated = true;
		}

		UpdateSpritePosition();
		return;
	}

	// 등장 애니메이션 완료
	if (animationState ==
		ShadeAnimationState::Appear)
	{
		if (shadeAnimation.IsFinished())
		{
			shadeAnimation.SetState(ShadeAnimationState::Idle, shadeSprite);
		}

		UpdateSpritePosition();
		return;
	}

	// 이동 전환 애니메이션 완료
	if (animationState ==
		ShadeAnimationState::TurnToFly)
	{
		if (shadeAnimation.IsFinished())
		{
			shadeAnimation.SetState(
				ShadeAnimationState::Fly,
				shadeSprite);
		}

		UpdateSpritePosition();
		return;
	}

	// 정지 전환 애니메이션 완료
	if (animationState ==
		ShadeAnimationState::TurnToIdle)
	{
		if (shadeAnimation.IsFinished())
		{
			shadeAnimation.SetState(
				ShadeAnimationState::Idle,
				shadeSprite);
		}

		UpdateSpritePosition();
		return;
	}

	m_hoverTime += deltaTime;

	Vector2f shadePosition =
		m_shape.getPosition();

	float distanceX =
		playerPos.x - shadePosition.x;

	bool wantsToMove =
		std::abs(distanceX) > 55.f;

	if (wantsToMove)
	{
		if (animationState ==
			ShadeAnimationState::Idle)
		{
			shadeAnimation.SetState(
				ShadeAnimationState::TurnToFly,
				shadeSprite);
		}
		else if (animationState ==
			ShadeAnimationState::Fly)
		{
			if (distanceX > 0.f)
			{
				shadePosition.x +=
					m_speed * deltaTime;

				shadeSprite.setScale(
					Vector2f(-0.8f, 0.8f));
			}
			else
			{
				shadePosition.x -=
					m_speed * deltaTime;

				shadeSprite.setScale(
					Vector2f(0.8f, 0.8f));
			}
		}
	}
	else
	{
		if (animationState ==
			ShadeAnimationState::Fly)
		{
			shadeAnimation.SetState(
				ShadeAnimationState::TurnToIdle,
				shadeSprite);
		}
	}

	// 둥둥 떠 있는 움직임
	shadePosition.y =
		m_spawnY +
		std::sin(m_hoverTime * 3.f) * 12.f;

	m_shape.setPosition(shadePosition);

	UpdateSpritePosition();
}

void Shade::Render(RenderWindow& window)
{
	// Shade가 흡수되기 전까지 마지막 프레임 유지
	window.draw(shadeSprite);

	// 히트박스 디버그가 필요하면 사용
	// window.draw(m_shape);
}

void Shade::TakeDamage()
{
	if (!m_isAlive)
	{
		return;
	}

	m_hp--;

	if (m_hp <= 0)
	{
		m_isAlive = false;
		m_isDefeated = false;

		shadeAnimation.SetState(
			ShadeAnimationState::Death,
			shadeSprite);
	}
}

bool Shade::IsAlive() const
{
	return m_isAlive;
}

bool Shade::IsDefeated() const
{
	return m_isDefeated;
}

bool Shade::CanDamageKnight() const
{
	return m_isAlive &&
		m_attackClock
		.getElapsedTime()
		.asSeconds()
		>= m_attackCooldown;
}

void Shade::RestartAttackCooldown()
{
	m_attackClock.restart();
}

bool Shade::CanTakeDamage() const
{
	return m_isAlive &&
		m_damageClock
		.getElapsedTime()
		.asSeconds()
		>= m_damageCooldown;
}

void Shade::RestartDamageCooldown()
{
	m_damageClock.restart();
}

FloatRect Shade::GetGlobalBounds() const
{
	return m_shape.getGlobalBounds();
}

Vector2f Shade::GetPosition() const
{
	return m_shape.getPosition();
}

void Shade::shadeReset(
	float startX,
	float startY)
{
	m_isAlive = true;
	m_isDefeated = false;

	m_hp = 3;

	m_spawnY = startY;
	m_hoverTime = 0.f;

	m_attackClock.restart();
	m_damageClock.restart();

	m_shape.setSize(
		Vector2f(40.f, 55.f));

	m_shape.setOrigin(
		Vector2f(0.f, 40.f));

	m_shape.setPosition(
		Vector2f(startX, startY));

	shadeAnimation.Reset(shadeSprite);

	shadeSprite.setOrigin(
		Vector2f(215.5f, 232.f));

	shadeSprite.setScale(
		Vector2f(0.5f, 0.5f));

	UpdateSpritePosition();
}
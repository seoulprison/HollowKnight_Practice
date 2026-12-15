#include "Physics/GameInfo.h"


void GameInfo::SetPhysicsSimulate(bool Physics)
{
	m_PhysicsSimulate = Physics;
}

void GameInfo::SetGravityAccel(float Accel)
{
	m_GravityAccel = Accel;
}

void GameInfo::SetJumpVelocity(float JumpVelocity)
{
	m_JumpForce = JumpVelocity;
}

bool GameInfo::isRising() const
{
	return !m_Ground && m_VelocityY < 0.f;
}

bool GameInfo::isFalling() const
{
	return !m_Ground && m_VelocityY > 0.f;
}

void GameInfo::SetJumpForce(float jumpForce)
{
	m_JumpForce = jumpForce;
}

void GameInfo::SetGravity(float gravity)
{
	m_GravityAccel = gravity;
}

void GameInfo::Land()
{
	m_VelocityY = 0.f;
	m_VelocityX = 0.f;
	m_Ground = true;
}

void GameInfo::AirBone()
{
	m_VelocityY = 0.f;
	m_Ground = false;
}

bool GameInfo::isGrounded() const
{
	return m_Ground;
}

void GameInfo::CutJumpShort()
{
	if (!m_Ground && m_VelocityY < 0.f)
	{
		m_VelocityY *= 0.6f;
	}
}

void GameInfo::JumpWithDirection(float direction, float horizontalSpeed)
{
	if (m_PhysicsSimulate && m_Ground)
	{
		m_VelocityY = m_JumpForce;
		m_VelocityX = direction * horizontalSpeed;
		m_Ground = false;
	}
}


void GameInfo::UpdatePhysics(sf::RectangleShape& knight, float deltaTime)
{
	if (!m_PhysicsSimulate)
	{
		return;
	}

	if (!m_Ground)
	{
		m_VelocityY += m_GravityAccel * deltaTime;
	}

	knight.move(sf::Vector2f(m_VelocityX * deltaTime, m_VelocityY * deltaTime));

	sf::Vector2f pos = knight.getPosition();
	if (pos.y >= 620.f)
	{
		knight.setPosition(sf::Vector2f(pos.x, 620.f));
		m_VelocityY = 0.f;
		m_VelocityX = 0.f;
		m_Ground = true;
	}
}

void GameInfo::StopInAir()
{
	m_VelocityX = 0.f;
	m_VelocityY = 0.f;
	m_Ground = false;
}

void GameInfo::ApplyKnockback(float velocityX, float velocityY)
{
	m_VelocityX = velocityX;
	m_VelocityY = velocityY;

	// 지상에서 맞아도 공중으로 띄움
	m_Ground = false;
}

void GameInfo::StopHorizontalMovement()
{
	m_VelocityX = 0.f;
}

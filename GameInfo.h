#pragma once
#include <SFML/Graphics.hpp>

class GameInfo
{
protected:
	bool m_PhysicsSimulate = false; //물리법칙을 적용할 대상을 선택 기본적으로 false
	bool m_Ground = true; //지면은 기본적으로 True
	float m_GravityAccel = 1200.f; //중력가속도 임의 설정
	float m_VelocityY = 0.f;
	float m_VelocityX = 0.f;
	float m_JumpForce = -800.f; //뛰어오르는 속도 조정

public:
	void SetPhysicsSimulate(bool Physics);
	void SetGravityAccel(float Accel);
	void SetJumpVelocity(float JumpVelocity);
	void Jump()
	{
		if (m_PhysicsSimulate && m_Ground)
		{
			m_VelocityY = m_JumpForce;
			m_Ground = false;
		}
	}

	bool isRising() const;
	bool isFalling() const;

	void SetJumpForce(float jumpForce);
	void SetGravity(float gravity);

	void Land();
	void AirBone();

	bool isGrounded() const;

	void CutJumpShort();

	void JumpWithDirection(float direction, float horizontalSpeed);

	void UpdatePhysics(sf::RectangleShape& knight, float deltaTime);

	void StopInAir();

	void ApplyKnockback(float velocityX, float velocityY);

	void StopHorizontalMovement();
};


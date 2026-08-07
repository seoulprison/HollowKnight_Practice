#include "Hornet.h"
#include <cstdlib>
#include <ctime>
#include "Knight.h"
#include <iostream>
#include "GameInfo.h"

using namespace std;
using namespace sf;

Hornet::Hornet(float startX, float startY):m_state(HornetState::Chase), nextpattern(HornetState::Chase), m_speed(100.f), m_dashDuration(0.3f), t_speed(650.0f), stampPatterns(StampPatterns::Chase),
hornetSprite(hornetTexture), hornetDashSprite(hornetDashTexture), hornetThrowSprite(hornetThrowTexture),
hornetReturnSprite(hornetReturnTexture), hornetHapoonSprite(hornetHapoonTexture), hornetStampSprite(hornetStampTexture), hornetJumpSprite(hornetJumpTexture), HapoonEffectSprite(HapoonEffectTexture)
,hornetWeaponSprite(hornetWeaponTexture)
{
	m_shape.setSize(Vector2f(40.f, 120.f));
	m_shape.setOrigin(Vector2f(0.f, 70.f));
	m_shape.setFillColor(Color::Red);
	m_shape.setOutlineColor(Color::Red);
	m_shape.setPosition(sf::Vector2f(startX, startY));

	t_shape.setSize(Vector2f(40.f, 10.f));
	t_shape.setFillColor(Color::Cyan);
	t_shape.setOutlineColor(Color::Cyan);

	m_phase = Hornetphase::phase1;

	threadHitBox.setRadius(threadRadius);
	threadHitBox.setOrigin({ threadRadius,threadRadius });
	threadHitBox.setFillColor(Color::Green);
	threadHitBox.setOutlineColor(Color::Green);

	hornetPhysics.SetPhysicsSimulate(true);
	hornetPhysics.SetJumpForce(-1100.f);
	hornetPhysics.SetGravity(1100.f);

	//Hornet Texture와 Sprite를 불러온다
	if (!hornetTexture.loadFromFile("Assets/Prototype/Hornet - idle0000.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다." << endl;
	}
	hornetSprite.setTexture(hornetTexture, true);

	hornetSprite.setOrigin(Vector2f(150.f, 240.f));

	hornetSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Dash Texture & Sprite
	if (!hornetDashTexture.loadFromFile("Assets/Prototype/Hornet - harpoon_side0000.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetDashSprite.setTexture(hornetDashTexture, true);
	hornetDashSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetDashSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Throw Texture & Sprite
	if (!hornetThrowTexture.loadFromFile("Assets/Prototype/Hornet - throw_side0001.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetThrowSprite.setTexture(hornetThrowTexture, true);
	hornetThrowSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetThrowSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Return Texture & Sprite
	if (!hornetReturnTexture.loadFromFile("Assets/Prototype/Hornet - throw_side0001.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetReturnSprite.setTexture(hornetThrowTexture, true);
	hornetReturnSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetReturnSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Hapoon Texture & Sprite
	if (!hornetHapoonTexture.loadFromFile("Assets/Prototype/Hornet - jump0006.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다." << endl;
	}
	hornetHapoonSprite.setTexture(hornetHapoonTexture, true);
	hornetHapoonSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetHapoonSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Horent Stamp Texture & Sprite
	if (!hornetStampTexture.loadFromFile("Assets/Prototype/Hornet - harpoon_side0000.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetStampSprite.setTexture(hornetStampTexture, true);
	hornetStampSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetStampSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Jump Texture & Sprite
	if (!hornetJumpTexture.loadFromFile("Assets/Prototype/Hornet - jump0002.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetJumpSprite.setTexture(hornetJumpTexture, true);
	hornetJumpSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetJumpSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));

	//Hornet Hapoon Effect Texture & Sprite
	if (!HapoonEffectTexture.loadFromFile("Assets/Prototype/Hpoon_2.PNG"))
	{
		cout << "Hornet 스프라이트를 불러오지 못했습니다. " << endl;
	}
	HapoonEffectSprite.setTexture(HapoonEffectTexture, true);
	Vector2u effectSize = HapoonEffectTexture.getSize();
	HapoonEffectSprite.setOrigin(Vector2f(effectSize.x / 2.f, effectSize.y / 2.f));
	float effectScale = (threadRadius * 2.f) / effectSize.x;
	HapoonEffectSprite.setScale(Vector2f(effectScale, effectScale));

	//Hornet Weapon Texture & Sprite
	if (!hornetWeaponTexture.loadFromFile("Assets/Prototype/weapon.PNG"))
	{
		cout << "Weapon 스프라이트를 불러오지 못했습니다. " << endl;
	}
	hornetWeaponSprite.setTexture(hornetWeaponTexture,true);
	hornetWeaponSprite.setOrigin(Vector2f(150.f, 240.f));
	hornetWeaponSprite.setPosition(Vector2f(startX + 25.f, startY - 10.f));
	
	//Hornet Png들의 크기 조정( 밸런스 패치를 위함)
	hornetSprite.setScale({ 0.8f, 0.8f });
	hornetDashSprite.setScale({ 0.8f, 0.8f });
	hornetThrowSprite.setScale({ 0.8f, 0.8f });
	hornetReturnSprite.setScale({ 0.8f, 0.8f });
	hornetHapoonSprite.setScale({ 0.8f, 0.8f });
	hornetJumpSprite.setScale({ 0.8f, 0.8f });
	hornetStampSprite.setScale({ 0.8f, 0.8f });
	HapoonEffectSprite.setScale({ 0.6f, 0.6f });
	hornetWeaponSprite.setScale({ 0.6f, 0.6f });
}

//Hornet의 전투를 나타내는 함수
void Hornet::Update(float deltaTime, const Vector2f& playerPos, bool IsInAir)
{
	Vector2f enemyPos = m_shape.getPosition();

	if (enemyPos.x > 1240.f)
	{
		m_shape.setPosition(Vector2f(1240.f, enemyPos.y));
	}
	if (enemyPos.x < 0.f)
	{
		m_shape.setPosition(Vector2f(0.f, enemyPos.y));
	}

	if (isHornetDead==false)
	{
		switch (m_state)
		{
		case HornetState::Chase:
		{
			//1. 기본 추적 로직(X축으로 플레이어 따라가기)
			if (enemyPos.x > playerPos.x + 10.f)
			{
				m_shape.move(Vector2f(-m_speed * deltaTime, 0.f));
				HornetLooksRight = false;
			}
			else if (enemyPos.x < playerPos.x - 10.f)
			{
				m_shape.move(Vector2f(m_speed * deltaTime, 0.f));
				HornetLooksRight = true;
			}

			//2. 2초가 지나면 무작위로 패턴 결정
			if (m_patternClock.getElapsedTime().asSeconds() >= 0.5f)
			{
				m_state = HornetState::BeforePattern;
				beforePatternTimer.restart();

				
				int number = rand() % 100 + 1;

				if (number > 65)
				{
					//대쉬 상태로 진입할 때 방향 고정
					nextpattern = HornetState::Dash;
				}
				// 확률에 따라 다른 패턴 사용
				else if(number > 40 && number <= 65)
				{
					nextpattern = HornetState::ThrowNail;
				}
				// 하푼 쓰레드 패턴
				else if (number > 30 && number <= 40)
				{
					nextpattern = HornetState::HarpoonThread;
				}
				else
				{
					nextpattern = HornetState::Stamp;
				}
				m_patternClock.restart();
			}
			break;
		}
		case HornetState::BeforePattern:
		{
			if (beforePatternTimer.getElapsedTime().asSeconds() >= BeforePatternDuration)
			{
				m_state = nextpattern;
				//대쉬 공격일 때
				if (nextpattern == HornetState::Dash)
				{
					if ((m_phase == Hornetphase::phase2 || m_phase == Hornetphase::phase3) && IsInAir)
					{
						m_dashDirection = playerPos - enemyPos;

						float length = sqrt(m_dashDirection.x * m_dashDirection.x + m_dashDirection.y * m_dashDirection.y);

						if (length != 0.f)
						{
							m_dashDirection /= length;
						}
					}
					else
					{
						if (playerPos.x > enemyPos.x)
						{
							m_dashDirection = Vector2f(1.f, 0.f);
						}
						else
						{
							m_dashDirection = Vector2f(-1.f, 0.f);
						}
					}
					m_dashTimer.restart();
				}
				else if (nextpattern == HornetState::HarpoonThread)
				{
					threadTimer.restart();
				}
				else if (nextpattern == HornetState::Stamp)
				{
					stampPatterns = StampPatterns::StampRise;
					hornetPhysics.Jump();
					stampRiseTimer.restart();
				}
			}
			break;
		}

		case HornetState::Dash:
		{
			m_shape.setSize(Vector2f(60.f, 40.f));

			if (m_dashDirection.x >= 0.f)
			{
				//오른쪽 대쉬
				m_shape.setOrigin(Vector2f(50.f, 20.f));
			}
			else
			{
				//왼쪽 대쉬
				m_shape.setOrigin(Vector2f(50.f, 20.f));
			}
			
			float dashSpeed = 1000.f;

			if (m_dashDirection.y < 0.f && hornetPhysics.isGrounded())
			{
				hornetPhysics.AirBone();
			}
			
			m_shape.move(m_dashDirection * dashSpeed * deltaTime);

			if (m_dashTimer.getElapsedTime().asSeconds() >= m_dashDuration)
			{
				m_shape.setSize(Vector2f(40.f, 120.f));
				m_shape.setOrigin(Vector2f(0.f, 70.f));
				m_state = HornetState::Recover;
				recoverTimer.restart();
			}
			break;
		}
		//바늘을 던지는 패턴
		case HornetState::ThrowNail:
		{
			if (m_phase == Hornetphase::phase1)
			{
				//1페이즈 용 바늘을 x축으로만 던지는 패턴
				if (isNailThrowing == false)
				{
					Vector2f nailPos = m_shape.getPosition();
					t_shape.setPosition(Vector2f(nailPos.x + 50.f, nailPos.y));

					if (playerPos.x < nailPos.x)
					{
						nailDirection = Vector2f(-1.f, 0.f);
					}
					else
					{
						nailDirection = Vector2f(1.f, 0.f);
					}

					isNailThrowing = true;
					nailThrowClock.restart();

				}
				else if (isNailThrowing == true)
				{
					t_shape.move(nailDirection * t_speed * deltaTime);
					if (nailThrowClock.getElapsedTime().asSeconds() >= 0.75)
					{
						m_state = HornetState::ReturnNail;
					}
				}

			}
			
			if (m_phase == Hornetphase::phase2||m_phase == Hornetphase::phase3)
			{
				//2페이즈 용 바늘을 대각선으로도 던지는 패턴
				if (isNailThrowing == false)
				{
					Vector2f nailPos = m_shape.getPosition();
					t_shape.setPosition(Vector2f(nailPos.x + 50.f, nailPos.y));

					//벡터 정규화
					nailDirection = playerPos - nailPos;
					float length = sqrt(nailDirection.x * nailDirection.x + nailDirection.y * nailDirection.y);
					if (length != 0.f)nailDirection /= length;

					isNailThrowing = true;
					nailThrowClock.restart();

				}
				else if (isNailThrowing == true)
				{
					t_shape.move(nailDirection * t_speed * deltaTime);
					if (nailThrowClock.getElapsedTime().asSeconds() >= 0.75)
					{
						m_state = HornetState::ReturnNail;
					}
				}
			}
			break;
		}
		case HornetState::ReturnNail:
		{
			Vector2f returnPos = m_shape.getPosition();
			Vector2f nailPos = t_shape.getPosition();

			//벡터 정규화
			returnDirection = returnPos - nailPos;
			float length = sqrt(returnDirection.x * returnDirection.x + returnDirection.y * returnDirection.y);
			if (length != 0.f)returnDirection /= length;

			t_shape.move(returnDirection * t_speed * deltaTime);

			//호넷과 바늘이 가까이 있으면 다시 추적 모드로 바뀜
			if (length <= 15.0f)
			{
				isNailThrowing = false;
				m_state = HornetState::Recover;
				recoverTimer.restart();
			}
			break;
		}
		//하푼 스레드 패턴
		case HornetState::HarpoonThread:
		{
			isThreadHapoon = true;
			Vector2f threadPos = m_shape.getPosition();
			threadHitBox.setPosition(Vector2f(threadPos.x + 20.f, threadPos.y - 55.f));
			HapoonEffectSprite.setPosition(threadHitBox.getPosition());

			if (threadTimer.getElapsedTime().asSeconds() >= threadDuration)
			{
				m_state = HornetState::Recover;
				recoverTimer.restart();
				isThreadHapoon = false;
			}
			break;
		}

		//스탬프 패턴
		case HornetState::Stamp:
		{
						
			if (stampPatterns == StampPatterns::StampRise)
			{
				if (stampRiseTimer.getElapsedTime().asSeconds() >= stampRiseDuration)
				{			
					stampPatterns = StampPatterns::StampWait;
					stampWaitTimer.restart();
				}
			}
			else if (stampPatterns == StampPatterns::StampWait)
			{
				if (stampWaitTimer.getElapsedTime().asSeconds() >= stampWaitDuration)
				{

					Vector2f stampPos = m_shape.getPosition();

					m_dashDirection = Vector2f(playerPos.x - stampPos.x, 250.f);

					float length = sqrt(m_dashDirection.x * m_dashDirection.x + m_dashDirection.y * m_dashDirection.y);
					if (length != 0.f)
					{
						m_dashDirection /= length;
					}
					stampPatterns = StampPatterns::StampDash;
				}
			}
			else if (stampPatterns == StampPatterns::StampDash)
			{
				m_shape.setSize(Vector2f(60.f, 40.f));
												
				float stampSpeed = 1200.0f;
				m_shape.move(m_dashDirection * stampSpeed * deltaTime);

				if (m_shape.getPosition().y >= 620.f)
				{
					m_shape.setPosition({ m_shape.getPosition().x,620.f });

					hornetPhysics.Land();

					stampPatterns = StampPatterns::Chase;
					m_shape.setSize(Vector2f(40.f, 120.f));
					m_shape.setOrigin(Vector2f(0.f, 70.f));
					m_state = HornetState::Recover;
					recoverTimer.restart();
				}
			}	
			break;
		}
		//호넷의 딜타임
		case HornetState::Recover:
		{
			if (recoverTimer.getElapsedTime().asSeconds() >= RecoverDuration)
			{
				m_state = HornetState::Chase;
				m_patternClock.restart();
			}
			break;
		}

		}
		//호넷이 바늘을 들고 다시 추격
		if (isNailThrowing == false)
		{
			if (HornetLooksRight)
			{
				t_shape.setPosition(Vector2f(m_shape.getPosition().x - 10.0f, m_shape.getPosition().y));
			}
			else if (HornetLooksRight == false)
			{
				t_shape.setPosition(Vector2f(m_shape.getPosition().x + 10.0f, m_shape.getPosition().y));
			}
		}

		//Hornet의 물리 법칙 초기화
		if (!(m_state == HornetState::Stamp && (stampPatterns == StampPatterns::StampWait || stampPatterns == StampPatterns::StampDash)))
		{
			hornetPhysics.UpdatePhysics(m_shape, deltaTime);
		}

		float spriteScaleX;

		if (HornetLooksRight)
		{
			spriteScaleX = -0.8f;
		}
		else
		{
			spriteScaleX = 0.8f;
		}

		hornetSprite.setScale(Vector2f(spriteScaleX, 0.8f));
		hornetDashSprite.setScale(Vector2f(spriteScaleX, 0.8f));
		hornetThrowSprite.setScale(Vector2f(spriteScaleX, 0.8f));
		hornetReturnSprite.setScale(Vector2f(spriteScaleX, 0.8f));
		hornetHapoonSprite.setScale(Vector2f(spriteScaleX, 0.8f));
		hornetWeaponSprite.setScale(Vector2f(spriteScaleX, 0.8f));

		//렌더링을 위해 호넷의 위치를 다시 받음
		Vector2f hornetPos = m_shape.getPosition();
		Vector2f weaponPos = t_shape.getPosition();
		hornetSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 60.f));
		hornetDashSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 110.f));
		hornetThrowSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 60.f));
		hornetReturnSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 60.f));
		hornetHapoonSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 60.f));
		hornetJumpSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 60.f));
		hornetStampSprite.setPosition(Vector2f(hornetPos.x + 40.f, hornetPos.y + 0.f));
		HapoonEffectSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y - 55.f));
		if (HornetLooksRight)
		{
			hornetWeaponSprite.setPosition(
				Vector2f(weaponPos.x + 70.f, weaponPos.y + 190.f));
		}
		else
		{
			hornetWeaponSprite.setPosition(
				Vector2f(weaponPos.x - 70.f, weaponPos.y + 190.f));
		}

	}
}

//렌더링을 위한 함수
void Hornet::Render(sf::RenderWindow& window)
{
	window.draw(m_shape);
	window.draw(t_shape);
	if (m_state == HornetState::Chase)
	{
		window.draw(hornetSprite);
	}
	
	if (m_state == HornetState::Dash)
	{
		window.draw(hornetDashSprite);
	}
	if (m_state == HornetState::ThrowNail)
	{
		window.draw(hornetThrowSprite);
		window.draw(hornetWeaponSprite);
	}
	if (m_state == HornetState::ReturnNail)
	{
		window.draw(hornetReturnSprite);
		window.draw(hornetWeaponSprite);
	}
	if (m_state == HornetState::HarpoonThread)
	{
		window.draw(hornetHapoonSprite);
		// window.draw(threadHitBox);
		window.draw(HapoonEffectSprite);
	}
	if (m_state == HornetState::Stamp && stampPatterns == StampPatterns::StampDash)
	{
		window.draw(hornetStampSprite);
	}
	if (m_state == HornetState::Recover)
	{
		window.draw(hornetSprite);
	}
	if (m_state == HornetState::BeforePattern)
	{
		window.draw(hornetSprite);
	}
	if (m_state == HornetState::Stamp && stampPatterns == StampPatterns::StampRise || stampPatterns == StampPatterns::StampWait)
	{
		window.draw(hornetJumpSprite);
	}

}

void Hornet::HornetTakeDamage()
{
	if (HornetHp > 0)
	{
		HornetHp = HornetHp - 9;
		if (HornetHp <= 150 && m_phase == Hornetphase::phase1)
		{
			m_phase = Hornetphase::phase2;
			cout << "2페이즈 진입" << endl;
		}
		if (HornetHp <= 75 && m_phase == Hornetphase::phase2)
		{
			m_phase = Hornetphase::phase3;
			cout << "3페이즈 진입" << endl;
		}
		if (HornetHp <= 0)
		{
			HornetHp = 0;
			isHornetDead = true;
			m_shape.setFillColor(Color::White);
			m_shape.setOutlineColor(Color::White);
			cout << "호넷 처치 !" << endl;
		}
		cout << "Hornet의 남은 체력은" << HornetHp << "입니다." << endl;
	}
	
}

bool Hornet::isHornetAlive()
{
	if (isHornetDead == true)
	{
		return false;
	}
	else
	{
		return true;
	}
}

bool Hornet::HornetThrowsNail() const
{
	if (isNailThrowing == true)
	{
		return true;
	}
	else if (isNailThrowing == false)
	{
		return false;
	}
}

FloatRect Hornet::NailDamageRange() const
{
	return t_shape.getGlobalBounds();
}

bool Hornet::HornetHapoonThreads()
{
	if (isThreadHapoon == true)
	{
		return true;
	}
	if (isThreadHapoon == false)
	{
		return false;
	}
}

FloatRect Hornet::ThreadsDamageRange() const
{
	return threadHitBox.getGlobalBounds();
}


void Hornet::HornetReset(float startX, float startY)
{
	HornetHp = 225;
	isHornetDead = false;
	m_phase = Hornetphase::phase1;
	m_state = HornetState::Chase;
	m_shape.setSize(Vector2f(40.f, 120.f));
	m_shape.setOrigin(Vector2f(0.f, 70.f));
	m_shape.setFillColor(Color::Red);
	m_shape.setOutlineColor(Color::Red);
	m_shape.setPosition(sf::Vector2f(startX, startY));
	isNailThrowing = false;
	m_patternClock.restart();
	m_dashTimer.restart();
	nailThrowClock.restart();
	threadTimer.restart();
	stampRiseTimer.restart();
	recoverTimer.restart();
	isThreadHapoon = false;
	if (HornetLooksRight)
	{
		t_shape.setPosition(Vector2f(m_shape.getPosition().x - 10.0f, m_shape.getPosition().y));
	}
	hornetPhysics.Land();

	stampPatterns = StampPatterns::Chase;
	stampWaitTimer.restart();

	HornetLooksRight = true;
	t_shape.setPosition
	({
		startX - 10.f,
		startY
	});
}
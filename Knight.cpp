#include "Knight.h"
#include <SFML/Graphics.hpp>
#include "GameInfo.h"
#include "Hornet.h"
#include <iostream>

using namespace sf;
using namespace std;

Knight::Knight(float startX, float startY)
	:k_speed(200.f), invincibilityduration(2.0f), knightSprite(knightTexture), knightAttackSprite(knightAttackTexture)
	, AttackEffectSprite(AttackEffectTexture)
{
	//knight의 크기 설정
	k_shape.setSize(Vector2f(40.f, 80.f));
	k_shape.setOrigin(Vector2f(0.f, 40.f));
	k_shape.setFillColor(Color::Blue);
	k_shape.setOutlineColor(Color::Blue);
	k_shape.setPosition(sf::Vector2f(startX, startY));

	//히트박스 설정
	attackHitbox.setSize(Vector2f(80.f, 60.f));
	attackHitbox.setOrigin(Vector2f(40.f, 30.f));
	attackHitbox.setFillColor(Color::Yellow);

	//점프를 하기위해 플레이어에게 물리 법칙을 적용
	playerPhysics.SetPhysicsSimulate(true);

	//Knight Texture와 Sprite를 불러온다
	if (!knightTexture.loadFromFile("Assets/Prototype/Knight_Idle.png"))
	{
		cout << "Knight 스프라이트를 불러오지 못했습니다." << endl;
	}
	knightSprite.setTexture(knightTexture, true);

	knightSprite.setOrigin(Vector2f(80.f, 150.f));

	knightSprite.setPosition(Vector2f(startX + 25.f, startY + 50.f));

	//Knight Texture와 Sprite를 불러온다
	if (!knightAttackTexture.loadFromFile("Assets/Prototype/Knight_attack.png"))
	{
		cout << "Knight 스프라이트를 불러오지 못했습니다." << endl;
	}
	knightAttackSprite.setTexture(knightAttackTexture, true);

	knightAttackSprite.setOrigin(Vector2f(80.5f, 150.f));

	knightAttackSprite.setPosition(Vector2f(startX + 25.f, startY + 50.f));

	//Knihgt Attack Effect Texture & Sprite
	if (!AttackEffectTexture.loadFromFile("Assets/Prototype/Attack_Effect.PNG"))
	{
		cout << "Attack_Effect 스프라이트를 불러오지 못했습니다." << endl;
	}
	AttackEffectSprite.setTexture(AttackEffectTexture, true);
	AttackEffectSprite.setOrigin(Vector2f(80.f, 70.f));
	AttackEffectSprite.setPosition(Vector2f(startX + 25.f, startY + 50.f));
	
}

void Knight::Update(float deltaTime, Hornet& hornet)
{
	if (knighthp > 0)
	{
		if (invincibility == true && invincibilityclock.getElapsedTime().asSeconds() >= invincibilityduration)
		{
			invincibility = false;

			if (knighthp > 0)
			{
				k_shape.setFillColor(Color::Blue);
				k_shape.setOutlineColor(Color::Blue);
			}
		}


		if (knighthp > 0 && invincibility == false)
		{
			//Hornet과 충돌했을 때 데미지를 받음
			if (k_shape.getGlobalBounds().findIntersection(hornet.GetGlobalBounds()))
			{
				if (hornet.isHornetAlive() == true)
					knighTakeDamage();
			}
		}
		//호넷의 바늘에 맞았을때 피해	
		if (hornet.HornetThrowsNail() == true && hornet.isHornetAlive() == true)
		{
			if (k_shape.getGlobalBounds().findIntersection(hornet.NailDamageRange()))
			{
				knighTakeDamage();
			}
		}
		//하푼스레드를 맞았을 때 피해
		if (hornet.HornetHapoonThreads() == true && hornet.isHornetAlive() == true)
		{
			if (k_shape.getGlobalBounds().findIntersection(hornet.ThreadsDamageRange()))
			{
				knighTakeDamage();
			}
		}

		// 집중 하여 Hp를 회복 하는 로직
		bool isFocusKeyDown = Keyboard::isKeyPressed(Keyboard::Key::C);

		bool hasEnoughSoul = soul >= focusCost;
		bool needsHeal = knighthp < 5;

		//C키를 눌러서 회복 시작
		if (!Keyboard::isKeyPressed(Keyboard::Key::C))
		{
			canStartFocus = true;
		}

		//회복을 할 수 있는 조건
		if (isFocusKeyDown && hasEnoughSoul && needsHeal == true)
		{
			if (!isFocusing && canStartFocus)
			{
				isFocusing = true;
				canStartFocus = false;
				focusClock.restart();
			}
		}
		else
		{
			isFocusing = false;
		}
		if (isFocusing && focusClock.getElapsedTime().asSeconds() >= focusDuration)
		{
			soul = soul - 33;
			knighthp = knighthp + 1;
			cout << "체력을 회복하여 " << knighthp << "만큼 있습니다" << endl;
			focusClock.restart();
		}

		//기본적인 조작 법
		if (isFocusing == false && isAttacking == false)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
			{
				k_shape.move(Vector2f(-k_speed * deltaTime, 0.f));
				lookatright = false;

			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
			{
				k_shape.move(Vector2f(k_speed * deltaTime, 0.f));
				lookatright = true;
			}
			// knight의 점프는 여러 물리 법칙이 적용되야 하므로 Class로 빼둠
			bool isJumpKeyDown = Keyboard::isKeyPressed(Keyboard::Key::Z);
			if(isJumpKeyDown && !wasJumpKeyDown)
			{
				playerPhysics.Jump();
			}
			if (!isJumpKeyDown && wasJumpKeyDown)
			{
				playerPhysics.CutJumpShort();
			}
			wasJumpKeyDown = isJumpKeyDown;

			//플레이어의 화면이 전환되더라도 그 쪽을 바라보게 하기
			Vector2f pos = k_shape.getPosition();

			if (pos.x > 1240.f)
			{
				k_shape.setPosition(Vector2f(1240.f, pos.y));
			}
			if (pos.x < 0.f)
			{
				k_shape.setPosition(Vector2f(0.f, pos.y));
			}

			if (Keyboard::isKeyPressed(Keyboard::Key::X) && canAttack)
			{
				isAttacking = true;
				attackClock.restart();
				cooldownClock.restart();
				canAttack = false;
				attackLookRight = lookatright;

				//플레이어의 위치를 새로 얻기
				Vector2f attackPos = k_shape.getPosition();
				//히트박스를 플레이어 오른쪽에 둔다.
				if (lookatright)
				{
					attackHitbox.setPosition(Vector2f(attackPos.x + 80.f, attackPos.y));
					attackEffectPosition = Vector2f(attackPos.x + 70.f, attackPos.y + 20.f);
				}
				//히트박스를 플레이어 왼쪽에 둔다.
				else
				{
					attackHitbox.setPosition(Vector2f(attackPos.x - 40.f, attackPos.y));
					attackEffectPosition = Vector2f(attackPos.x - 40.f, attackPos.y + 20.f);
				}

				if (attackHitbox.getGlobalBounds().findIntersection(hornet.GetGlobalBounds()))
				{
					hornet.HornetTakeDamage();

					soul = soul + soulGain;

					if (soul > maxSoul)
					{
						soul = maxSoul;
					}
					cout << "현재 소울은 " << soul << "입니다." << endl;
				}
				if (lookatright)
				{
					knightAttackSprite.setScale(Vector2f(-1.f, 1.f));
				}
				else
				{
					knightAttackSprite.setScale(Vector2f(1.f, 1.f));
				}

			}
		}
		//공격 지속시간 체크
		if (isAttacking && attackClock.getElapsedTime().asSeconds() > attackDuration)
		{
			isAttacking = false;
		}

		//쿨타임 체크 (매 프레임마다 검사)
		if (!canAttack && cooldownClock.getElapsedTime().asSeconds() > attackCooldown)
		{
			canAttack = true;
		}

		playerPhysics.UpdatePhysics(k_shape, deltaTime);

		if (lookatright)
		{
			knightSprite.setScale(Vector2f(-1.f, 1.f));
		}
		else
		{
			knightSprite.setScale(Vector2f(1.f, 1.f));
		}

		if (attackLookRight)
		{
			AttackEffectSprite.setScale(Vector2f(-1.f, 1.f));
		}
		else
		{
			AttackEffectSprite.setScale(Vector2f(1.f, 1.f));
		}
		
		Vector2f knightPos = k_shape.getPosition();
		knightSprite.setPosition(Vector2f(knightPos.x + 20.f, knightPos.y + 50.f));
		knightAttackSprite.setPosition(Vector2f(knightPos.x + 20.f, knightPos.y + 50.f));
		AttackEffectSprite.setPosition(attackEffectPosition);
	}
}

void Knight::Render(RenderWindow& window)
{
	window.draw(k_shape);
	if (isAttacking)
	{
		window.draw(attackHitbox);
	
	}
	if (isAttacking == true)
	{
		window.draw(knightAttackSprite);
		window.draw(AttackEffectSprite);
	}
	else
	{
		window.draw(knightSprite);
	}
		
}

void Knight::knighTakeDamage()
{
	if (knighthp > 0 && invincibility == false)
	{
		knighthp = knighthp - 1;
		cout << "knight의 체력은" << knighthp << "만큼 남았습니다." << endl;
		
		invincibility = true;
		invincibilityclock.restart();
		k_shape.setFillColor(Color::Yellow);
		k_shape.setOutlineColor(Color::Yellow);
		isFocusing = false;
		
		if (knighthp == 0)
		{
			cout << "기사 처치" << endl;
			k_shape.setFillColor(Color::White);
			k_shape.setOutlineColor(Color::White);
		}
	}
	
}

bool Knight::isKnightAlive() const
{
	if (knighthp <= 0)
	{
		return false;
	}
	else
	{
		return true;
	}
	
}

void Knight::Reset(float startX, float startY)
{
	// 체력과 위치 초기화
	knighthp = 5;
	k_shape.setPosition(Vector2f(startX, startY));

	//외형 초기화
	k_shape.setFillColor(Color::Blue);
	k_shape.setOutlineColor(Color::Blue);

	//피격상태 초기화
	invincibility = false;
	invincibilityclock.restart();

	//공격상태 초기화
	isAttacking = false;
	attackClock.restart();
	cooldownClock.restart();
	canAttack = true;
	lookatright = true;

	//물리 상태 초기화
	playerPhysics = GameInfo();
	playerPhysics.SetPhysicsSimulate(true);

	// 공격 히트박스 위치 초기화
	attackHitbox.setPosition(Vector2f(startX + 50.f, startY));

	//영혼초기화
	soul = 0;

	//집중상태 초기화
	canStartFocus = true;
	isFocusing = false;

	//점프 키 입력상태 초기화
	wasJumpKeyDown = false;
}

float Knight::knightsoul()
{
	return soul;
}

float Knight::knightMaxSoul()
{
	return maxSoul;
}

int Knight::knighthealth()
{
	return knighthp;
}

bool Knight::IsInAir() const
{
	return !playerPhysics.isGrounded();
}

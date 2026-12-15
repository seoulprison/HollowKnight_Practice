#include "Knight/Knight.h"
#include <SFML/Graphics.hpp>
#include "Physics/GameInfo.h"
#include "Hornet/Hornet.h"
#include <iostream>
#include "Audio/SoundManager.h"
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;



Knight::Knight(float startX, float startY)
	:k_speed(200.f), invincibilityduration(2.0f), knightSprite(knightTexture), knightAttackSprite(knightAttackTexture)
	, AttackEffectSprite(AttackEffectTexture), healEffectSprite(healEffectTexture)
{
	//knight의 크기 설정
	k_shape.setSize(Vector2f(40.f, 55.f));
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

	//Knight Idle Animation
	if (knightAnimation.LoadIdle(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Idle",
		9))
	{
		knightAnimation.Reset(knightSprite);
		knightSprite.setOrigin(Vector2f(177.5f, 181.f));
		knightSprite.setScale(Vector2f(-0.65f, 0.65f));
	}
	else
	{
		cout << "Knight Idle 애니메이션 로드 실패" << endl;
	}

	//뛰는 애니메이션
	if (!knightAnimation.LoadRun(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Run",
		13))
	{
		cout << "Knight Run 애니메이션 로드 실패" << endl;
	}

	//점프 애니메이션
	knightAnimation.LoadAirborne(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Airbone",
		12);

	//떨어지는 애니메이션
	knightAnimation.LoadFall(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Fall",
		6);

	//착지 애니메이션
	knightAnimation.LoadLand(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_land",
		3);

	
	//공격 애니메이션
	if (!knightAnimation.LoadAttack(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Slash",
		15))
	{
		cout << "Knight Slash 애니메이션 로드 실패" << endl;
	}

	//공격 효과 애니메이션
	if (!knightAnimation.LoadAttackEffect(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Slash_effect",
		6))
	{
		cout << "Knight Slash Effect 로드 실패" << endl;
	}

	// 피격 에니메이션
	if (!knightAnimation.LoadRecoil(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Recoil",
		8))
	{
		cout << "Knight Recoil 로드 실패" << endl;
	}
	
	//회복 집중 애니메이션 생성자
	if (!knightAnimation.LoadFocus(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Focus_On",
		7))
	{
		cout << "Knight Focus 로드 실패" << endl;
	}

	//Knight 사망 애니메이션
	if (!knightAnimation.LoadDeath(
		"Assets/HollowKnihgtanimation/Knight_Sprite/KnightDeath",
		18))
	{
		cout << "Knight Death 로드 실패" << endl;
	}

	//상단 공격 애니메이션
	knightAnimation.LoadUpAttack(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Up_Slash",
		15);

	//상단 공격 효과 애니메이션
	knightAnimation.LoadUpAttackEffect(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Up_slash_effect",
		6);

	//하단 공격 애니메이션
	knightAnimation.LoadDownAttack(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Down_Slash",
		15);

	//하단 공격 효과 애니메이션
	knightAnimation.LoadDownAttackEffect(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Down_Slash_Effect",
		6);

	if (!knightAnimation.LoadRespawn(
		"Assets/HollowKnihgtanimation/Knight_Sprite/Knight_Respawn_and_sit",
		14))
	{
		cout << "Knight Respawn load failed" << endl;
	}

	if (!healEffectAnimation.LoadFocusHeal(
		"Assets/HollowKnihgtanimation/Knight_Sprite/FocusingHeal",
		9))
	{
		cout << "힐 이펙트 로드 실패" << endl;
	}

	healEffectSprite.setOrigin(Vector2f(215.5f, 143.5f));
	healEffectSprite.setScale(Vector2f(0.5f, 0.5f));

	//==========Sound==============

	//피격음
	if (!GetSoundManager().Load())
	{
		cout << "Knihgt 피격음 로드 실패" << endl;
	}
}

void Knight::Update(float deltaTime, Hornet& hornet, bool isInBattle)
{
	//Knight가 죽은 뒤에도 DeathUpdate
	if (knighthp <= 0)
	{
		knightAnimation.Update(
			deltaTime,
			knightSprite);

		Vector2f knightPos = k_shape.getPosition();

		Vector2f spritePosition(
			knightPos.x + 20.f,
			knightPos.y + 40.f);

		knightSprite.setPosition(spritePosition);

		return;
	}

	if (isRespawning)
	{
		knightAnimation.Update(deltaTime, knightSprite);

		Vector2f knightPos = k_shape.getPosition();
		knightSprite.setPosition(
			Vector2f(knightPos.x + 20.f, knightPos.y + 0.f));

		if (knightAnimation.IsFinished())
		{
			isRespawning = false;
			knightAnimation.SetState(
				KnightAnimationState::Idle,
				knightSprite);
		}

		return;
	}

	if (knighthp > 0)
	{
		knightSprite.setOrigin(
			Vector2f(177.5f, 181.f));

		
		if (invincibility == true && invincibilityclock.getElapsedTime().asSeconds() >= invincibilityduration)
		{
			invincibility = false;

			if (knighthp > 0)
			{
				k_shape.setFillColor(Color::Blue);
				k_shape.setOutlineColor(Color::Blue);
			}
		}

		if (isInBattle)
		{
			if (knighthp > 0 && invincibility == false)
			{
				//Hornet과 충돌했을 때 데미지를 받음
				if (k_shape.getGlobalBounds().findIntersection(hornet.GetGlobalBounds()))
				{
					if (hornet.isHornetAlive() == true)
						knighTakeDamage(hornet.GetPosition(), hornet.GetPosition());
				}

				//호넷의 바늘에 맞았을때 피해	
				if (hornet.HornetThrowsNail() == true && hornet.isHornetAlive() == true)
				{
					if (k_shape.getGlobalBounds().findIntersection(hornet.NailDamageRange()))
					{
						knighTakeDamage(hornet.GetPosition(), hornet.GetPosition());
					}
				}
				//하푼스레드를 맞았을 때 피해
				if (hornet.HornetHapoonThreads() == true && hornet.isHornetAlive() == true)
				{
					if (k_shape.getGlobalBounds().findIntersection(hornet.ThreadsDamageRange()))
					{
						knighTakeDamage(hornet.GetPosition(), hornet.GetPosition());
					}
				}
			}
		}
		if (knighthp <= 0)
		{
			return;
		}

		//피격 판정을 받았을 때 넉백
		if (isHurt)
		{
			if (hurtClock.getElapsedTime().asSeconds()
				>= hurtDuration)
			{
				isHurt = false;
				knockbackDirection = 0.f;
				playerPhysics.StopHorizontalMovement();
			}
		}

		// 집중 하여 Hp를 회복 하는 로직
		bool isFocusKeyDown = Keyboard::isKeyPressed(Keyboard::Key::C);

		bool hasEnoughSoul = soul >= focusCost;
		bool needsHeal = knighthp < maxknighthp;

		//C키를 눌러서 회복 시작
		if (!Keyboard::isKeyPressed(Keyboard::Key::C))
		{
			canStartFocus = true;
		}

		//회복을 할 수 있는 조건 강화
		bool canFocus =
			isFocusKeyDown &&
			hasEnoughSoul &&
			needsHeal &&
			!isHurt &&
			!isAttacking &&
			playerPhysics.isGrounded();

		//회복을 할 수 있는 조건
		if (canFocus)
		{
			if (!isFocusing && canStartFocus)
			{
				isFocusing = true;
				canStartFocus = false;
				focusClock.restart();

				healEffectAnimation.SetState(
					KnightAnimationState::FocusEffect,
					healEffectSprite);
			}
		}
		else
		{
			isFocusing = false;
		}
		if (isFocusing && focusClock.getElapsedTime().asSeconds() >= focusDuration)
		{
			soul = soul - 33;
			knighthp++;
			GetSoundManager().PlayKnightFocus();

			if (knighthp > maxknighthp)
			{
				knighthp = maxknighthp;
			}
			cout << "체력을 회복하여 " << knighthp << "만큼 있습니다" << endl;
			focusClock.restart();
		}

		//기본적인 조작 법
		if (!isFocusing &&!isAttacking &&!isHurt)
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
				GetSoundManager().PlayKnightJump();
				playerPhysics.Jump();
			}
			if (!isJumpKeyDown && wasJumpKeyDown)
			{
				playerPhysics.CutJumpShort();
			}
			wasJumpKeyDown = isJumpKeyDown;

			if (Keyboard::isKeyPressed(Keyboard::Key::X) && canAttack)
			{							
				bool upPressed =
					Keyboard::isKeyPressed(Keyboard::Key::Up);

				bool downPressed =
					Keyboard::isKeyPressed(Keyboard::Key::Down);

				if (upPressed)
				{
					attackDirection =
						KnightAttackDirection::Up;

					knightAnimation.SetState(
						KnightAnimationState::UpAttack,
						knightSprite);
				}
				else if (downPressed && IsInAir())
				{
					attackDirection =
						KnightAttackDirection::Down;

					knightAnimation.SetState(
						KnightAnimationState::DownAttack,
						knightSprite);
				}
				else
				{
					attackDirection =
						KnightAttackDirection::Side;

					knightAnimation.SetState(
						KnightAnimationState::Attack,
						knightSprite);
				}

				isAttacking = true;
				srand(static_cast<unsigned int>(std::time(nullptr)));
				int randomAttackSound = rand() % 5;

				switch (randomAttackSound)
				{
				case 0:
					GetSoundManager().PlayKnightAttack1();
					break;

				case 1:
					GetSoundManager().PlayKnightAttack2();
					break;

				case 2:
					GetSoundManager().PlayKnightAttack3();
					break;

				case 3:
					GetSoundManager().PlayKnightAttack4();
					break;

				case 4:
					GetSoundManager().PlayKnightAttack5();
					break;
				}
				hasHitThisAttack = false;
				attackLookRight = lookatright;

				attackClock.restart();
				cooldownClock.restart();
				canAttack = false;
			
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

		// 이동 입력 확인
		bool isMoving = Keyboard::isKeyPressed(Keyboard::Key::Left) || 	Keyboard::isKeyPressed(Keyboard::Key::Right);

		// 물리 상태를 먼저 갱신
		playerPhysics.UpdatePhysics(
			k_shape,
			deltaTime);

		// 물리 갱신 후 공중·착지 상태 확인
		bool isInAir = IsInAir();
		bool justLanded = wasInAir && !isInAir;

		if (justLanded)
		{
			isLanding = true;
		}

		// 애니메이션 우선순위
		if (isHurt)
		{
			// 피격 애니메이션
			knightAnimation.Update(
				deltaTime,
				knightSprite);
		}
		else if (isAttacking)
		{
			UpdateAttackHitbox();

			knightAnimation.UpdateAttack(
				deltaTime,
				knightSprite,
				AttackEffectSprite);

			if (isInBattle && !hasHitThisAttack &&
				attackHitbox.getGlobalBounds()
				.findIntersection(
					hornet.GetGlobalBounds()))
			{
				hasHitThisAttack = true;

				sf::FloatRect attackBounds = attackHitbox.getGlobalBounds();

				sf::Vector2f attackCenter(
					attackBounds.position.x +
					attackBounds.size.x / 2.f,

					attackBounds.position.y +
					attackBounds.size.y / 2.f);

				hornet.HornetTakeDamage(attackCenter);

				soul += soulGain;

				if (soul > maxSoul)
				{
					soul = maxSoul;
				}

				// 아래 공격 적중 시 포고 바운스
				if (attackDirection ==
					KnightAttackDirection::Down)
				{
					playerPhysics.ApplyKnockback(
						0.f,
						-500.f);

					isLanding = false;
					wasInAir = true;
				}
			}
		}
	

		else if (isFocusing)
		{
			// 기사 본체의 집중 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Focus,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);

			// 회복 이펙트를 기사 중심에 배치
			Vector2f pos = k_shape.getPosition();

			healEffectSprite.setPosition(
				Vector2f(
					pos.x + 60.f,
					pos.y - 0.f));

			// 회복 이펙트 애니메이션 재생
			healEffectAnimation.Update(
				deltaTime,
				healEffectSprite);
	

			
		}
		else if (isLanding)
		{
			// 착지 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Land,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);

			if (knightAnimation.IsFinished())
			{
				isLanding = false;
			}
		}
		else if (playerPhysics.isRising())
		{
			// 점프 상승 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Airborne,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);
		}
		else if (playerPhysics.isFalling())
		{
			// 낙하 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Fall,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);
		}
		else if (isMoving)
		{
			// 달리기 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Run,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);
		}
		else
		{
			// 기본 대기 애니메이션
			knightAnimation.SetState(
				KnightAnimationState::Idle,
				knightSprite);

			knightAnimation.Update(
				deltaTime,
				knightSprite);
		}

		
		// 다음 프레임의 착지 판정을 위해 저장
		wasInAir = isInAir;

		// 기사가 바라보는 방향
		if (lookatright)
		{
			knightSprite.setScale(
			Vector2f(-0.65f, 0.65f));
		}
		else
		{
			knightSprite.setScale(
			Vector2f(0.65f, 0.65f));
		}

		// 기사 스프라이트는 항상 히트박스를 따라감
		Vector2f knightPos = k_shape.getPosition();
		knightSprite.setPosition(Vector2f(knightPos.x + 20.f, knightPos.y + 15.f));

		// 기사 좌우 이동 제한
		FloatRect knightBounds = k_shape.getGlobalBounds();

		if (knightBounds.position.x < moveleftlimit)
		{
			k_shape.move(Vector2f(180.f - knightBounds.position.x, 0.f));
		}

		knightBounds = k_shape.getGlobalBounds();

		float knightRight = knightBounds.position.x + knightBounds.size.x;

		if (knightRight > moverightlimit)
		{
			k_shape.move(Vector2f(1130.f - knightRight,	0.f));
		}
	}
}


void Knight::Render(RenderWindow& window)
{
	window.draw(knightSprite);

	if (isAttacking)
	{
		window.draw(AttackEffectSprite);
	}

	if (isFocusing)
	{
		window.draw(healEffectSprite);
	}
}

void Knight::knighTakeDamage(
	const Vector2f& damageSource,
	const sf::Vector2f& attackerPosition)
{
	if (knighthp > 0 && !invincibility)
	{
		knighthp--;

		hitEffectPosition = attackerPosition;
		hitEffectRequested = true;

		GetSoundManager().PlayKnightHit();

		invincibility = true;
		invincibilityclock.restart();

		isHurt = true;
		hurtClock.restart();

		knightAnimation.SetState(KnightAnimationState::Recoil, knightSprite);

		isFocusing = false;
		isAttacking = false;

		// 공격원이 기사 오른쪽에 있다면 왼쪽으로 밀림
		if (damageSource.x > k_shape.getPosition().x)
		{
			knockbackDirection = -1.f;
		}
		else
		{
			knockbackDirection = 1.f;
		}

		//방향을 계산한 뒤 실제 물리 속도를 적용하는 함수
		playerPhysics.ApplyKnockback(knockbackDirection * 450.f, -450.f);

		k_shape.setFillColor(Color::Yellow);
		k_shape.setOutlineColor(Color::Yellow);

		cout
			<< "knight의 체력은 "
			<< knighthp
			<< "만큼 남았습니다."
			<< endl;

		if (knighthp <= 0)
		{
			knighthp = 0;

			isHurt = false;
			isAttacking = false;
			isFocusing = false;

			playerPhysics.StopHorizontalMovement();

			knightAnimation.SetState(
				KnightAnimationState::Death,
				knightSprite);

			k_shape.setFillColor(Color::White);
			k_shape.setOutlineColor(Color::White);

			cout << "기사 처치" << endl;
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

void Knight::UpdateAttackHitbox()
{
	Vector2f pos = k_shape.getPosition();

	float centerX = pos.x + 20.f;
	float centerY = pos.y;

	switch (attackDirection)
	{
	case KnightAttackDirection::Side:
	{
		// 좌우 공격 히트박스
		attackHitbox.setSize(
			Vector2f(90.f, 55.f));

		if (attackLookRight)
		{
			attackHitbox.setOrigin(
				Vector2f(0.f, 27.5f));

			attackHitbox.setPosition(
				Vector2f(
					pos.x + 40.f,
					pos.y));
		}
		else
		{
			attackHitbox.setOrigin(
				Vector2f(90.f, 27.5f));

			attackHitbox.setPosition(
				Vector2f(
					pos.x,
					pos.y));
		}

		AttackEffectSprite.setOrigin(
			Vector2f(177.5f, 181.f));

		AttackEffectSprite.setPosition(
			Vector2f(
				centerX,
				pos.y + 40.f));

		if (attackLookRight)
		{
			AttackEffectSprite.setScale(
				Vector2f(-0.65f, 0.65f));
		}
		else
		{
			AttackEffectSprite.setScale(
				Vector2f(0.65f, 0.65f));
		}
		break;
	}

	case KnightAttackDirection::Up:
	{
		// 위 공격 히트박스
		attackHitbox.setSize(
			Vector2f(50.f, 70.f));

		attackHitbox.setOrigin(
			Vector2f(25.f, 70.f));

		attackHitbox.setPosition(
			Vector2f(
				centerX,
				centerY));

		// 위 공격 이펙트
		AttackEffectSprite.setOrigin(
			Vector2f(84.5f, 300.f));

		AttackEffectSprite.setPosition(
			Vector2f(
				centerX,
				centerY));

		if (attackLookRight)
		{
			AttackEffectSprite.setScale(
				Vector2f(-0.35f, 0.35f));
		}
		else
		{
			AttackEffectSprite.setScale(
				Vector2f(0.35f, 0.35f));
		}

		break;
	}

	case KnightAttackDirection::Down:
	{
		// 아래 공격 히트박스
		attackHitbox.setSize(
			Vector2f(50.f, 40.f));

		attackHitbox.setOrigin(
			Vector2f(25.f, 0.f));

		attackHitbox.setPosition(
			Vector2f(
				centerX,
				centerY));

		// 아래 공격 이펙트
		AttackEffectSprite.setOrigin(
			Vector2f(91.f, 0.f));

		AttackEffectSprite.setPosition(
			Vector2f(
				centerX,
				centerY));

		if (attackLookRight)
		{
			AttackEffectSprite.setScale(
				Vector2f(-0.35f, 0.35f));
		}
		else
		{
			AttackEffectSprite.setScale(
				Vector2f(0.35f, 0.35f));
		}

		break;
	}
	}
}

void Knight::Reset(float startX, float startY)
{
	// 체력과 위치 초기화
	knighthp = maxknighthp;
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

	//넉백을 받았을 때 초기화
	isHurt = false;
	knockbackDirection = 0.f;
	hurtClock.restart();

	//Animation 초기화
	knightAnimation.Reset(knightSprite);
	wasInAir = false;
	isLanding = false;

	//공격방향 초기화
	attackDirection =
		KnightAttackDirection::Side;

	hasHitThisAttack = false;
	attackLookRight = true;
	isRespawning = false;

	knightSprite.setPosition(Vector2f(startX + 20.f, startY + 15.f));

	//소울 초기화
	soul = 0;
}

void Knight::StartRespawnAnimation()
{
	isRespawning = true;
	isAttacking = false;
	isFocusing = false;
	isHurt = false;

	playerPhysics.Land();

	knightAnimation.SetState(
		KnightAnimationState::Respawn,
		knightSprite);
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

bool Knight::IsDeathAnimationFinished() const
{
	return knightAnimation.IsFinished();
}

void Knight::SetMoveRange(float left, float right)
{
	moveleftlimit = left;
	moverightlimit = right;
}

void Knight::setMaxSoul(float knightmaxsoul)
{
	maxSoul = knightmaxsoul;
}

bool Knight::IsAttacking() const
{
	return isAttacking;
}

FloatRect Knight::GetAttackGlobalBounds() const
{
	return attackHitbox.getGlobalBounds();
}

void Knight::RestoreSoulToMax()
{
	soul = maxSoul;
}

bool Knight::ConsumeHitEffect(sf::Vector2f& outPosition)
{
	if (hitEffectRequested == false)
	{
		return false;
	}

	outPosition = hitEffectPosition;
	hitEffectRequested = false;

	return true;
}

void Knight::SetPosition(const sf::Vector2f& position)
{
	k_shape.setPosition(position);

	knightSprite.setPosition(sf::Vector2f(
		position.x + 20.f,
		position.y + 40.f));
}

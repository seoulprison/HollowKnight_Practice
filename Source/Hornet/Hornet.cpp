#include "Hornet/Hornet.h"
#include <cstdlib>
#include <ctime>
#include "Knight/Knight.h"
#include <iostream>
#include "Physics/GameInfo.h"
#include <cmath>
#include "Audio/SoundManager.h"

using namespace std;
using namespace sf;

//=====================================================================
// 이 파일 안에서만 쓰는 상수 / 도우미 함수
//=====================================================================
namespace
{
	constexpr float kPi = 3.14159265f;
	constexpr float kGroundY = 620.f;
	constexpr float kArenaLeft = 180.f;
	constexpr float kArenaRight = 1080.f;
	constexpr float kSpriteScale = 0.65f;

	// 평소 몸통 히트박스
	const Vector2f kBodySize(40.f, 90.f);
	const Vector2f kBodyOrigin(0.f, 80.f);

	// Needle Thread 원본 크기: 727×113
	constexpr float kThreadTextureWidth = 727.f;
	const Vector2f kThreadOrigin(363.5f, 56.5f);

	float Length(const Vector2f& v)
	{
		return std::sqrt(v.x * v.x + v.y * v.y);
	}

	// 방향만 남기고 길이를 1로 만든다. (길이가 0이면 그대로)
	Vector2f Normalized(const Vector2f& v)
	{
		float length = Length(v);
		return (length != 0.f) ? v / length : v;
	}

	float AngleDegrees(float y, float x)
	{
		return std::atan2(y, x) * 180.f / kPi;
	}

	// toX가 fromX 오른쪽(같은 위치 포함)이면 +1, 왼쪽이면 -1
	float DirectionToward(float fromX, float toX)
	{
		return (toX >= fromX) ? 1.f : -1.f;
	}

	// 패턴별 전조(예고 동작) 시간
	float WarningDurationFor(HornetState pattern)
	{
		switch (pattern)
		{
		case HornetState::Dash:          return 0.45f;
		case HornetState::ThrowNail:     return 0.55f;
		case HornetState::HarpoonThread: return 0.50f;
		case HornetState::Stamp:         return 0.40f;
		case HornetState::Jump:          return 0.25f;
		case HornetState::Backstep:      return 0.30f;
		default:                         return 0.20f;
		}
	}
}

//=====================================================================
// 패턴 선택
//=====================================================================

// 1~100 난수로 다음 패턴을 고른다. 오른쪽 주석이 각 패턴의 확률.
HornetState Hornet::ChooseNextPattern() const
{
	int number = rand() % 100 + 1;

	if (number <= 5)  return HornetState::Step;          // 5%
	if (number <= 10) return HornetState::Backstep;      // 5%
	if (number <= 32) return HornetState::Jump;          // 22%
	if (number <= 62) return HornetState::Dash;          // 30%
	if (number <= 90) return HornetState::ThrowNail;     // 28%
	if (number <= 93) return HornetState::HarpoonThread; // 3%
	return HornetState::Stamp;                           // 7%
}

// 점프 후에 이어질 행동을 고른다.
JumpFollowUp Hornet::ChooseJumpFollowUp() const
{
	int roll = rand() % 100 + 1;

	if (m_phase == Hornetphase::phase1)
	{
		// 1페이즈에는 공중 대쉬 없음
		if (roll <= 40) return JumpFollowUp::Land;          // 40%
		if (roll <= 70) return JumpFollowUp::Step;          // 30%
		if (roll <= 82) return JumpFollowUp::HarpoonThread; // 12%
		return JumpFollowUp::Stamp;                         // 18%
	}

	// 2·3페이즈에는 공중 대쉬 추가
	if (roll <= 30) return JumpFollowUp::Land;          // 30%
	if (roll <= 50) return JumpFollowUp::Step;          // 20%
	if (roll <= 68) return JumpFollowUp::HarpoonThread; // 18%
	if (roll <= 84) return JumpFollowUp::Stamp;         // 16%
	return JumpFollowUp::AirDash;                       // 16%
}

// 다음 패턴을 정하고 전조 상태로 들어간다.
void Hornet::StartBeforePattern()
{
	nextpattern = ChooseNextPattern();
	m_currentWarningDuration = WarningDurationFor(nextpattern);

	m_state = HornetState::BeforePattern;
	beforePatternTimer.restart();
}

//Hornet 생성자
Hornet::Hornet(float startX, float startY): hornetSprite(hornetTexture), dashEffectSprite(dashEffectTexture), 
needleSprite(needleTexture), needleThreadSprite(needleThreadTexture), throwEffectSprite(throwEffectTexture), sphereBallSprite(sphereBallTexture),

m_speed(100.f), m_dashDuration(0.3f), 
t_speed(650.0f), stampPatterns(StampPatterns::Chase)
{
	//Hornet의 히트박스
	m_shape.setSize(Vector2f(40.f, 90.f));
	m_shape.setOrigin(Vector2f(0.f, 80.f));
	m_shape.setFillColor(Color::Red);
	m_shape.setOutlineColor(Color::Red);
	m_shape.setPosition(sf::Vector2f(startX, startY));

	//호넷이 들고다니는 바늘의 히트박스
	t_shape.setSize(Vector2f(40.f, 10.f));
	t_shape.setOrigin(Vector2f(20.f, 5.f));
	t_shape.setFillColor(Color::Cyan);
	t_shape.setOutlineColor(Color::Cyan);

	m_phase = Hornetphase::phase1;

	//하푼 스레드 히트박스
	threadHitBox.setRadius(threadRadius);
	threadHitBox.setOrigin({ threadRadius,threadRadius });
	threadHitBox.setFillColor(Color::Green);
	threadHitBox.setOutlineColor(Color::Green);

	//호넷의 점프를 위해서 상속받은것들.(나이트와 다른 물리 사용해야됨)
	hornetPhysics.SetPhysicsSimulate(true);
	hornetPhysics.SetJumpForce(-800.f);
	hornetPhysics.SetGravity(2200.f);

	m_state = HornetState::StartBossFight;
	
	//==============애니메이션=================//
	//Hornet Idle Animaiton
	if (hornetAnimation.H_LoadIdle("Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Idle", 6))
	{
		hornetAnimation.H_Reset(hornetSprite);
		hornetSprite.setOrigin(
			Vector2f(190.f, 223.f));

		hornetSprite.setScale(
			Vector2f(0.55f, 0.55f));
	}
	else
	{
		cout << "Hornet idle 애니메이션 로드 실패" << endl;
	}

	//Hornet Start Boss Fight Animation
	if (!hornetAnimation.H_LoadStartBossFight("Assets/HollowKnihgtanimation/Hornet_Sprite/Horent_BossFightStartMotion", 14))
	{
		cout << "Hornet Start Boss Fight 애니메이션 로드 실패" << endl;
	}

	//Hornet Run Animation
	if (!hornetAnimation.H_LoadRun(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Run",
		8))
	{
		cout << "Hornet Run 애니메이션 로드 실패" << endl;
	}

	//Hornet Jump Animation
	if (!hornetAnimation.H_LoadJump(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Jump",
		9))
	{
		cout << "Hornet Jump 애니메이션 로드 실패" << endl;
	}

	//Hornet Fall Animation
	if (!hornetAnimation.H_LoadFall(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Fall",
		4))
	{
		cout << "Hornet Fall 애니메이션 로드 실패" << endl;
	}

	//Hornet Land Animation
	if (!hornetAnimation.H_LoadLand(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Land",
		6))
	{
		cout << "Hornet Land 애니메이션 로드 실패" << endl;
	}


	//Hornet Dash Animation
	if (!hornetAnimation.H_LoadGroundDash(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_GDash",
		2))
	{
		cout << "Hornet GroundDash 로드 실패" << endl;
	}

	//Hornet Dash Recover Animation 
	if (!hornetAnimation.H_LoadDashRecover(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_DashRecover",
		6))
	{
		cout << "Hornet DashRecover 로드 실패" << endl;
	}

	//Hornet Air Dash Animation
	if (!hornetAnimation.H_LoadAirDash(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_AirDash",
		2))
	{
		cout << "Hornet AirDash 로드 실패" << endl;
	}

	//Hornet Dash Effect Animation
	if (!hornetAnimation.H_LoadGroundDashEffect(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_GDashEffect",
		6))
	{
		cout << "GroundDash Effect 로드 실패" << endl;
	}
	
	//Hornet Air Dash Effect Animation
	if (!hornetAnimation.H_LoadAirDashEffect(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_AirDashEffect",
		5))
	{
		cout << "AirDash Effect 로드 실패" << endl;
	}

	//Hornet Throw Start Animation
	if (!hornetAnimation.H_LoadThrowStart(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_throwStart",
		2))
	{
		cout << "Hornet ThrowStart 로드 실패" << endl;
	}

	//Hornet Throw Animation
	if (!hornetAnimation.H_LoadThrow(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Throw",
		6))
	{
		cout << "Hornet Throw 로드 실패" << endl;
	}

	//HornetThrowRecover Animation
	if (!hornetAnimation.H_LoadThrowRecover(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_ThrowRecvoer",
		6))
	{
		cout << "Hornet ThrowRecover 로드 실패" << endl;
	}

	//Hornet Needle Animation
	if (hornetAnimation.H_LoadNeedle(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Needle",
		3))
	{
		hornetAnimation.H_ResetNeedle(
			needleSprite);
	}
	else
	{
		cout << "Hornet Needle 로드 실패" << endl;
	}

	//Hornet Needle Thread Animation
	if (hornetAnimation.H_LoadNeedleThread(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Thread",
		6))
	{
		hornetAnimation.H_ResetNeedleThread(
			needleThreadSprite);
	}
	else
	{
		cout << "Hornet Needle Thread 로드 실패" << endl;
	}

	//Throw Effect animaiton
	if (!hornetAnimation.H_LoadThrowEffect(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_ThrowEffect",
		3))
	{
		cout << "Hornet ThrowEffect 로드 실패" << endl;
	}

	//Ground Sphere Pattern Animation
	if (!hornetAnimation.H_LoadGroundHarpoonAntic(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_HarpoonThreadGround",
		10))
	{
		cout << "Ground Harpoon Antic 로드 실패"	<< endl;
	}

	//Ground Harpoon Attack Animation
	if (!hornetAnimation.H_LoadGroundHarpoonAttack(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_HarpoonThreadAttack",
		9))
	{
		cout << "Ground Harpoon Attack 로드 실패"<< endl;
	}

	//Ground Harpoon Attack Recover
	if (!hornetAnimation.H_LoadGroundHarpoonRecover(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_HapoonThreadRecoverGround",
		2))
	{
		cout << "Ground Harpoon Recover 로드 실패"
			<< endl;
	}

	//Sphere Ball Animation
	if (!hornetAnimation.H_LoadSphereBall(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/HapoonThread_thread",
		9))
	{
		cout << "Sphere Ball 로드 실패"
			<< endl;
	}

	//Air Harpoon Antic Animation
	if (!hornetAnimation.H_LoadAirHarpoonAntic(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_HapoonThreadAir",
		7))
	{
		cout << "Air Harpoon Antic 로드 실패"
			<< endl;
	}

	//Air Harpoon Recover Animation
	if (!hornetAnimation.H_LoadAirHarpoonRecover(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_HapoonThreadRecoverAir",
		3))
	{
		cout << "Air Harpoon Recover 로드 실패"
			<< endl;
	}

	//Stun Animation
	hornetAnimation.H_LoadStunGround(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Stun_Ground",
		6);

	hornetAnimation.H_LoadStunAir(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Stun_Air",
		6);

	hornetAnimation.H_LoadStunRecover(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_StunRecover",
		2);

	//Wounded Animation load
	if (!hornetAnimation.H_LoadWounded(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Death",
		9))
	{
		cout << "Hornet Wounded 로드 실패" << endl;
	}

	//Evade Animation Load
	if (!hornetAnimation.H_LoadEvade(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Evade",
		3))
	{
		cout << "Hornet Evade 로드 실패" << endl;
	}


	//Point Animation Load
	if (!hornetAnimation.H_LoadPoint(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Point",
		8))
	{
		cout << "Hornet Point 로드 실패" << endl;
	}


	//Point End Animation Load
	if (!hornetAnimation.H_LoadPointEnd(
		"Assets/HollowKnihgtanimation/Hornet_Sprite/Hornet_Point_End",
		7))
	{
		cout << "Hornet Point End 로드 실패" << endl;
	}
}

//=====================================================================
// Update: 한 프레임 동안 호넷이 하는 일을 순서대로 호출한다.
// 각 단계의 실제 내용은 아래 함수들에 있다.
//=====================================================================
void Hornet::Update(float deltaTime, const Vector2f& playerPos, bool IsInAir)
{
	if (isHornetDead == false)
	{
		// 1) 현재 상태(패턴)에 맞는 행동
		UpdateState(deltaTime, playerPos);

		// 2) 이동 / 물리
		UpdateEscapeThread(deltaTime);

		if (isNailThrowing == false)
		{
			AttachNailToHand();
		}

		bool isInAir = ApplyPhysics(deltaTime);

		// 전조 중에는 항상 플레이어를 바라본다
		if (m_state == HornetState::BeforePattern)
		{
			HornetLooksRight = playerPos.x > m_shape.getPosition().x;
		}

		// 3) 이펙트 스프라이트 위치/회전
		UpdateNeedleEffects(deltaTime);
		UpdateThrowEffect(deltaTime);
		UpdateSphereBall();
		UpdateDashEffectTransform();
		UpdateNeedleThreadSprite(deltaTime);

		// 4) 호넷 애니메이션
		hornetAnimation.H_SetState(ChooseAnimationState(), hornetSprite);
		hornetAnimation.H_Update(deltaTime, hornetSprite);

		// Land 애니메이션 종료 확인
		if (isLanding && m_state != HornetState::Stamp && hornetAnimation.H_IsFinished())
		{
			isLanding = false;
		}

		// 현재 공중 상태를 다음 프레임용으로 저장
		wasInAir = isInAir;

		UpdateSpriteTransform();

		if (IsDashing())
		{
			hornetAnimation.H_UpdateDashEffect(deltaTime, dashEffectSprite, UsesAirDashEffect());
		}
	}

	ClampToArena();
}

//=====================================================================
// 상태 머신: 현재 상태에 맞는 함수로 보낸다.
//=====================================================================
void Hornet::UpdateState(float deltaTime, const Vector2f& playerPos)
{
	switch (m_state)
	{
	// 애니메이션이 끝나면 다음 패턴으로 넘어가는 상태들
	// (StartBossFight: 시작 연출, 나머지: 패턴 후딜레이)
	case HornetState::StartBossFight:
	case HornetState::DashRecover:
	case HornetState::ThrowRecover:
	case HornetState::StunRecover:
		if (hornetAnimation.H_IsFinished())
		{
			StartBeforePattern();
		}
		break;

	case HornetState::BeforePattern:   UpdateBeforePattern(playerPos);          break;
	case HornetState::Step:            UpdateStep(deltaTime);                   break;
	case HornetState::Jump:            UpdateJump(playerPos);                   break;
	case HornetState::HarpoonAirAntic: UpdateHarpoonAirAntic();                 break;
	case HornetState::Dash:            UpdateDash(deltaTime);                   break;
	case HornetState::ThrowNail:       UpdateThrowNail(deltaTime, playerPos);   break;
	case HornetState::Stun:            UpdateStun();                            break;
	case HornetState::ReturnNail:      UpdateReturnNail(deltaTime);             break;
	case HornetState::HarpoonThread:   UpdateHarpoonThread(deltaTime);          break;
	case HornetState::HarpoonRecover:  UpdateHarpoonRecover();                  break;
	case HornetState::Stamp:           UpdateStamp(deltaTime, playerPos);       break;
	case HornetState::Wounded:         UpdateWounded();                         break;
	case HornetState::EscapeAntic:     UpdateEscapeAntic();                     break;
	case HornetState::Escape:          UpdateEscape(deltaTime);                 break;

	// 바늘이 최대치로 갔을 때 잠깐 멈춘다
	case HornetState::NailMaxRange:
		if (hornetAnimation.H_IsNeedleThreadFinished())
		{
			m_state = HornetState::ReturnNail;
		}
		break;

	// 백스텝은 착지하면 끝
	case HornetState::Backstep:
		if (hornetPhysics.isGrounded())
		{
			StartBeforePattern();
		}
		break;

	default:
		break;
	}
}

//=====================================================================
// 전조 -> 패턴 시작
//=====================================================================
void Hornet::UpdateBeforePattern(const Vector2f& playerPos)
{
	bool warningFinished = false;

	// 돌진/바늘/하푼은 전조 애니메이션이 끝날 때까지, 나머지는 정해진 시간만큼 기다린다
	if (nextpattern == HornetState::Dash ||
		nextpattern == HornetState::ThrowNail ||
		nextpattern == HornetState::HarpoonThread)
	{
		warningFinished = hornetAnimation.H_IsFinished();
	}
	else
	{
		warningFinished = beforePatternTimer.getElapsedTime().asSeconds() >= m_currentWarningDuration;
	}

	if (warningFinished)
	{
		m_state = nextpattern;
		BeginPattern(nextpattern, playerPos);
	}
}

void Hornet::BeginPattern(HornetState pattern, const Vector2f& playerPos)
{
	switch (pattern)
	{
	case HornetState::Dash:          BeginDash(playerPos);     break;
	case HornetState::HarpoonThread: BeginHarpoonThread();     break;
	case HornetState::Stamp:         BeginStamp();             break;
	case HornetState::Step:          BeginStep(playerPos);     break;
	case HornetState::Jump:          BeginJump(playerPos);     break;
	case HornetState::Backstep:      BeginBackstep(playerPos); break;

	case HornetState::ThrowNail:
		RandomPatternYell();
		GetSoundManager().PlayHornetNeedle();
		break;

	default:
		break;
	}
}

void Hornet::BeginDash(const Vector2f& playerPos)
{
	GetSoundManager().PlayHornetDash();
	RandomPatternYell();
	m_isAirDash = false;

	// 플레이어와 자신의 위치를 비교하여 좌 / 우 대쉬를 결정함
	if (playerPos.x > m_shape.getPosition().x)
	{
		m_dashDirection = Vector2f(1.f, 0.f);
	}
	else
	{
		m_dashDirection = Vector2f(-1.f, 0.f);
	}

	HornetLooksRight = m_dashDirection.x >= 0.f;
	m_dashTimer.restart();
	hornetAnimation.H_ResetDashEffect(dashEffectSprite, false);
}

void Hornet::BeginHarpoonThread()
{
	RandomPatternYell();
	GetSoundManager().PlayHornetHarpoon();
	StartHarpoonThread();
}

// 지상/공중 하푼 공통: 타이머와 구체 애니메이션을 처음부터
void Hornet::StartHarpoonThread()
{
	threadTimer.restart();
	hornetAnimation.H_ResetSphereBall(sphereBallSprite);
}

void Hornet::BeginStamp()
{
	stampPatterns = StampPatterns::StampRise;
	RandomPatternYell();

	hornetPhysics.Jump();
}

void Hornet::BeginStep(const Vector2f& playerPos)
{
	m_stepDirection = DirectionToward(m_shape.getPosition().x, playerPos.x);
	HornetLooksRight = m_stepDirection > 0.f;

	m_stepTimer.restart();
	m_state = HornetState::Step;
}

void Hornet::BeginJump(const Vector2f& playerPos)
{
	float playerDirection = DirectionToward(m_shape.getPosition().x, playerPos.x);
	GetSoundManager().PlayHornetJump();

	// 플레이어 쪽 또는 반대쪽으로 무작위 점프
	m_jumpDirection = (rand() % 2 == 0) ? playerDirection : -playerDirection;

	// 점프 이동 방향을 바라보게 함
	HornetLooksRight = m_jumpDirection > 0.f;

	hornetPhysics.JumpWithDirection(m_jumpDirection, 260.f);
	m_jumpTimer.restart();

	// 상승 시작 후 0.08~0.20초 사이에 하푼 발동
	m_airHarpoonDelay = 0.08f + (rand() % 13) * 0.01f;
	m_isAirHarpoon = false;

	m_jumpfollowup = ChooseJumpFollowUp();

	// 공격으로 이어지는 경우 미리 기합/효과음
	switch (m_jumpfollowup)
	{
	case JumpFollowUp::HarpoonThread:
		RandomPatternYell();
		GetSoundManager().PlayHornetHarpoon();
		break;

	case JumpFollowUp::Stamp:
		RandomPatternYell();
		break;

	case JumpFollowUp::AirDash:
		RandomPatternYell();
		GetSoundManager().PlayHornetDash();
		break;

	default:
		break;
	}
}

void Hornet::BeginBackstep(const Vector2f& playerPos)
{
	// 백스텝을 하면서 laugh 사운드 두 개 중 하나가 랜덤으로 나옴
	if (rand() % 2 == 0)
	{
		GetSoundManager().PlayHornetBackStep1();
	}
	else
	{
		GetSoundManager().PlayHornetBackStep2();
	}

	// 플레이어 반대 방향으로 점프
	m_jumpDirection = -DirectionToward(m_shape.getPosition().x, playerPos.x);
	HornetLooksRight = m_jumpDirection > 0.f;

	hornetPhysics.JumpWithDirection(m_jumpDirection, 600.f);
}

//=====================================================================
// 상태별 업데이트
//=====================================================================
void Hornet::UpdateStep(float deltaTime)
{
	const float stepSpeed = 200.f;
	m_shape.move(Vector2f(m_stepDirection * stepSpeed * deltaTime, 0.f));

	if (m_stepTimer.getElapsedTime().asSeconds() >= m_stepDuration)
	{
		StartBeforePattern();
	}
}

void Hornet::UpdateJump(const Vector2f& playerPos)
{
	// 상승 중: 공중 하푼
	if (m_jumpfollowup == JumpFollowUp::HarpoonThread &&
		hornetPhysics.isRising() &&
		m_jumpTimer.getElapsedTime().asSeconds() >= m_airHarpoonDelay)
	{
		m_isAirHarpoon = true;
		hornetPhysics.StopInAir();
		m_state = HornetState::HarpoonAirAntic;
		return;
	}

	// 하강 시작: 공중에서 멈춘 뒤 스탬프
	if (m_jumpfollowup == JumpFollowUp::Stamp && hornetPhysics.isFalling())
	{
		FreezeAndAimStamp(playerPos);
		m_state = HornetState::Stamp;
		return;
	}

	// 하강 시작: 플레이어를 향해 공중 대쉬
	if (m_jumpfollowup == JumpFollowUp::AirDash && hornetPhysics.isFalling())
	{
		hornetPhysics.StopInAir();

		m_dashDirection = Normalized(playerPos - m_shape.getPosition());
		m_isAirDash = true;
		HornetLooksRight = m_dashDirection.x >= 0.f;

		m_dashTimer.restart();
		hornetAnimation.H_ResetDashEffect(dashEffectSprite, true);

		m_state = HornetState::Dash;
		return;
	}

	// 착지 후 행동
	if (hornetPhysics.isGrounded())
	{
		if (m_jumpfollowup == JumpFollowUp::Land)
		{
			StartBeforePattern();
		}
		else if (m_jumpfollowup == JumpFollowUp::Step)
		{
			BeginStep(playerPos);
		}
	}
}

// 공중에서 멈추고, 그 순간 플레이어 쪽 대각선 아래로 내려찍을 방향을 고정한다.
void Hornet::FreezeAndAimStamp(const Vector2f& playerPos)
{
	hornetPhysics.StopInAir();

	m_dashDirection = Normalized(Vector2f(playerPos.x - m_shape.getPosition().x, 250.f));
	HornetLooksRight = m_dashDirection.x >= 0.f;

	stampPatterns = StampPatterns::StampWait;
	stampWaitDuration = 0.2f + (rand() % 11) * 0.01f;
	stampWaitTimer.restart();
}

void Hornet::UpdateHarpoonAirAntic()
{
	if (hornetAnimation.H_IsFinished())
	{
		StartHarpoonThread();
		m_state = HornetState::HarpoonThread;
	}
}

void Hornet::UpdateDash(float deltaTime)
{
	// 대쉬 중에는 납작하고 긴 히트박스
	m_shape.setSize(Vector2f(100.f, 50.f));

	if (m_dashDirection.x >= 0.f)
	{
		m_shape.setOrigin(Vector2f(20.f, 55.f)); // 오른쪽 대쉬
	}
	else
	{
		m_shape.setOrigin(Vector2f(80.f, 55.f)); // 왼쪽 대쉬
	}

	if (m_dashDirection.y < 0.f && hornetPhysics.isGrounded())
	{
		hornetPhysics.AirBone();
	}

	const float dashSpeed = 1000.f;
	m_shape.move(m_dashDirection * dashSpeed * deltaTime);

	// AirDash 중 바닥에 닿으면 즉시 종료
	if (m_isAirDash && m_shape.getPosition().y >= kGroundY)
	{
		m_shape.setPosition(Vector2f(m_shape.getPosition().x, kGroundY));
		hornetPhysics.Land();
		ResetBodyHitbox();

		m_isAirDash = false;
		m_jumpfollowup = JumpFollowUp::Land;
		m_state = HornetState::Jump;
		return;
	}

	if (m_dashTimer.getElapsedTime().asSeconds() >= m_dashDuration)
	{
		ResetBodyHitbox();

		if (m_isAirDash)
		{
			m_isAirDash = false;
			m_jumpfollowup = JumpFollowUp::Land;
			m_state = HornetState::Jump;
		}
		else
		{
			// 지상 Dash만 후딜 재생
			m_state = HornetState::DashRecover;
		}
	}
}

void Hornet::UpdateThrowNail(float deltaTime, const Vector2f& playerPos)
{
	if (isNailThrowing == false)
	{
		// 던지기 시작
		Vector2f hornetPos = m_shape.getPosition();
		t_shape.setPosition(Vector2f(hornetPos.x + 50.f, hornetPos.y - 35.f));

		if (m_phase == Hornetphase::phase1)
		{
			// 1페이즈: x축으로만 던진다
			nailDirection = (playerPos.x < hornetPos.x) ? Vector2f(-1.f, 0.f) : Vector2f(1.f, 0.f);
		}
		else
		{
			// 2·3페이즈: 플레이어 방향(대각선 포함)으로 던진다
			nailDirection = Normalized(playerPos - hornetPos);
		}

		HornetLooksRight = nailDirection.x >= 0.f;

		isNailThrowing = true;
		isThrowEffectPlaying = true;
		hornetAnimation.H_ResetThrowEffect(throwEffectSprite);
		hornetAnimation.H_ResetNeedle(needleSprite);
		nailThrowClock.restart();
	}
	else
	{
		// 날아가는 중
		t_shape.move(nailDirection * t_speed * deltaTime);

		if (nailThrowClock.getElapsedTime().asSeconds() >= 0.75f)
		{
			m_state = HornetState::NailMaxRange;
			hornetAnimation.H_ResetNeedleThread(needleThreadSprite);
		}
	}

	ResetBodyHitbox();
}

void Hornet::UpdateStun()
{
	if (staggerClock.getElapsedTime().asSeconds() >= staggerDuration)
	{
		m_state = HornetState::StunRecover;
		hornetAnimation.H_SetState(HornetAnimationState::StunRecover, hornetSprite);
	}
}

void Hornet::UpdateReturnNail(float deltaTime)
{
	Vector2f toHornet = m_shape.getPosition() - t_shape.getPosition();
	float distance = Length(toHornet);

	returnDirection = Normalized(toHornet);
	t_shape.move(returnDirection * t_speed * deltaTime);

	// 호넷과 바늘이 가까워지면 회수 완료
	if (distance <= 15.f)
	{
		isNailThrowing = false;
		m_state = HornetState::ThrowRecover;
	}
}

void Hornet::UpdateHarpoonThread(float deltaTime)
{
	isThreadHapoon = true;

	Vector2f hornetPos = m_shape.getPosition();
	threadHitBox.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y - 55.f));

	hornetAnimation.H_UpdateSphereBall(deltaTime, sphereBallSprite);

	if (threadTimer.getElapsedTime().asSeconds() >= threadDuration)
	{
		isThreadHapoon = false;
		m_state = HornetState::HarpoonRecover;
	}
}

void Hornet::UpdateHarpoonRecover()
{
	if (!hornetAnimation.H_IsFinished())
	{
		return;
	}

	if (m_isAirHarpoon)
	{
		// 공중 하푼이었다면 다시 떨어지는 점프 상태로
		m_isAirHarpoon = false;
		m_jumpfollowup = JumpFollowUp::Land;
		m_state = HornetState::Jump;
	}
	else
	{
		StartBeforePattern();
	}
}

// 스탬프: 상승 -> 정점에서 대기 -> 대각선 내려찍기 -> 착지
void Hornet::UpdateStamp(float deltaTime, const Vector2f& playerPos)
{
	switch (stampPatterns)
	{
	case StampPatterns::StampRise:
		if (hornetPhysics.isFalling())
		{
			FreezeAndAimStamp(playerPos);
		}
		break;

	case StampPatterns::StampWait:
		if (stampWaitTimer.getElapsedTime().asSeconds() >= stampWaitDuration)
		{
			stampPatterns = StampPatterns::StampDash;
			hornetAnimation.H_ResetDashEffect(dashEffectSprite, true);
		}
		break;

	case StampPatterns::StampDash:
	{
		m_shape.setSize(Vector2f(60.f, 40.f));

		const float stampSpeed = 1200.0f;
		m_shape.move(m_dashDirection * stampSpeed * deltaTime);

		if (m_shape.getPosition().y >= kGroundY)
		{
			m_shape.setPosition({ m_shape.getPosition().x, kGroundY });
			hornetPhysics.Land();
			ResetBodyHitbox();

			stampPatterns = StampPatterns::StampLand;
			isLanding = true;
		}
		break;
	}

	case StampPatterns::StampLand:
		if (hornetAnimation.H_IsFinished())
		{
			isLanding = false;
			stampPatterns = StampPatterns::Chase;
			StartBeforePattern();
		}
		break;

	default:
		break;
	}
}

void Hornet::UpdateWounded()
{
	if (hornetAnimation.H_IsFinished())
	{
		// 오른쪽 위 화면 밖에 실을 걸고 도망친다
		escapeAnchor = Vector2f(m_shape.getPosition().x + 150.f, -50.f);

		hornetAnimation.H_ResetNeedleThread(needleThreadSprite);

		escapeAnticClock.restart();
		m_state = HornetState::EscapeAntic;
	}
}

void Hornet::UpdateEscapeAntic()
{
	if (escapeAnticClock.getElapsedTime().asSeconds() >= escapeAnticDuration)
	{
		escapeDirection = Normalized(escapeAnchor - m_shape.getPosition());
		m_state = HornetState::Escape;
	}
}

void Hornet::UpdateEscape(float deltaTime)
{
	m_shape.move(escapeDirection * escapeSpeed * deltaTime);

	if (m_shape.getPosition().y < -100.f)
	{
		escapeFinished = true;
		isHornetDead = true;
	}
}

//=====================================================================
// 이동 / 물리 / 히트박스
//=====================================================================
void Hornet::ResetBodyHitbox()
{
	m_shape.setSize(kBodySize);
	m_shape.setOrigin(kBodyOrigin);
}

// 진행 중인 공격을 모두 취소한다. (스턴, 패배 시)
void Hornet::CancelAttacks()
{
	isNailThrowing = false;
	isThrowEffectPlaying = false;
	isThreadHapoon = false;
	m_isAirDash = false;
	m_isAirHarpoon = false;
}

// 바늘을 던지지 않을 때는 손에 들고 다닌다
void Hornet::AttachNailToHand()
{
	Vector2f hornetPos = m_shape.getPosition();
	float offsetX = HornetLooksRight ? -10.f : 10.f;

	t_shape.setPosition(Vector2f(hornetPos.x + offsetX, hornetPos.y - 35.f));
}

// 중력을 적용하고, 이번 프레임에 공중에 있는지 돌려준다.
bool Hornet::ApplyPhysics(float deltaTime)
{
	if (!ShouldPausePhysics())
	{
		hornetPhysics.UpdatePhysics(m_shape, deltaTime);
	}

	bool isInAir = !hornetPhysics.isGrounded();

	// 방금 착지했다면 Land 애니메이션
	if (wasInAir && !isInAir)
	{
		isLanding = true;
	}

	return isInAir;
}

// 호넷 좌우 이동 제한
void Hornet::ClampToArena()
{
	FloatRect hornetBounds = m_shape.getGlobalBounds();

	if (hornetBounds.position.x < kArenaLeft)
	{
		m_shape.move(Vector2f(kArenaLeft - hornetBounds.position.x, 0.f));
	}

	hornetBounds = m_shape.getGlobalBounds();
	float hornetRight = hornetBounds.position.x + hornetBounds.size.x;

	if (hornetRight > kArenaRight)
	{
		m_shape.move(Vector2f(kArenaRight - hornetRight, 0.f));
	}
}

//=====================================================================
// 상태를 묻는 작은 함수들 (같은 조건식이 여러 곳에 반복되던 것)
//=====================================================================
bool Hornet::IsDashing() const
{
	return m_state == HornetState::Dash ||
		(m_state == HornetState::Stamp && stampPatterns == StampPatterns::StampDash);
}

bool Hornet::UsesAirDashEffect() const
{
	return (m_state == HornetState::Dash && m_isAirDash) ||
		(m_state == HornetState::Stamp && stampPatterns == StampPatterns::StampDash);
}

// 공중 대쉬 / 스탬프 대기·내려찍기: 몸을 대각선으로 기울이는 상태
bool Hornet::IsDiveRotating() const
{
	return (m_state == HornetState::Dash && m_isAirDash) ||
		(m_state == HornetState::Stamp &&
			(stampPatterns == StampPatterns::StampWait ||
				stampPatterns == StampPatterns::StampDash));
}

// 잠깐 물리 법칙을 멈추는 경우들 (공중에서 멈춰 있는 선/후 딜레이)
bool Hornet::ShouldPausePhysics() const
{
	return m_state == HornetState::HarpoonAirAntic ||
		m_state == HornetState::HarpoonThread ||
		(m_state == HornetState::HarpoonRecover && m_isAirHarpoon) ||
		IsDiveRotating();
}

// 원본 이미지가 왼쪽을 보고 있어서, 오른쪽을 볼 때 좌우 반전(-)한다
float Hornet::FacingScaleX() const
{
	return HornetLooksRight ? -kSpriteScale : kSpriteScale;
}

//=====================================================================
// 이펙트 스프라이트
//=====================================================================

// from -> to 사이에 실 스프라이트를 늘어뜨린다 (위치 + 회전)
void Hornet::PlaceThreadBetween(const Vector2f& from, const Vector2f& to)
{
	Vector2f threadVector = to - from;

	needleThreadSprite.setOrigin(kThreadOrigin);
	needleThreadSprite.setPosition((from + to) / 2.f);
	needleThreadSprite.setRotation(sf::degrees(AngleDegrees(threadVector.y, threadVector.x)));
}

// 대쉬 방향에 맞게 스프라이트를 기울인다 (호넷 본체, 대쉬 이펙트 공통)
void Hornet::ApplyDiveRotation(Sprite& sprite) const
{
	float angle = AngleDegrees(m_dashDirection.y, std::abs(m_dashDirection.x));

	if (m_dashDirection.x >= 0.f)
	{
		sprite.setScale(Vector2f(-kSpriteScale, kSpriteScale));
		sprite.setRotation(sf::degrees(angle));
	}
	else
	{
		sprite.setScale(Vector2f(kSpriteScale, kSpriteScale));
		sprite.setRotation(sf::degrees(-angle));
	}
}

// 도주할 때 화면 위에 걸어둔 실
void Hornet::UpdateEscapeThread(float deltaTime)
{
	if (m_state != HornetState::EscapeAntic && m_state != HornetState::Escape)
	{
		return;
	}

	hornetAnimation.H_UpdateNeedleThread(deltaTime, needleThreadSprite);

	Vector2f hornetAttachPoint(m_shape.getPosition().x + 20.f, m_shape.getPosition().y - 35.f);

	PlaceThreadBetween(hornetAttachPoint, escapeAnchor);

	// TODO(버그 의심): 이 크기는 같은 프레임의 UpdateNeedleThreadSprite()에서
	// (0.65, 0.65)로 다시 덮어써지므로 실제로는 적용되지 않는다. (원래 코드와 동일)
	float threadLength = Length(escapeAnchor - hornetAttachPoint);
	needleThreadSprite.setScale(Vector2f(threadLength / kThreadTextureWidth, 0.65f));
}

// 날아가는 바늘과, 호넷과 바늘을 잇는 실
void Hornet::UpdateNeedleEffects(float deltaTime)
{
	if (!isNailThrowing)
	{
		return;
	}

	hornetAnimation.H_UpdateNeedle(deltaTime, needleSprite);

	// 바늘 스프라이트가 t_shape(바늘 히트박스)를 따라간다
	Vector2f needlePos = t_shape.getPosition();

	needleSprite.setOrigin(Vector2f(140.f, 10.5f));
	needleSprite.setScale(Vector2f(0.45f, 0.45f));
	needleSprite.setPosition(Vector2f(needlePos.x + 20.f, needlePos.y + 5.f));

	float angle = AngleDegrees(nailDirection.y, nailDirection.x);
	needleSprite.setRotation(sf::degrees(angle + 180.f));
	t_shape.setRotation(sf::degrees(angle));

	// 호넷 손 -> 바늘 사이의 실
	Vector2f hornetAttachPoint(m_shape.getPosition().x + 20.f, m_shape.getPosition().y - 35.f);
	Vector2f needleAttachPoint(needlePos.x + 20.f, needlePos.y + 5.f);

	PlaceThreadBetween(hornetAttachPoint, needleAttachPoint);
}

void Hornet::UpdateThrowEffect(float deltaTime)
{
	if (!isThrowEffectPlaying)
	{
		return;
	}

	hornetAnimation.H_UpdateThrowEffect(deltaTime, throwEffectSprite);

	if (hornetAnimation.H_IsThrowEffectFinished())
	{
		isThrowEffectPlaying = false;
		return;
	}

	Vector2f hornetPos = m_shape.getPosition();

	throwEffectSprite.setOrigin(Vector2f(0.f, 50.f));
	throwEffectSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y));

	// 던지기 이펙트는 호넷 본체와 반대로 뒤집는다
	throwEffectSprite.setScale(Vector2f(-FacingScaleX(), kSpriteScale));
}

void Hornet::UpdateSphereBall()
{
	if (isThreadHapoon)
	{
		sphereBallSprite.setOrigin(Vector2f(225.5f, 224.5f));
		sphereBallSprite.setScale(Vector2f(kSpriteScale, kSpriteScale));
		sphereBallSprite.setPosition(threadHitBox.getPosition());
	}
}

void Hornet::UpdateDashEffectTransform()
{
	if (!IsDashing())
	{
		return;
	}

	Vector2f hornetPos = m_shape.getPosition();

	if (UsesAirDashEffect())
	{
		// 공중 대쉬 / 스탬프: 대쉬 방향으로 기울어진 이펙트
		dashEffectSprite.setOrigin(Vector2f(0.f, 286.5f));
		ApplyDiveRotation(dashEffectSprite);
		dashEffectSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y - 10.f));
	}
	else
	{
		// 지상 대쉬: 수평 이펙트
		dashEffectSprite.setOrigin(Vector2f(0.f, 337.f));
		dashEffectSprite.setRotation(sf::degrees(0.f));
		dashEffectSprite.setScale(Vector2f(FacingScaleX(), kSpriteScale));
		dashEffectSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y));
	}
}

void Hornet::UpdateNeedleThreadSprite(float deltaTime)
{
	// 바늘이 최대치로 갔을 때 실 애니메이션 재생
	if (m_state == HornetState::NailMaxRange)
	{
		hornetAnimation.H_UpdateNeedleThread(deltaTime, needleThreadSprite);
	}

	needleThreadSprite.setOrigin(kThreadOrigin);
	needleThreadSprite.setScale(Vector2f(kSpriteScale, kSpriteScale));
}

//=====================================================================
// 호넷 본체 애니메이션 / 스프라이트
//=====================================================================

// 현재 상태에 맞는 애니메이션을 고른다. 위에 있는 조건일수록 우선순위가 높다.
// (스턴/패배 등은 다른 애니메이션보다 먼저 확인해야 한다)
HornetAnimationState Hornet::ChooseAnimationState() const
{
	using Anim = HornetAnimationState;

	const bool isJumpLike = m_state == HornetState::Jump || m_state == HornetState::Backstep;

	if (m_state == HornetState::StartBossFight) return Anim::StartBossFight;
	if (m_state == HornetState::Wounded)        return Anim::Wounded;

	if (m_state == HornetState::EscapeAntic || m_state == HornetState::Escape)
		return Anim::Evade;

	if (m_state == HornetState::Stun)
		return hornetPhysics.isGrounded() ? Anim::StunGround : Anim::StunAir;

	if (m_state == HornetState::StunRecover) return Anim::StunRecover;
	if (isLanding)                           return Anim::Land;

	if (m_state == HornetState::BeforePattern && nextpattern == HornetState::Dash)
		return Anim::GroundDashAntic;

	if (m_state == HornetState::Dash)
		return m_isAirDash ? Anim::AirDash : Anim::GroundDash;

	if (m_state == HornetState::DashRecover) return Anim::GroundDashRecover;

	if (m_state == HornetState::BeforePattern && nextpattern == HornetState::ThrowNail)
		return Anim::ThrowStart;

	if (m_state == HornetState::ThrowNail ||
		m_state == HornetState::ReturnNail ||
		m_state == HornetState::NailMaxRange)
		return Anim::Throw;

	if (m_state == HornetState::ThrowRecover) return Anim::ThrowRecover;

	if (m_state == HornetState::Stamp && stampPatterns == StampPatterns::StampRise)
		return Anim::Jump;

	if (isJumpLike && hornetPhysics.isRising())  return Anim::Jump;
	if (isJumpLike && hornetPhysics.isFalling()) return Anim::Fall;

	if (m_state == HornetState::Step) return Anim::Run;

	if (m_state == HornetState::BeforePattern && nextpattern == HornetState::HarpoonThread)
		return Anim::GrounHarpoonAntic;

	if (m_state == HornetState::HarpoonThread) return Anim::GroundHarpoonAttack;

	if (m_state == HornetState::HarpoonRecover)
		return m_isAirHarpoon ? Anim::AirHarpoonRecover : Anim::GroundHarpoonRecover;

	if (m_state == HornetState::HarpoonAirAntic) return Anim::AirHarpoonAntic;

	if (m_state == HornetState::Stamp &&
		(stampPatterns == StampPatterns::StampWait || stampPatterns == StampPatterns::StampDash))
		return Anim::AirDash;

	return Anim::Idle;
}

// 호넷 스프라이트를 히트박스(m_shape) 위치에 맞추고 방향/회전을 정한다
void Hornet::UpdateSpriteTransform()
{
	Vector2f hornetPos = m_shape.getPosition();

	if (IsDiveRotating())
	{
		// 회전할 때 발끝이 아니라 이미지 중앙을 기준으로 사용
		hornetSprite.setOrigin(Vector2f(190.5f, 124.5f));
		ApplyDiveRotation(hornetSprite);
		hornetSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y - 10.f));
	}
	else
	{
		if (m_state == HornetState::StartBossFight)
		{
			hornetSprite.setOrigin(Vector2f(263.f, 271.f));
		}
		else
		{
			hornetSprite.setOrigin(Vector2f(190.f, 223.f));
		}

		hornetSprite.setRotation(sf::degrees(0.f));
		hornetSprite.setScale(Vector2f(FacingScaleX(), kSpriteScale));
		hornetSprite.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y + 15.f));
	}
}

//렌더링을 위한 함수
void Hornet::Render(sf::RenderWindow& window)
{
	//window.draw(m_shape);

	if (m_state == HornetState::Dash ||(m_state==HornetState::Stamp && stampPatterns == StampPatterns::StampDash))
	{
		window.draw(dashEffectSprite);
	}

	if (isThrowEffectPlaying)
	{
		window.draw(throwEffectSprite);
	}

	if (isNailThrowing)
	{
		window.draw(needleSprite);
	}

	if (m_state == HornetState::NailMaxRange)
	{
		window.draw(needleThreadSprite);
	}

	if (m_state == HornetState::EscapeAntic ||
		m_state == HornetState::Escape)
	{
		window.draw(needleThreadSprite);
	}

	// 호넷을 나중에 그림
	window.draw(hornetSprite);

	if (isThreadHapoon)
	{
		window.draw(sphereBallSprite);
	}
}

void Hornet::HornetTakeDamage(const sf::Vector2f& hitPosition)
{
	if (HornetHp > 0)
	{
		HornetHp -= 9;
		staggerHitCount++;

		//실제로 체력이 깎인 순간만 이펙트 요청
		hitEffectPosition = hitPosition;
		hitEffectRequested = true;

		// 스턴 진입은 이곳 한 군데에서만 처리
		if (staggerHitCount >= hitsUntilStagger && !isHornetDead)
		{
			int stunRandomSound = rand() % 3;
			switch (stunRandomSound)
			{
			case 0:
				GetSoundManager().PlayHornetStun1();
				break;

			case 1:
				GetSoundManager().PlayHornetStun2();
				break;

			case 2:
				GetSoundManager().PlayHornetStun3();
				break;
			}

			GetSoundManager().PlayBossStun();
			
			staggerHitCount = 0;

			// 현재 공격 취소
			CancelAttacks();

			Vector2f hornetPos = m_shape.getPosition();

			// 바늘 판정 복귀
			t_shape.setPosition(Vector2f(hornetPos.x + 20.f, hornetPos.y - 35.f));

			t_shape.setRotation(sf::degrees(0.f));

			// 바늘 스프라이트 복귀
			needleSprite.setPosition(Vector2f(hornetPos.x + 40.f, hornetPos.y + 5.f));

			needleSprite.setRotation(sf::degrees(0.f));

			// 기본 몸체 히트박스 복구
			ResetBodyHitbox();

			m_state = HornetState::Stun;
			staggerClock.restart();

			cout << "Hornet Stun 진입" << endl;
		}

		if (HornetHp <= 150 &&
			m_phase == Hornetphase::phase1)
		{
			m_phase = Hornetphase::phase2;
			cout << "2페이즈 진입" << endl;
		}

		if (HornetHp <= 75 &&
			m_phase == Hornetphase::phase2)
		{
			m_phase = Hornetphase::phase3;
			cout << "3페이즈 진입" << endl;
		}

		cout << "Hornet의 남은 체력은"
			<< HornetHp << "입니다." << endl;

		if (HornetHp <= 0 && m_state != HornetState::Wounded && m_state != HornetState::EscapeAntic && m_state != HornetState::Escape)
		{
			HornetHp = 0;
			
			GetSoundManager().PlayHornetDefeat();
			// 진행 중인 공격 취소
			CancelAttacks();

			m_state = HornetState::Wounded;
			woundedClock.restart();

			cout << "호넷 패배 연출 시작" << endl;
		}
	}
}

// bool 값을 그대로 돌려주면 되므로 if/else가 필요 없다.
bool Hornet::isHornetAlive()
{
	return !isHornetDead;
}

bool Hornet::HornetThrowsNail() const
{
	return isNailThrowing;
}

FloatRect Hornet::NailDamageRange() const
{
	return t_shape.getGlobalBounds();
}

bool Hornet::HornetHapoonThreads()
{
	return isThreadHapoon;
}

FloatRect Hornet::ThreadsDamageRange() const
{
	return threadHitBox.getGlobalBounds();
}


void Hornet::HornetReset(float startX, float startY)
{
	// 생존 및 페이즈
	HornetHp = 225;
	isHornetDead = false;
	m_phase = Hornetphase::phase1;

	// 그로기
	staggerHitCount = 0;
	staggerClock.restart();

	// 공격 상태
	CancelAttacks();
	m_isEscaping = false;

	// 이동 및 착지 상태
	wasInAir = false;
	isLanding = false;
	m_jumpfollowup = JumpFollowUp::Land;
	stampPatterns = StampPatterns::Chase;

	// 몸체 초기화
	ResetBodyHitbox();
	m_shape.setFillColor(Color::Red);
	m_shape.setOutlineColor(Color::Red);
	m_shape.setPosition(Vector2f(startX, startY));

	//탈출 관련 함수 초기화
	escapeFinished = false;
	m_isEscaping = false;

	// 물리 초기화
	hornetPhysics.Land();

	// 방향 초기화
	HornetLooksRight = true;

	// 바늘 판정 초기화
	t_shape.setSize(Vector2f(40.f, 10.f));
	t_shape.setOrigin(Vector2f(20.f, 5.f));
	t_shape.setPosition(Vector2f(startX + 20.f, startY));
	t_shape.setRotation(sf::degrees(0.f));

	needleSprite.setPosition(
		Vector2f(startX + 20.f, startY));

	needleSprite.setRotation(sf::degrees(0.f));
	needleThreadSprite.setRotation(sf::degrees(0.f));

	// 타이머 초기화
	m_patternClock.restart();
	m_dashTimer.restart();
	m_stepTimer.restart();
	m_jumpTimer.restart();
	nailThrowClock.restart();
	threadTimer.restart();
	stampRiseTimer.restart();
	stampWaitTimer.restart();
	beforePatternTimer.restart();
	woundedClock.restart();
	escapeAnticClock.restart();

	// 애니메이션 초기화
	hornetAnimation.H_Reset(hornetSprite);

	hornetSprite.setOrigin(Vector2f(190.f, 223.f));

	hornetSprite.setRotation(sf::degrees(0.f));

	hornetSprite.setScale(Vector2f(-0.65f, 0.65f));

	hornetSprite.setPosition(Vector2f(startX + 20.f, startY + 15.f));

	// 새로운 첫 패턴과 전조시간 선택
	m_state = HornetState::StartBossFight;
	hornetAnimation.H_SetState(HornetAnimationState::StartBossFight, hornetSprite);

}

bool Hornet::IsEscapeFinished() const
{
	return escapeFinished;
}

void Hornet::RandomPatternYell()
{
	int patternSound = rand() % 7;
	switch (patternSound)
	{
	case 0:
		GetSoundManager().PlayHornetYell1();
		break;

	case 1:
		GetSoundManager().PlayHornetYell2();
		break;

	case 2:
		GetSoundManager().PlayHornetYell3();
		break;

	case 3:
		GetSoundManager().PlayHornetYell4();
		break;

	case 4:
		GetSoundManager().PlayHornetYell5();
		break;

	case 5:
		GetSoundManager().PlayHornetYell6();
		break;

	case 6:
		GetSoundManager().PlayHornetYell7();
		break;
	}

}

void Hornet::StartDialogueAnimation()
{
	dialogueAnimation =
		HornetDialogueAnimation::Point;

	hornetAnimation.H_SetState(
		HornetAnimationState::Point,
		hornetSprite);
}

void Hornet::UpdateDialogueAnimation(float deltaTime)
{
	hornetAnimation.H_Update(
		deltaTime,
		hornetSprite);

	if (dialogueAnimation ==
			HornetDialogueAnimation::Point &&
		hornetAnimation.H_IsFinished())
	{
		dialogueAnimation =
			HornetDialogueAnimation::PointEnd;

		hornetAnimation.H_SetState(
			HornetAnimationState::PointEnd,
			hornetSprite);
	}
	else if (dialogueAnimation ==
			 HornetDialogueAnimation::PointEnd &&
			 hornetAnimation.H_IsFinished())
	{
		dialogueAnimation =
			HornetDialogueAnimation::Waiting;
	}

	// 애니메이션이 바뀌어도 호넷 위치를 계속 유지
	hornetSprite.setPosition(
		Vector2f(
			m_shape.getPosition().x + 20.f,
			m_shape.getPosition().y + 15.f));
}

bool Hornet::ConsumeHitEffect(sf::Vector2f& outPosition)
{
	if (!hitEffectRequested)
	{
		return false;
	}

	outPosition = hitEffectPosition;
	hitEffectRequested = false;

	return true;
}
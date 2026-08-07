#pragma once
#include <SFML/Graphics.hpp>
#include "GameInfo.h"
#include <iostream>

using namespace std;
using namespace sf;

//Hornet의 공격패턴
enum class HornetState
{
	Step,
	Backstep,
	Dash,

	Jump,
		
	ThrowNail,
	ReturnNail,
	
	HarpoonThread,
	
	Stamp,

	BeforePattern
};

//Hornet의 페이즈
enum class Hornetphase
{
	phase1,
	phase2,
	phase3
};

//Stamp 패턴을 위한 것들
enum class StampPatterns
{
	StampRise,
	StampDash,
	StampWait,
	Chase
};

//Jump후 4지 선다
enum class JumpFollowUp
{
	Land,
	Step,
	Stamp,
	HarpoonThread
};

class Hornet
{
private:
	//호넷 구성을 위한 재료
	RectangleShape m_shape;
	HornetState m_state;
	HornetState nextpattern;

	//호넷의 랜덤 패턴을 위한 시계
	Clock m_patternClock;

	//호넷 대쉬패턴을 위한 정의
	Clock m_dashTimer;
	float m_speed;
	float m_dashDuration;
	Vector2f m_dashDirection;
	Vector2f m_1phaseDash;

	//호넷이 살았는지 죽었는지
	bool isHornetDead = false;

	//호넷의 체력
	int HornetHp = 225;

	//호넷의 물리법칙을 위한 것
	GameInfo hornetPhysics;

	//호넷의 Step Pattern을 위한 정의
	Clock m_stepTimer;
	float m_stepDuration = 0.5f;
	float m_stepDirection;
	
	//호넷의 Jump Pattern을 위한 정의
	JumpFollowUp m_jumpfollowup;
	float m_jumpDirection = 1.f;

	//호넷의 바늘 투척 패턴을 위한 정의
	RectangleShape t_shape;
	bool isNailThrowing = false;
	Vector2f nailDirection;
	float t_speed;
	//호넷 바늘 수거를 위한 패턴
	Clock nailThrowClock;
	Vector2f returnDirection;
	//호넷이 오른쪽을 바라보고 있는가?
	bool HornetLooksRight = true;

	//Harpoon Thread 패턴을 위한것
	CircleShape threadHitBox;
	float threadRadius = 100.0f;
	Clock threadTimer;
	float threadDuration = 1.0f;
	bool isThreadHapoon = false;

	//현재 페이즈를 저장할 변수
	Hornetphase m_phase;

	//stamp 패턴을 위한 함수
	StampPatterns stampPatterns = StampPatterns::StampRise;
	Clock stampRiseTimer;
	float stampRiseDuration = 0.25f;
	Clock stampWaitTimer;
	float stampWaitDuration = 0.3f;

	//공격전 전조를 위한 함수
	Clock beforePatternTimer;
	float BeforePatternDuration = 0.3f;
	float m_currentWarningDuration = 0.2f;

	//공격후 pattern을 선택하기 위한 함수
	void StartBeforePattern();

	//JumpPattern을 위한 함수
	Clock m_jumpTimer;
	float m_airHarpoonDelay = 0.15f;
	bool m_isAirHarpoon = false;

	//호넷이 탈출 하는지 하지 않는지
	bool m_isEscaping = false;
	Vector2f m_escapeTarget;
	Vector2f m_escapeDirection;

	//Hornet의 텍스처를 위한것
	Texture hornetTexture;
	Sprite hornetSprite;

	//Hornet의 대쉬를 나타내는 Texture
	Texture hornetDashTexture;
	Sprite hornetDashSprite;

	//Hornet의 ThrowNail을 나타내는 Texture
	Texture hornetThrowTexture;
	Sprite hornetThrowSprite;

	//Hornet의 ReturnNail을 나타내는 Texture
	Texture hornetReturnTexture;
	Sprite hornetReturnSprite;

	//Hornet의 HapoonThread를 나타내는 Texture
	Texture hornetHapoonTexture;
	Sprite hornetHapoonSprite;

	//Hornet의 Stamp를 나타내는 Texture
	Texture hornetStampTexture;
	Sprite hornetStampSprite;

	//Hornet의 Jump를 나타내는 Texture
	Texture hornetJumpTexture;
	Sprite hornetJumpSprite;

	//이펙트를 나타내기 위한 Texture
	Texture HapoonEffectTexture;
	Sprite HapoonEffectSprite;

	//Weapon을 나타내기 위한 texture
	Texture hornetWeaponTexture;
	Sprite hornetWeaponSprite;

public:

	Hornet(float startX, float startY);

	//Hornet의 판정을 나타내는 함수
	void Update(float deltaTime, const Vector2f& playerPos, bool IsInAir);
	void Render(RenderWindow& window);
	//호넷의 페이즈를 나누는 함수
	void HornetTakeDamage();
	bool isHornetAlive();
	bool HornetThrowsNail() const;
	FloatRect NailDamageRange() const;
	bool HornetHapoonThreads();
	FloatRect ThreadsDamageRange() const;

	//충돌 판정이나 위치를 가져오기 위한 함수
	FloatRect GetGlobalBounds() const { return m_shape.getGlobalBounds(); }
	Vector2f GetPosition() const { return m_shape.getPosition(); }

	//리셋 되는 함수
	void HornetReset(float startX, float startY);
};


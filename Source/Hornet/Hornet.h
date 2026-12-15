#pragma once
#include <SFML/Graphics.hpp>
#include "Physics/GameInfo.h"
#include <iostream>
#include "Hornet/HornetAnimation.h"

//Hornet의 공격패턴
enum class HornetState
{
	Dialogue,
	StartBossFight,
	
	Step,
	Backstep,
	
	Dash,
	DashRecover,

	Jump,
		
	ThrowNail,
	NailMaxRange,
	ReturnNail,
	ThrowRecover,
		
	HarpoonThread,
	HarpoonRecover,
	
	HarpoonAirAntic,

	Stamp,

	BeforePattern,

	Stun,
	StunRecover,

	Wounded,
	EscapeAntic,
	Escape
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
	StampLand,
	Chase
};

//Jump후 4지 선다
enum class JumpFollowUp
{
	Land,
	Step,
	AirDash,
	Stamp,
	HarpoonThread
};

//대화 애니메이션
enum class HornetDialogueAnimation
{
	Point,
	PointEnd,
	Waiting
};

class Hornet
{
private:
	sf::Texture hornetTexture;
	sf::Sprite hornetSprite;
	HornetAnimation hornetAnimation;
	
	//호넷 구성을 위한 재료
	sf::RectangleShape m_shape;
	HornetState m_state;
	HornetState nextpattern;

	//호넷의 랜덤 패턴을 위한 시계
	sf::Clock m_patternClock;

	//호넷 대쉬패턴을 위한 정의
	sf::Clock m_dashTimer;
	float m_speed;
	float m_dashDuration;
	sf::Vector2f m_dashDirection;
	sf::Vector2f m_1phaseDash;

	//호넷이 살았는지 죽었는지
	bool isHornetDead = false;

	//호넷의 체력
	int HornetHp = 225;

	//호넷의 물리법칙을 위한 것
	GameInfo hornetPhysics;

	//호넷의 Step Pattern을 위한 정의
	sf::Clock m_stepTimer;
	float m_stepDuration = 0.5f;
	float m_stepDirection;
	
	//호넷의 Jump Pattern을 위한 정의
	JumpFollowUp m_jumpfollowup;
	float m_jumpDirection = 1.f;

	//호넷의 바늘 투척 패턴을 위한 정의
	sf::RectangleShape t_shape;
	bool isNailThrowing = false;
	sf::Vector2f nailDirection;
	float t_speed;

	//호넷 바늘 수거를 위한 패턴
	sf::Clock nailThrowClock;
	sf::Vector2f returnDirection;

	//호넷이 오른쪽을 바라보고 있는가?(우선 디폴트가 오른쪽)
	bool HornetLooksRight = true;

	//Harpoon Thread 패턴을 위한것
	sf::CircleShape threadHitBox;
	float threadRadius = 110.0f;
	sf::Clock threadTimer;
	float threadDuration = 1.0f;
	bool isThreadHapoon = false;

	//현재 페이즈를 저장할 변수
	Hornetphase m_phase;

	//stamp 패턴을 위한 함수
	StampPatterns stampPatterns = StampPatterns::StampRise;
	sf::Clock stampRiseTimer;
	float stampRiseDuration = 0.25f;
	sf::Clock stampWaitTimer;
	float stampWaitDuration = 0.3f;

	//공격전 전조를 위한 함수
	sf::Clock beforePatternTimer;
	float BeforePatternDuration = 0.3f;
	float m_currentWarningDuration = 0.2f;

	//공격후 pattern을 선택하기 위한 함수
	void StartBeforePattern();

	//JumpPattern을 위한 함수
	sf::Clock m_jumpTimer;
	float m_airHarpoonDelay = 0.15f;
	bool m_isAirHarpoon = false;

	//호넷이 탈출 하는지 하지 않는지
	bool m_isEscaping = false;
	sf::Vector2f m_escapeTarget;
	sf::Vector2f m_escapeDirection;

	//현재 호넷이 지상인지 아닌지
	bool wasInAir = false;
	bool isLanding = false;

	//호넷의 대쉬가 공중인지 아닌지
	bool m_isAirDash = false;

	//호넷 패턴 그로기
	int staggerHitCount = 0;
	int hitsUntilStagger = 6;

	sf::Clock staggerClock;
	float staggerDuration = 2.f;

	//호넷 패턴 이펙트를 위한 함수
	sf::Texture dashEffectTexture;
	sf::Sprite dashEffectSprite;

	//호넷 패턴 중 Needle Thorw를 위한 함수
	sf::Texture needleTexture;
	sf::Sprite needleSprite;

	//호넷 패턴 중 Needle Thread를 위한 함수
	sf::Texture needleThreadTexture;
	sf::Sprite needleThreadSprite;

	//호넷 패턴 중 Throw Effect를 위한 함수
	sf::Texture throwEffectTexture;
	sf::Sprite throwEffectSprite;

	// 호넷 패턴 중 Sphere Ball을 위한 함수
	sf::Texture sphereBallTexture;
	sf::Sprite sphereBallSprite;

	//Throw Effect가 재생되는지 판단하는 함수
	bool isThrowEffectPlaying = false;

	//패배 연출
	sf::Clock woundedClock;
	float woundedDuration = 1.0f;

	sf::Clock escapeAnticClock;
	float escapeAnticDuration = 0.3f;

	sf::Vector2f escapeAnchor;

	sf::Vector2f escapeDirection;
	float escapeSpeed = 700.f;

	bool escapeFinished = false;
	
	HornetDialogueAnimation dialogueAnimation = HornetDialogueAnimation::Waiting;

	bool hitEffectRequested = false;
	sf::Vector2f hitEffectPosition;

	//==================== Update를 나눈 함수들 ====================//
	// 패턴 선택
	HornetState ChooseNextPattern() const;
	JumpFollowUp ChooseJumpFollowUp() const;

	// 상태 머신: 상태별 업데이트
	void UpdateState(float deltaTime, const sf::Vector2f& playerPos);
	void UpdateBeforePattern(const sf::Vector2f& playerPos);
	void UpdateStep(float deltaTime);
	void UpdateJump(const sf::Vector2f& playerPos);
	void UpdateHarpoonAirAntic();
	void UpdateDash(float deltaTime);
	void UpdateThrowNail(float deltaTime, const sf::Vector2f& playerPos);
	void UpdateStun();
	void UpdateReturnNail(float deltaTime);
	void UpdateHarpoonThread(float deltaTime);
	void UpdateHarpoonRecover();
	void UpdateStamp(float deltaTime, const sf::Vector2f& playerPos);
	void UpdateWounded();
	void UpdateEscapeAntic();
	void UpdateEscape(float deltaTime);

	// 패턴 시작
	void BeginPattern(HornetState pattern, const sf::Vector2f& playerPos);
	void BeginDash(const sf::Vector2f& playerPos);
	void BeginHarpoonThread();
	void BeginStamp();
	void BeginStep(const sf::Vector2f& playerPos);
	void BeginJump(const sf::Vector2f& playerPos);
	void BeginBackstep(const sf::Vector2f& playerPos);
	void StartHarpoonThread();
	void FreezeAndAimStamp(const sf::Vector2f& playerPos);

	// 이동 / 물리 / 히트박스
	void ResetBodyHitbox();
	void CancelAttacks();
	void AttachNailToHand();
	bool ApplyPhysics(float deltaTime);
	void ClampToArena();

	// 상태 확인
	bool IsDashing() const;
	bool UsesAirDashEffect() const;
	bool IsDiveRotating() const;
	bool ShouldPausePhysics() const;
	float FacingScaleX() const;

	// 이펙트 / 스프라이트
	void PlaceThreadBetween(const sf::Vector2f& from, const sf::Vector2f& to);
	void ApplyDiveRotation(sf::Sprite& sprite) const;
	void UpdateEscapeThread(float deltaTime);
	void UpdateNeedleEffects(float deltaTime);
	void UpdateThrowEffect(float deltaTime);
	void UpdateSphereBall();
	void UpdateDashEffectTransform();
	void UpdateNeedleThreadSprite(float deltaTime);
	HornetAnimationState ChooseAnimationState() const;
	void UpdateSpriteTransform();

public:

	Hornet(float startX, float startY);

	//Hornet의 판정을 나타내는 함수
	void Update(float deltaTime, const sf::Vector2f& playerPos, bool IsInAir);
	void Render(sf::RenderWindow& window);
	//호넷의 페이즈를 나누는 함수
	void HornetTakeDamage(const sf::Vector2f& hitPosition);
	bool isHornetAlive();
	bool HornetThrowsNail() const;
	sf::FloatRect NailDamageRange() const;
	bool HornetHapoonThreads();
	sf::FloatRect ThreadsDamageRange() const;

	//충돌 판정이나 위치를 가져오기 위한 함수
	sf::FloatRect GetGlobalBounds() const { return m_shape.getGlobalBounds(); }
	sf::Vector2f GetPosition() const { return m_shape.getPosition(); }

	//리셋 되는 함수
	void HornetReset(float startX, float startY);

	//외부에서 도주를 확인할 수 있는 함수
	bool IsEscapeFinished() const;

	//호넷의 랜덤 Yell 함수
	void RandomPatternYell();

	void StartDialogueAnimation();
	void UpdateDialogueAnimation(float deltaTime);

	bool ConsumeHitEffect(sf::Vector2f& outPosition);
};


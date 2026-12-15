#pragma once
#include <SFML/Graphics.hpp>
#include "Physics/GameInfo.h"
#include "Hornet/Hornet.h"
#include "Knight/KnightAnimation.h"

class Knight
{
private:
	sf::RectangleShape k_shape;
	float k_speed;
	GameInfo playerPhysics;

	//공격을 위한 정의
	sf::Clock attackClock;
	bool isAttacking = false;
	float attackDuration = 0.3f;
	float attackCooldown = 0.5f;
	sf::Clock cooldownClock;
	bool canAttack = true;

	//공격이 위/아래/옆을 정의하는 함수
	enum class KnightAttackDirection
	{
		Side,
		Up,
		Down
	};

	//기본적으로 오른쪽을 바라본다(아무 방향키 입력이 없을 때 공격을 위함)
	bool lookatright = true;

	//기사의 체력
	int knighthp = 5;
	int maxknighthp = 5;

	//기사가 무적인지 아닌지
	bool invincibility = false;
	sf::Clock invincibilityclock;
	float invincibilityduration;

	//히트박스 생성
	sf::RectangleShape attackHitbox;

	//Knight의 텍스쳐를 위한 것
	sf::Texture knightTexture;
	sf::Sprite knightSprite;

	//Knight의 공격 텍스쳐
	sf::Texture knightAttackTexture;
	sf::Sprite knightAttackSprite;

	//Attack Effect Texture & Sprite
	sf::Texture AttackEffectTexture;
	sf::Sprite AttackEffectSprite;

	//영혼 시스템
	float soul = 0;
	float maxSoul = 99;
	int soulGain = 11;

	//집중시간
	sf::Clock focusClock;
	float focusDuration = 1.0f;

	//회복하는데 필요한 것
	bool isFocusing = false;
	int focusCost = 33;

	//집중 때 피격 당하면 안되므로
	bool canStartFocus = true;

	//점프키를 짧게 눌렀는지
	bool wasJumpKeyDown = false;

	//공격할때 공격의 위치 계산
	bool attackLookRight = true;
	sf::Vector2f attackEffectPosition;

	//애니메이션을 위한 함수
	KnightAnimation knightAnimation;

	// 회복 이펙트 전용 텍스처와 스프라이트
	sf::Texture healEffectTexture;
	sf::Sprite healEffectSprite;

	// 회복 이펙트 전용 애니메이션
	KnightAnimation healEffectAnimation;

	//Knight의 착지 상태
	bool wasInAir = false;
	bool isLanding = false;

	//피격 상태를 받았을 때 넉백
	bool isHurt = false;

	sf::Clock hurtClock;
	float hurtDuration = 0.25f;

	float knockbackDirection = 0.f;
	float knockbackSpeed = 350.f;

	//공격을 시작할 때만 방향을 정하기 위한 것
	KnightAttackDirection attackDirection = KnightAttackDirection::Side;

	bool hasHitThisAttack = false;

	bool isRespawning = false;

	void UpdateAttackHitbox();

	//Knight의 이동을 제한하는 함수
	float moveleftlimit = 180.f;
	float moverightlimit = 1130.f;

	bool hitEffectRequested = false;
	sf::Vector2f hitEffectPosition;

public:
	Knight(float startX, float startY);

	void Update(float deltaTime, Hornet& hornet, bool isInBattle);
	void Render(sf::RenderWindow& window);
	void knighTakeDamage(const sf::Vector2f& damageSource, const sf::Vector2f& attackerPosition);

	//knight가 살았는지 죽었는지 확인 하는 함수
	bool isKnightAlive() const;

	//재시작 했을 때 함수
	void Reset(float startX, float startY);
	void StartRespawnAnimation();

	//Knight의 private에 저장된 소울과 hp를 외부에 알려줄 함수
	float knightsoul();
	float knightMaxSoul();
	int knighthealth();

	//Knight가 공중에 있는지 없는 지 반환해 주는 함수
	bool IsInAir() const;

	//Death 완료 여부 외부에 제공
	bool IsDeathAnimationFinished() const;

	sf::FloatRect GetGlobalBounds() const { return k_shape.getGlobalBounds(); }
	sf::Vector2f GetPosition() const { return k_shape.getPosition(); }

	void SetMoveRange(float left, float right);

	void setMaxSoul(float knightmaxsoul);

	//공격과 공격 중임을 읽는 함수
	bool IsAttacking() const;

	sf::FloatRect GetAttackGlobalBounds() const;

	void RestoreSoulToMax();

	bool ConsumeHitEffect(sf::Vector2f& outPosition);

	void SetPosition(const sf::Vector2f& position);

};
#pragma once
#include <SFML/Graphics.hpp>
#include "GameInfo.h"
#include "Hornet.h"

using namespace sf;

class Knight
{
private:
	RectangleShape k_shape;
	float k_speed;
	GameInfo playerPhysics;
	
	//공격을 위한 정의
	Clock attackClock;
	bool isAttacking = false;
	float attackDuration = 0.15f;
	float attackCooldown = 0.5f;
	sf::Clock cooldownClock;
	bool canAttack = true;
	
	//기본적으로 오른쪽을 바라본다(아무 방향키 입력이 없을 때 공격을 위함)
	bool lookatright = true;

	//기사의 체력
	int knighthp = 6;

	//기사가 무적인지 아닌지
	bool invincibility = false;
	Clock invincibilityclock;
	float invincibilityduration;

	//히트박스 생성
	RectangleShape attackHitbox;

	//Knight의 텍스쳐를 위한 것
	Texture knightTexture;
	Sprite knightSprite;

	//Knight의 공격 텍스쳐
	Texture knightAttackTexture;
	Sprite knightAttackSprite;

	//Attack Effect Texture & Sprite
	Texture AttackEffectTexture;
	Sprite AttackEffectSprite;

	//영혼 시스템
	float soul = 0;
	float maxSoul = 99;
	int soulGain = 11;

	//집중시간
	Clock focusClock;
	float focusDuration = 1.5f;

	//회복하는데 필요한 것
	bool isFocusing = false;
	int focusCost = 33;

	//집중 때 피격 당하면 안되므로
	bool canStartFocus = true;

	//점프키를 짧게 눌렀는지
	bool wasJumpKeyDown = false;

	//공격할때 공격의 위치 계산
	bool attackLookRight;
	Vector2f attackEffectPosition;

public:
	Knight(float startX, float startY);
	
	void Update(float deltaTime, Hornet& hornet);
	void Render(RenderWindow& window);
	void knighTakeDamage();

	//knight가 살았는지 죽었는지 확인 하는 함수
	bool isKnightAlive() const;

	//재시작 했을 때 함수
	void Reset(float startX, float startY);

	//Knight의 private에 저장된 소울과 hp를 외부에 알려줄 함수
	float knightsoul();
	float knightMaxSoul();
	int knighthealth();

	//Knight가 공중에 있는지 없는 지 반환해 주는 함수
	bool IsInAir() const;

	FloatRect GetGlobalBounds() const { return k_shape.getGlobalBounds(); }
	Vector2f GetPosition() const { return k_shape.getPosition(); }
};


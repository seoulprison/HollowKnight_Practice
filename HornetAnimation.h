#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum class HornetAnimationState
{
	Point,
	PointEnd,
	
	StartBossFight,
	
	Idle,
	Run,
	Jump,
	Fall,
	Land,

	GroundDashAntic,
	GroundDash,
	GroundDashRecover,

	AirDash,

	ThrowStart,
	Throw,
	ThrowRecover,

	GrounHarpoonAntic,
	GroundHarpoonAttack,
	GroundHarpoonRecover,

	AirHarpoonAntic,
	AirHarpoonRecover,

	StunGround,
	StunAir,
	StunRecover,

	Wounded,
	Evade
};

class HornetAnimation
{
private:
	std::vector<sf::Texture> idleFrames;
	std::vector<sf::Texture> runFrames;
	std::vector<sf::Texture> jumpFrames;
	std::vector<sf::Texture> fallFrames;
	std::vector<sf::Texture> landFrames;
	std::vector<sf::Texture> groundDashFrames;
	std::vector<sf::Texture> dashRecoverFrames;
	std::vector<sf::Texture> airDashFrames;
	std::vector<sf::Texture> groundDashEffectFrames;
	std::vector<sf::Texture> airDashEffectFrames;
	std::vector<sf::Texture> throwStartFrames;
	std::vector<sf::Texture> throwFrames;
	std::vector<sf::Texture> throwRecoverFrames;
	std::vector <sf::Texture> needleFrames;
	std::vector<sf::Texture> needleThreadFrames;
	std::vector<sf::Texture> throwEffectframes;
	std::vector<sf::Texture> groundHarpoonAnticFrames;
	std::vector<sf::Texture> groundHarpoonAttackFrames;
	std::vector <sf::Texture> groundHarpoonRecoverFrames;
	std::vector <sf::Texture> sphereBallFrames;
	std::vector<sf::Texture> airHarpoonAnticFrames;
	std::vector<sf::Texture> airHarpoonRecoverFrames;
	std::vector<sf::Texture> stunGroundFrames;
	std::vector<sf::Texture> stunAirFrames;
	std::vector<sf::Texture> stunRecoverFrames;
	std::vector<sf::Texture> woundedFrames;
	std::vector<sf::Texture> evadeFrames;
	std::vector<sf::Texture> startBossFightFrames;
	std::vector<sf::Texture> pointFrames;
	std::vector<sf::Texture> pointEndFrames;
	

	HornetAnimationState currentState = HornetAnimationState::Idle;

	std::size_t currentFrame = 0;
	std::size_t dashEffectCurrentFrame = 0;
	std::size_t needlecurrentFrame = 0;
	std::size_t needleThreadCurrentFrame = 0;
	std::size_t threowEffectcurrentFrame = 0;
	std::size_t sphereBallCurrentFrame = 0;

	float elapsedTime = 0.f;
	float dashEffectElapsedTime = 0.f;
	float needleElapsedTime = 0.f;
	float needleThreadElapsedTime = 0.f;
	float throwEffectElapsedTime = 0.f;
	float sphereBallElapsedTime = 0.f;

	float idleFrameDuration = 0.1f;
	float runFrameDuration = 0.08f;
	float jumpFrameDuration = 0.08f;
	float fallFrameDuration = 0.1f;
	float landFrameDuration = 0.07f;
	float groundDashAnticFrameDuration = 0.07f;
	float groundDashFrameDuration = 0.05f;
	float groundDashRecoverDuration = 0.06f;
	float airDashFrameDuration = 0.06f;
	float throwStartFrameDuration = 0.15f;
	float throwFrameDuration = 0.06f;
	float throwRecoverFrameDuration = 0.07f;
	float needleFrameDuration = 0.06f;
	float needleThreadFrameDuration = 0.08f;
	float throwEffectFrameDuration = 0.06f;
	float groundHarpoonAnticFrameDuration = 0.06f;
	float groundHarpoonAttackFrameDuration = 0.06f;
	float groundHarpoonRecoverFrameDuration = 0.08f;
	float sphereBallFrameDuration = 0.06f;
	float airHarpoonAnticFrameDuration = 0.06f;
	float airHarpoonRecoverFrameDuration = 0.08f;
	float stunGroundFrameDuration = 0.12f;
	float stunAirFrameDuration = 0.12f;
	float stunRecoverFrameDuration = 0.1f;
	float woundedFrameDuration = 0.1f;
	float evadeFrameDuration = 0.08f;
	float startBossFightFrameDuration = 0.08f;
	float pointFrameDuration = 0.1f;
	float pointEndFrameDuration = 0.1f;

	bool needleThreadFinished = false;
	bool animationFinished = false;
	bool dashEffectFinished = false;
	bool throwEffectFinished = true;


	bool H_LoadFrames(std::vector<sf::Texture>& frames, const std::string& folderPath, const std::string& filePrefix, int frameCount);

	void H_ApplyCurrentFrame(sf::Sprite& sprite);
public:
	bool H_LoadIdle(const std::string& folderPath, int frameCount);

	bool H_LoadRun(const std::string& folderPath, int frameCount);

	bool H_LoadJump(const std::string& folderPath, int frameCount);

	bool H_LoadFall(const std::string& folderPath, int frameCount);

	bool H_LoadLand(const std::string& folderPath, int frameCount);

	bool H_LoadGroundDash(const std::string& folderPath, int frameCount);

	bool H_LoadDashRecover(const std::string& folderPath, int frameCount);

	bool H_LoadAirDash(const std::string& folderPath, int frameCount);

	bool H_LoadGroundDashEffect(const std::string& folderPath, int frameCount);

	bool H_LoadAirDashEffect(const std::string& folderPath, int frameCount);

	bool H_LoadThrowStart(const std::string& folderPath, int frameCount);

	bool H_LoadThrow(const std::string& folderPath, int frameCount);

	bool H_LoadThrowRecover(const std::string& folderPath, int frameCount);

	bool H_LoadNeedle(const std::string& folderPath, int frameCount);

	bool H_LoadNeedleThread(const std::string& folderPath, int frameCount);

	bool H_LoadThrowEffect(const std::string& folderPath, int frameCount);

	bool H_LoadGroundHarpoonAntic(const std::string& folderPath, int frameCount);

	bool H_LoadGroundHarpoonAttack(const std::string& folderPath, int frameCount);

	bool H_LoadGroundHarpoonRecover(const std::string& folderPath, int frameCount);

	bool H_LoadSphereBall(const std::string& folderPath, int frameCount);

	bool H_LoadAirHarpoonAntic(const std::string& folderPath, int frameCount);

	bool H_LoadAirHarpoonRecover(const std::string& folderPath, int frameCount);

	bool H_LoadStunGround(const std::string& folderPath, int frameCount);

	bool H_LoadStunAir(const std::string& folderPath, int frameCount);

	bool H_LoadStunRecover(const std::string& folderPath, int frameCount);

	bool H_LoadWounded(const std::string& folderPath, int frameCount);

	bool H_LoadEvade(const std::string& folderPath, int frameCount);

	bool H_LoadStartBossFight(const std::string& folderPath, int frameCount);

	bool H_LoadPoint(const std::string& folderPath, int frameCount);

	bool H_LoadPointEnd(const std::string& folderPath, int frameCount);



	bool H_IsFinished() const;

	bool H_IsThrowEffectFinished() const;




	void H_ResetDashEffect(sf::Sprite& effectSprite, bool isAirdash);

	void H_UpdateDashEffect(float deltaTime, sf::Sprite& effectSprite, bool isAirDash);

	void H_ResetNeedle(sf::Sprite& needlesprite);

	void H_UpdateNeedle(float deltaTime, sf::Sprite& needleSprite);

	void H_ResetNeedleThread(sf::Sprite& threadSprite);

	void H_UpdateNeedleThread(float deltaTime, sf::Sprite& threadSprite);

	void H_ResetThrowEffect(sf::Sprite& effectSprite);

	void H_UpdateThrowEffect(float deltaTime, sf::Sprite& effectSprite);

	void H_ResetSphereBall(sf::Sprite& sphereSprite);

	void H_UpdateSphereBall(float deltaTime, sf::Sprite& sphereSprite);





	void H_SetState(HornetAnimationState newState, sf::Sprite& sprite);

	bool H_IsNeedleThreadFinished() const;

	void H_Update(float deltaTime, sf::Sprite& sptrite);
	void H_Reset(sf::Sprite& sprite);
};


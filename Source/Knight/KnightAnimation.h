#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum class KnightAnimationState
{
	Bench,
	Idle,
	Run,
	Airborne,
	Fall,
	Land,
	Attack,
	UpAttack,
	DownAttack,
	Recoil,
	Focus,
	Death,
	Respawn,
	FocusEffect
};

class KnightAnimation
{
private:
	std::vector<sf::Texture> idleFrames;
	std::vector<sf::Texture> runFrames;
	std::vector<sf::Texture> airborneFrames;
	std::vector<sf::Texture> fallFrames;
	std::vector<sf::Texture> landFrames;
	std::vector<sf::Texture> attackFrames;
	float attackFrameDuration = 0.02f;
	std::vector<sf::Texture> attackEffectFrames;
	std::vector<sf::Texture> recoilFrames;
	float recoilFrameDuration = 0.031f;
	std::vector<sf::Texture> focusFrames;
	float focusFrameDuration = 0.2f;
	std::vector<sf::Texture> deathFrames;
	float deathFrameDuration = 0.06f;
	std::vector<sf::Texture> upAttackFrames;
	std::vector<sf::Texture> upAttackEffectFrames;
	std::vector<sf::Texture> downAttackFrames;
	std::vector<sf::Texture> downAttackEffectFrames;
	std::vector<sf::Texture> respawnFrames;

	std::vector<sf::Texture> focusEffectFrames;
	float focusingHealFrameDuraiton = 0.1f;
	

	KnightAnimationState currentState =
		KnightAnimationState::Idle;

	std::size_t currentFrame = 0;

	float elapsedTime = 0.f;

	float idleFrameDuration = 0.1f;
	float runFrameDuration = 0.07f;
	float airborneFrameDuration = 0.06f;
	float fallFrameDuration = 0.08f;
	float landFrameDuration = 0.07f;
	float respawnFrameDuration = 0.1f;

	bool animationFinished = false;

	bool LoadFrames(
		std::vector<sf::Texture>& frames,
		const std::string& folderPath,
		const std::string& filePrefix,
		int frameCount);

	void ApplyCurrentFrame(sf::Sprite& sprite);

public:
	bool LoadIdle(const std::string& folderPath, int frameCount);
	bool LoadRun(const std::string& folderPath, int frameCount);
	bool LoadAirborne(const std::string& folderPath, int frameCount);
	bool LoadFall(const std::string& folderPath, int frameCount);
	bool LoadLand(const std::string& folderPath, int frameCount);
	bool LoadAttack(
		const std::string& folderPath,
		int frameCount);
	bool LoadAttackEffect(
		const std::string& folderPath,
		int frameCount);

	void UpdateAttack(
		float deltaTime,
		sf::Sprite& knightSprite,
		sf::Sprite& effectSprite);

	void SetState(
		KnightAnimationState newState,
		sf::Sprite& sprite);

	void Update(float deltaTime, sf::Sprite& sprite);
	void Reset(sf::Sprite& sprite);

	bool IsFinished() const;

	bool LoadRecoil(const std::string& folderPath, int frameCount);

	bool LoadFocus(const std::string& folderPath, int frameCount);

	bool LoadDeath(const std::string& folderPath, int frameCount);

	bool LoadUpAttack(const std::string& folderPath, int frameCount);

	bool LoadUpAttackEffect(const std::string& folderPath, int frameCount);

	bool LoadDownAttack(const std::string& folderPath, int frameCount);

	bool LoadDownAttackEffect(const std::string& folderPath, int frameCount);

	bool LoadRespawn(const std::string& folderPath, int frameCount);

	bool LoadFocusHeal(const std :: string & folderPath, int frameCount);
};
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class ShadeAnimationState
{
	Appear,
	Idle,
	TurnToFly,
	Fly,
	TurnToIdle,
	Death
};

class ShadeAnimation
{
private:
	std::vector<sf::Texture> appearFrames;
	std::vector<sf::Texture> idleFrames;
	std::vector<sf::Texture> turnToFlyFrames;
	std::vector<sf::Texture> flyFrames;
	std::vector<sf::Texture> turnToIdleFrames;
	std::vector<sf::Texture> deathFrames;

	ShadeAnimationState currentState =
		ShadeAnimationState::Appear;

	std::size_t currentFrame = 0;

	float elapsedTime = 0.f;

	bool animationFinished = false;

	float appearFrameDuration = 0.04f;
	float idleFrameDuration = 0.08f;
	float turnToFlyFrameDuration = 0.07f;
	float flyFrameDuration = 0.08f;
	float turnToIdleFrameDuration = 0.07f;
	float deathFrameDuration = 0.07f;

	bool LoadFrames(
		std::vector<sf::Texture>& frames,
		const std::string& folderPath,
		const std::string& filePrefix,
		int frameCount);

	void ApplyCurrentFrame(
		sf::Sprite& sprite);

public:
	bool LoadAppear(
		const std::string& folderPath,
		int frameCount);

	bool LoadIdle(
		const std::string& folderPath,
		int frameCount);

	bool LoadTurnToFly(
		const std::string& folderPath,
		int frameCount);

	bool LoadFly(
		const std::string& folderPath,
		int frameCount);

	bool LoadTurnToIdle(
		const std::string& folderPath,
		int frameCount);

	bool LoadDeath(
		const std::string& folderPath,
		int frameCount);

	void SetState(
		ShadeAnimationState newState,
		sf::Sprite& sprite);

	void Update(
		float deltaTime,
		sf::Sprite& sprite);

	void Reset(
		sf::Sprite& sprite);

	bool IsFinished() const;

	ShadeAnimationState GetState() const;
};

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum dialoguePhase
{
	popOut,
	talking,
	fadeAway
};

class EffectEtcAnimation
{
private:
	std::vector<sf::Texture> frames;
	std::vector<sf::Texture> WhiteBandframes;
	float WhiteBandFrameDration = 0.1f;

	std::size_t currentFrame = 0;

	float elapsedTime = 0.f;
	float frameDuration = 0.08f;

	bool animationFinished = false;

public:
	bool LoadFrames(const std::string& folderPath, const std::string& filePrefix, int frameCount);

	void E_Reset(sf::Sprite& sprite);
	void E_Update(float deltaTime, sf::Sprite& sprite);

	bool E_IsFinished() const;

	void E_UpdateLoop(float deltaTime, sf::Sprite& sprite);

};
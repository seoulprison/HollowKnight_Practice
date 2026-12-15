#include "Shade/ShadeAnimation.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace sf;
using namespace std;

bool ShadeAnimation::LoadFrames(
	std::vector<Texture>& frames,
	const std::string& folderPath,
	const std::string& filePrefix,
	int frameCount)
{
	frames.clear();
	frames.reserve(frameCount);

	for (int i = 0; i < frameCount; i++)
	{
		ostringstream fileName;

		fileName
			<< folderPath
			<< "/"
			<< filePrefix
			<< "_"
			<< setw(3)
			<< setfill('0')
			<< i
			<< ".png";

		frames.emplace_back();

		if (!frames.back().loadFromFile(
			fileName.str()))
		{
			cout
				<< "Shade 애니메이션 로드 실패: "
				<< fileName.str()
				<< endl;

			frames.pop_back();
			return false;
		}
	}

	return true;
}

bool ShadeAnimation::LoadAppear(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		appearFrames,
		folderPath,
		"Appear",
		frameCount);
}

bool ShadeAnimation::LoadIdle(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		idleFrames,
		folderPath,
		"Idle",
		frameCount);
}

bool ShadeAnimation::LoadTurnToFly(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		turnToFlyFrames,
		folderPath,
		"TurnToFly",
		frameCount);
}

bool ShadeAnimation::LoadFly(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		flyFrames,
		folderPath,
		"Fly",
		frameCount);
}

bool ShadeAnimation::LoadTurnToIdle(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		turnToIdleFrames,
		folderPath,
		"TurnToIdle",
		frameCount);
}

bool ShadeAnimation::LoadDeath(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		deathFrames,
		folderPath,
		"Death",
		frameCount);
}

void ShadeAnimation::ApplyCurrentFrame(
	sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames =
		nullptr;

	switch (currentState)
	{
	case ShadeAnimationState::Appear:
		frames = &appearFrames;
		break;

	case ShadeAnimationState::Idle:
		frames = &idleFrames;
		break;

	case ShadeAnimationState::TurnToFly:
		frames = &turnToFlyFrames;
		break;

	case ShadeAnimationState::Fly:
		frames = &flyFrames;
		break;

	case ShadeAnimationState::TurnToIdle:
		frames = &turnToIdleFrames;
		break;

	case ShadeAnimationState::Death:
		frames = &deathFrames;
		break;
	}

	if (frames == nullptr ||
		frames->empty() ||
		currentFrame >= frames->size())
	{
		return;
	}

	sprite.setTexture(
		(*frames)[currentFrame],
		true);
}

void ShadeAnimation::SetState(
	ShadeAnimationState newState,
	sf::Sprite& sprite)
{
	if (currentState == newState)
	{
		return;
	}

	currentState = newState;
	currentFrame = 0;
	elapsedTime = 0.f;
	animationFinished = false;

	ApplyCurrentFrame(sprite);
}

void ShadeAnimation::Update(
	float deltaTime,
	sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames =
		nullptr;

	float frameDuration = 0.08f;
	bool isLoopAnimation = false;

	switch (currentState)
	{
	case ShadeAnimationState::Appear:
		frames = &appearFrames;
		frameDuration =
			appearFrameDuration;
		break;

	case ShadeAnimationState::Idle:
		frames = &idleFrames;
		frameDuration =
			idleFrameDuration;

		isLoopAnimation = true;
		break;

	case ShadeAnimationState::TurnToFly:
		frames = &turnToFlyFrames;
		frameDuration =
			turnToFlyFrameDuration;
		break;

	case ShadeAnimationState::Fly:
		frames = &flyFrames;
		frameDuration =
			flyFrameDuration;

		isLoopAnimation = true;
		break;

	case ShadeAnimationState::TurnToIdle:
		frames = &turnToIdleFrames;
		frameDuration =
			turnToIdleFrameDuration;
		break;

	case ShadeAnimationState::Death:
		frames = &deathFrames;
		frameDuration =
			deathFrameDuration;
		break;
	}

	if (frames == nullptr ||
		frames->empty())
	{
		return;
	}

	if (animationFinished)
	{
		return;
	}

	elapsedTime += deltaTime;

	if (elapsedTime < frameDuration)
	{
		return;
	}

	elapsedTime -= frameDuration;
	currentFrame++;

	if (currentFrame >= frames->size())
	{
		if (isLoopAnimation)
		{
			currentFrame = 0;
		}
		else
		{
			currentFrame =
				frames->size() - 1;

			animationFinished = true;
		}
	}

	ApplyCurrentFrame(sprite);
}

void ShadeAnimation::Reset(
	sf::Sprite& sprite)
{
	currentState =
		ShadeAnimationState::Appear;

	currentFrame = 0;
	elapsedTime = 0.f;
	animationFinished = false;

	ApplyCurrentFrame(sprite);
}

bool ShadeAnimation::IsFinished() const
{
	return animationFinished;
}

ShadeAnimationState
ShadeAnimation::GetState() const
{
	return currentState;
}
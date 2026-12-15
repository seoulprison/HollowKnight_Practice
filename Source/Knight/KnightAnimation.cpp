#include "Knight/KnightAnimation.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include "UI/MainMenuAnimation.h"

bool KnightAnimation::LoadFrames(
	std::vector<sf::Texture>& frames,
	const std::string& folderPath,
	const std::string& filePrefix,
	int frameCount)
{
	frames.clear();
	frames.reserve(frameCount);

	for (int i = 0; i < frameCount; ++i)
	{
		std::ostringstream fileName;

		fileName
			<< folderPath
			<< "/"
			<< filePrefix
			<< "_"
			<< std::setw(3)
			<< std::setfill('0')
			<< i
			<< ".png";

		frames.emplace_back();

		if (!frames.back().loadFromFile(fileName.str()))
		{
			std::cout
				<< "애니메이션 로드 실패: "
				<< fileName.str()
				<< std::endl;

			frames.pop_back();
			return false;
		}
	}

	return true;
}

bool KnightAnimation::LoadIdle(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		idleFrames, folderPath, "Idle", frameCount);
}

bool KnightAnimation::LoadRun(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		runFrames, folderPath, "Run", frameCount);
}

bool KnightAnimation::LoadAirborne(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		airborneFrames, folderPath, "Airborne", frameCount);
}

bool KnightAnimation::LoadFall(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		fallFrames, folderPath, "Fall", frameCount);
}

bool KnightAnimation::LoadLand(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		landFrames, folderPath, "Land", frameCount);
}

bool KnightAnimation::LoadAttack(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		attackFrames,
		folderPath,
		"Slash",
		frameCount);
}

bool KnightAnimation::LoadAttackEffect(
	const std::string& folderPath,
	int frameCount)
{
	return LoadFrames(
		attackEffectFrames,
		folderPath,
		"SlashEffect",
		frameCount);
}

void KnightAnimation::UpdateAttack(
	float deltaTime,
	sf::Sprite& knightSprite,
	sf::Sprite& effectSprite)
{
	const std::vector<sf::Texture>* bodyFrames = nullptr;
	const std::vector<sf::Texture>* effectFrames = nullptr;

	switch (currentState)
	{
	case KnightAnimationState::Attack:
		bodyFrames = &attackFrames;
		effectFrames = &attackEffectFrames;
		break;

	case KnightAnimationState::UpAttack:
		bodyFrames = &upAttackFrames;
		effectFrames = &upAttackEffectFrames;
		break;

	case KnightAnimationState::DownAttack:
		bodyFrames = &downAttackFrames;
		effectFrames = &downAttackEffectFrames;
		break;

	default:
		return;
	}

	Update(deltaTime, knightSprite);

	if (bodyFrames->empty() || effectFrames->empty())
	{
		return;
	}

	std::size_t effectFrame =
		currentFrame * effectFrames->size()
		/ bodyFrames->size();

	if (effectFrame >= effectFrames->size())
	{
		effectFrame = effectFrames->size() - 1;
	}

	effectSprite.setTexture(
		(*effectFrames)[effectFrame],
		true);
}

void KnightAnimation::ApplyCurrentFrame(sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames = nullptr;

	switch (currentState)
	{
	case KnightAnimationState::Idle:
		frames = &idleFrames;
		break;

	case KnightAnimationState::Run:
		frames = &runFrames;
		break;

	case KnightAnimationState::Airborne:
		frames = &airborneFrames;
		break;

	case KnightAnimationState::Fall:
		frames = &fallFrames;
		break;

	case KnightAnimationState::Land:
		frames = &landFrames;
		break;

	case KnightAnimationState::Attack:
		frames = &attackFrames;
		break;

	case KnightAnimationState::Recoil:
		frames = &recoilFrames;
		break;

	case KnightAnimationState::Focus:
		frames = &focusFrames;
		break;

	case KnightAnimationState::Death:
		frames = &deathFrames;
		break;

	case KnightAnimationState::UpAttack:
		frames = &upAttackFrames;
		break;

	case KnightAnimationState::DownAttack:
		frames = &downAttackFrames;
		break;
	
	case KnightAnimationState::Respawn:
		frames = &respawnFrames;
		break;

	case KnightAnimationState::FocusEffect:
		frames = &focusEffectFrames;
		break;
	}

	if (frames != nullptr && !frames->empty())
	{
		sprite.setTexture((*frames)[currentFrame], true);
	}
}

void KnightAnimation::SetState(
	KnightAnimationState newState,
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

void KnightAnimation::Update(
	float deltaTime,
	sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames = nullptr;
	float frameDuration = 0.1f;

	switch (currentState)
	{
	case KnightAnimationState::Idle:
		frames = &idleFrames;
		frameDuration = idleFrameDuration;
		break;

	case KnightAnimationState::Run:
		frames = &runFrames;
		frameDuration = runFrameDuration;
		break;

	case KnightAnimationState::Airborne:
		frames = &airborneFrames;
		frameDuration = airborneFrameDuration;
		break;

	case KnightAnimationState::Fall:
		frames = &fallFrames;
		frameDuration = fallFrameDuration;
		break;

	case KnightAnimationState::Land:
		frames = &landFrames;
		frameDuration = landFrameDuration;
		break;

	case KnightAnimationState::Attack:
		frames = &attackFrames;
		frameDuration = attackFrameDuration;
		break;

	case KnightAnimationState::Recoil:
		frames = &recoilFrames;
		frameDuration = recoilFrameDuration;
		break;

	case KnightAnimationState::Focus:
		frames = &focusFrames;
		frameDuration = focusFrameDuration;
		break;

	case KnightAnimationState::Death:
		frames = &deathFrames;
		frameDuration = deathFrameDuration;
		break;

	case KnightAnimationState::UpAttack:
		frames = &upAttackFrames;
		frameDuration = attackFrameDuration;
		break;

	case KnightAnimationState::DownAttack:
		frames = &downAttackFrames;
		frameDuration = attackFrameDuration;
		break;

	case KnightAnimationState::Respawn:
		frames = &respawnFrames;
		frameDuration = respawnFrameDuration;
		break;


	case KnightAnimationState::FocusEffect:
		frames = &focusEffectFrames;
		frameDuration = focusingHealFrameDuraiton;
		break;
	}

	if (frames == nullptr || frames->empty())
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
		if (currentState == KnightAnimationState::Idle || currentState == KnightAnimationState::Focus || currentState == KnightAnimationState::FocusEffect)
		{
			currentFrame = 0;
		}
		else if (currentState == KnightAnimationState::Run)
		{
			// 0~4는 Idle에서 Run으로 넘어가는 프레임
			currentFrame = 5;
		}
		else
		{
			// 점프, 낙하, 착지는 반복하지 않음
			currentFrame = frames->size() - 1;
			animationFinished = true;
		}
	}

	ApplyCurrentFrame(sprite);
}

void KnightAnimation::Reset(sf::Sprite& sprite)
{
	currentState = KnightAnimationState::Idle;
	currentFrame = 0;
	elapsedTime = 0.f;
	animationFinished = false;

	ApplyCurrentFrame(sprite);
}

bool KnightAnimation::IsFinished() const
{
	return animationFinished;
}

bool KnightAnimation::LoadRecoil(const std::string& folderPath, int frameCount)
{
	{
		return LoadFrames(
			recoilFrames,
			folderPath,
			"Recoil",
			frameCount);
	}
}

bool KnightAnimation::LoadFocus(const std::string& folderPath, int frameCount)
{
	return LoadFrames(focusFrames, folderPath, "Focus", frameCount);
}

bool KnightAnimation::LoadDeath(const std::string& folderPath, int frameCount)
{
	return LoadFrames(deathFrames, folderPath, "Death", frameCount);
}

bool KnightAnimation::LoadUpAttack(const std::string& folderPath, int frameCount)
{
	return LoadFrames(upAttackFrames, folderPath, "UpSlash", frameCount);
}

bool KnightAnimation::LoadUpAttackEffect(const std::string& folderPath, int frameCount)
{
	return LoadFrames(upAttackEffectFrames, folderPath, "UpSlashEffect", frameCount);
}

bool KnightAnimation::LoadDownAttack(const std::string& folderPath, int frameCount)
{
	return LoadFrames(downAttackFrames, folderPath, "DownSlash", frameCount);
}

bool KnightAnimation::LoadDownAttackEffect(const std::string& folderPath, int frameCount)
{
	return LoadFrames(downAttackEffectFrames, folderPath, "DownSlashEffect", frameCount);
}

bool KnightAnimation::LoadRespawn(const std::string& folderPath, int frameCount)
{
	return LoadFrames(respawnFrames, folderPath, "Wake", frameCount);
}

bool KnightAnimation::LoadFocusHeal(const std::string& folderPath, int frameCount)
{
	return LoadFrames(focusEffectFrames, folderPath, "Charge", frameCount);
}

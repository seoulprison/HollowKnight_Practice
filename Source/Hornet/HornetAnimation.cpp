#include "Hornet/HornetAnimation.h"

#include <iostream>
#include <sstream>
#include <iomanip>

bool HornetAnimation::H_LoadFrames(std::vector<sf::Texture>& frames, const std::string& folderPath, const std::string& filePrefix, int frameCount)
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
			std::cout << "애니메이션 로드 실패: " << fileName.str() << std::endl;

			frames.pop_back();
			return false;
		}
	}
	return true;
}

void HornetAnimation::H_ApplyCurrentFrame(sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames = nullptr;

	switch (currentState)
	{
	case HornetAnimationState::Idle:
		frames = &idleFrames;
		break;

	case HornetAnimationState::Run:
		frames = &runFrames;
		break;

	case HornetAnimationState::Jump:
		frames = &jumpFrames;
		break;

	case HornetAnimationState::Fall:
		frames = &fallFrames;
		break;

	case HornetAnimationState::Land:
		frames = &landFrames;
		break;

	case HornetAnimationState::GroundDashAntic:
		frames = &dashRecoverFrames;
		break;

	case HornetAnimationState::GroundDash:
		frames = &groundDashFrames;
		break;

	case HornetAnimationState::GroundDashRecover:
		frames = &dashRecoverFrames;
		break;

	case HornetAnimationState::AirDash:
		frames = &airDashFrames;
		break;

	case HornetAnimationState::ThrowStart:
		frames = &throwStartFrames;
		break;

	case HornetAnimationState::Throw:
		frames = &throwFrames;
		break;

	case HornetAnimationState::ThrowRecover:
		frames = &throwRecoverFrames;
		break;

	case HornetAnimationState::GrounHarpoonAntic:
		frames = &groundHarpoonAnticFrames;
		break;

	case HornetAnimationState::GroundHarpoonAttack:
		frames = &groundHarpoonAttackFrames;
		break;

	case HornetAnimationState::GroundHarpoonRecover:
		frames = &groundHarpoonRecoverFrames;
		break;

	case HornetAnimationState::AirHarpoonAntic:
		frames = &airHarpoonAnticFrames;
		break;

	case HornetAnimationState::AirHarpoonRecover:
		frames = &airHarpoonRecoverFrames;
		break;	

	case HornetAnimationState::StunGround:
		frames = &stunGroundFrames;
		break;

	case HornetAnimationState::StunAir:
		frames = &stunAirFrames;
		break;

	case HornetAnimationState::StunRecover:
		frames = &stunRecoverFrames;
		break;

	case HornetAnimationState::Wounded:
		frames = &woundedFrames;
		break;

	case HornetAnimationState::Evade:
		frames = &evadeFrames;
		break;

	case HornetAnimationState::StartBossFight:
		frames = &startBossFightFrames;
		break;

	case HornetAnimationState::Point:
		frames = &pointFrames;
		break;

	case HornetAnimationState::PointEnd:
		frames = &pointEndFrames;
		break;
	}
	

	if (frames != nullptr && !frames->empty() && currentFrame<frames->size())
	{
		sprite.setTexture((*frames)[currentFrame], true);
	}
}

bool HornetAnimation::H_LoadIdle(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(idleFrames, folderPath, "Idle", frameCount);
}

bool HornetAnimation::H_LoadRun(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(runFrames, folderPath, "Run", frameCount);
}

bool HornetAnimation::H_LoadJump(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(jumpFrames, folderPath, "Jump", frameCount);
}

bool HornetAnimation::H_LoadFall(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(fallFrames, folderPath, "Fall", frameCount);
}

bool HornetAnimation::H_LoadLand(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(landFrames, folderPath, "Hard Land", frameCount);
}

bool HornetAnimation::H_LoadGroundDash(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(groundDashFrames, folderPath, "G Dash", frameCount);
}

bool HornetAnimation::H_LoadDashRecover(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(dashRecoverFrames, folderPath, "G Dash Recover", frameCount);
}

bool HornetAnimation::H_LoadAirDash(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(airDashFrames, folderPath, "A Dash", frameCount);
}

bool HornetAnimation::H_LoadGroundDashEffect(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(groundDashEffectFrames, folderPath, "G Dash Effect", frameCount);
}

bool HornetAnimation::H_LoadAirDashEffect(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(airDashEffectFrames, folderPath, "Air Dash Effect", frameCount);
}

bool HornetAnimation::H_LoadThrowStart(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(throwStartFrames, folderPath, "Throw Side Start", frameCount);
}

bool HornetAnimation::H_LoadThrow(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(throwFrames, folderPath, "Throw", frameCount);
}

bool HornetAnimation::H_LoadThrowRecover(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(throwRecoverFrames, folderPath, "Throw Recover", frameCount);
}

bool HornetAnimation::H_LoadNeedle(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(needleFrames, folderPath, "Needle", frameCount);
}

bool HornetAnimation::H_LoadNeedleThread(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(needleThreadFrames, folderPath, "Needle Thread", frameCount);
}

bool HornetAnimation::H_LoadThrowEffect(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(throwEffectframes, folderPath, "Throw Effect", frameCount);
}

bool HornetAnimation::H_LoadGroundHarpoonAntic(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(groundHarpoonAnticFrames, folderPath, "Sphere Antic G", frameCount);
}

bool HornetAnimation::H_LoadGroundHarpoonAttack(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(groundHarpoonAttackFrames, folderPath, "Sphere Attack", frameCount);
}

bool HornetAnimation::H_LoadGroundHarpoonRecover(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(groundHarpoonRecoverFrames, folderPath, "Sphere Recover G", frameCount);
}

bool HornetAnimation::H_LoadSphereBall(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(sphereBallFrames, folderPath, "Sphere Ball", frameCount);
}

bool HornetAnimation::H_LoadAirHarpoonAntic(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(airHarpoonAnticFrames, folderPath, "Sphere Antic A", frameCount);
}

bool HornetAnimation::H_LoadAirHarpoonRecover(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(airHarpoonRecoverFrames, folderPath, "Sphere Recover A", frameCount);
}

bool HornetAnimation::H_LoadStunGround(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(stunGroundFrames, folderPath, "Stun", frameCount);
}

bool HornetAnimation::H_LoadStunAir(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(stunAirFrames, folderPath, "Stun Air", frameCount);
}

bool HornetAnimation::H_LoadStunRecover(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(stunRecoverFrames, folderPath, "Stun Recover", frameCount);
}

bool HornetAnimation::H_LoadWounded(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(woundedFrames, folderPath, "Wounded", frameCount);
}

bool HornetAnimation::H_LoadEvade(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(evadeFrames, folderPath, "Evade", frameCount);
}

bool HornetAnimation::H_LoadStartBossFight(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(startBossFightFrames, folderPath, "Flourish", frameCount);
}

bool HornetAnimation::H_LoadPoint(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(pointFrames, folderPath,"Point", frameCount);
}

bool HornetAnimation::H_LoadPointEnd(const std::string& folderPath, int frameCount)
{
	return H_LoadFrames(pointEndFrames, folderPath, "Point End", frameCount);
}



bool HornetAnimation::H_IsFinished() const
{
	return animationFinished;
}

bool HornetAnimation::H_IsThrowEffectFinished() const
{
	return throwEffectFinished;
}

void HornetAnimation::H_ResetDashEffect(
	sf::Sprite& effectSprite,
	bool isAirDash)
{
	dashEffectCurrentFrame = 0;
	dashEffectElapsedTime = 0.f;
	dashEffectFinished = false;

	const std::vector<sf::Texture>* frames =
		nullptr;

	if (isAirDash)
	{
		frames = &airDashEffectFrames;
	}
	else
	{
		frames = &groundDashEffectFrames;
	}

	if (frames == nullptr || frames->empty())
	{
		return;
	}

	effectSprite.setTexture(
		(*frames)[0],
		true);
}

void HornetAnimation::H_UpdateDashEffect(
	float deltaTime,
	sf::Sprite& effectSprite,
	bool isAirDash)
{
	if (dashEffectFinished)
	{
		return;
	}

	const std::vector<sf::Texture>* frames =
		nullptr;

	float frameDuration = 0.05f;

	if (isAirDash)
	{
		frames = &airDashEffectFrames;
		frameDuration = 0.06f;
	}
	else
	{
		frames = &groundDashEffectFrames;
		frameDuration = 0.05f;
	}

	if (frames == nullptr || frames->empty())
	{
		return;
	}

	dashEffectElapsedTime += deltaTime;

	if (dashEffectElapsedTime < frameDuration)
	{
		return;
	}

	dashEffectElapsedTime -= frameDuration;
	dashEffectCurrentFrame++;

	if (dashEffectCurrentFrame >= frames->size())
	{
		dashEffectCurrentFrame =
			frames->size() - 1;

		dashEffectFinished = true;
	}

	effectSprite.setTexture(
		(*frames)[dashEffectCurrentFrame],
		true);
}

void HornetAnimation::H_ResetNeedle(sf::Sprite& needlesprite)
{
	needlecurrentFrame = 0.f;
	needleElapsedTime = 0.f;

	if (needleFrames.empty())
	{
		return;
	}

	needlesprite.setTexture(needleFrames[0], true);
}

void HornetAnimation::H_UpdateNeedle(float deltaTime, sf::Sprite& needleSprite)
{
	if (needleFrames.empty())
	{
		return;
	}

	needleElapsedTime += deltaTime;

	if (needleElapsedTime < needleFrameDuration)
	{
		return;
	}

	needleElapsedTime -= needleFrameDuration;

	needlecurrentFrame++;

	if (needlecurrentFrame >= needleFrames.size())
	{
		needlecurrentFrame = 0;
	}

	needleSprite.setTexture(needleFrames[needlecurrentFrame], true);
}

void HornetAnimation::H_ResetNeedleThread(sf::Sprite& threadSprite)
{
	needleThreadCurrentFrame = 0;
	needleThreadElapsedTime = 0.f;
	needleThreadFinished = false;

	if (needleThreadFrames.empty())
	{
		return;
	}

	threadSprite.setTexture(needleThreadFrames[0], true);
}

void HornetAnimation::H_UpdateNeedleThread(float deltaTime, sf::Sprite& threadSprite)
{
	if (needleThreadFrames.empty() || needleThreadFinished)
	{
		return;
	}

	needleThreadElapsedTime += deltaTime;

	if (needleThreadElapsedTime < needleThreadFrameDuration)
	{
		return;
	}

	needleThreadElapsedTime -= needleThreadFrameDuration;

	needleThreadCurrentFrame++;

	if (needleThreadCurrentFrame >= needleThreadFrames.size())
	{
		needleThreadCurrentFrame = needleThreadFrames.size() - 1;

		needleThreadFinished = true;
	}

	threadSprite.setTexture(needleThreadFrames[needleThreadCurrentFrame],true);
}

void HornetAnimation::H_ResetThrowEffect(sf::Sprite& effectSprite)
{
	threowEffectcurrentFrame = 0;
	throwEffectElapsedTime = 0;
	throwEffectFinished = false;

	if (throwEffectframes.empty())
	{
		throwEffectFinished = true;
		return;
	}

	effectSprite.setTexture(throwEffectframes[0], true);
}

void HornetAnimation::H_UpdateThrowEffect(float deltaTime, sf::Sprite& effectSprite)
{
	if (throwEffectframes.empty() || throwEffectFinished)
	{
		return;
	}

	throwEffectElapsedTime += deltaTime;

	if (throwEffectElapsedTime < throwEffectFrameDuration)
	{
		return;
	}

	throwEffectElapsedTime -= throwEffectFrameDuration;

	threowEffectcurrentFrame++;

	if (threowEffectcurrentFrame >= throwEffectframes.size())
	{
		threowEffectcurrentFrame = throwEffectframes.size() - 1;

		throwEffectFinished = true;
		return;
	}

	effectSprite.setTexture(throwEffectframes[threowEffectcurrentFrame],true);
}

void HornetAnimation::H_ResetSphereBall(sf::Sprite& sphereSprite)
{
	sphereBallCurrentFrame = 0;
	sphereBallElapsedTime = 0;
	{
		if (sphereBallFrames.empty())
		{
			return;
		}

		sphereSprite.setTexture(sphereBallFrames[0], true);
	}
}

void HornetAnimation::H_UpdateSphereBall(float deltaTime, sf::Sprite& sphereSprite)
{
	if (sphereBallFrames.empty())
	{
		return;
	}

	sphereBallElapsedTime += deltaTime;

	if (sphereBallElapsedTime < sphereBallFrameDuration)
	{
		return;
	}

	sphereBallElapsedTime -= sphereBallFrameDuration;

	sphereBallCurrentFrame++;

	if (sphereBallCurrentFrame >= sphereBallFrames.size())
	{
		sphereBallCurrentFrame = 0;
	}

	sphereSprite.setTexture(sphereBallFrames[sphereBallCurrentFrame], true);
}

void HornetAnimation::H_Update(float deltaTime, sf::Sprite& sprite)
{
	const std::vector<sf::Texture>* frames = nullptr;
	float frameDuration = 0.1f;


	switch (currentState)
	{
	case HornetAnimationState::Idle:
		frames = &idleFrames;
		frameDuration = idleFrameDuration;
		break;

	case HornetAnimationState::Run:
		frames = &runFrames;
		frameDuration = runFrameDuration;
		break;

	case HornetAnimationState::Jump:
		frames = &jumpFrames;
		frameDuration = jumpFrameDuration;
		break;

	case HornetAnimationState::Fall:
		frames = &fallFrames;
		frameDuration = fallFrameDuration;
		break;

	case HornetAnimationState::Land:
		frames = &landFrames;
		frameDuration = landFrameDuration;
		break;

	case HornetAnimationState::GroundDashAntic:
		frames = &dashRecoverFrames;
		frameDuration = groundDashAnticFrameDuration;
		break;

	case HornetAnimationState::GroundDash:
		frames = &groundDashFrames;
		frameDuration = groundDashFrameDuration;
		break;

	case HornetAnimationState::GroundDashRecover:
		frames = &dashRecoverFrames;
		frameDuration = groundDashRecoverDuration;
		break;

	case HornetAnimationState::AirDash:
		frames = &airDashFrames;
		frameDuration = airDashFrameDuration;
		break;

	case HornetAnimationState::ThrowStart:
		frames = &throwStartFrames;
		frameDuration = throwStartFrameDuration;
		break;

	case HornetAnimationState::Throw:
		frames = &throwFrames;
		frameDuration = throwFrameDuration;
		break;

	case HornetAnimationState::ThrowRecover:
		frames = &throwRecoverFrames;
		frameDuration = throwRecoverFrameDuration;
		break;

	case HornetAnimationState::GrounHarpoonAntic:
		frames = &groundHarpoonAnticFrames;
		frameDuration = groundHarpoonAnticFrameDuration;
		break;

	case HornetAnimationState::GroundHarpoonAttack:
		frames = &groundHarpoonAttackFrames;
		frameDuration = groundHarpoonAttackFrameDuration;
		break;

	case HornetAnimationState::GroundHarpoonRecover:
		frames = &groundHarpoonRecoverFrames;
		frameDuration = groundHarpoonRecoverFrameDuration;
		break;

	case HornetAnimationState::AirHarpoonAntic:
		frames = &airHarpoonAnticFrames;
		frameDuration = airHarpoonAnticFrameDuration;

	case HornetAnimationState::AirHarpoonRecover:
		frames = &airHarpoonRecoverFrames;
		frameDuration = airHarpoonRecoverFrameDuration;
		break;
		
	case HornetAnimationState::StunGround:
		frames = &stunGroundFrames;
		frameDuration = stunGroundFrameDuration;
		break;

	case HornetAnimationState::StunAir:
		frames = &stunAirFrames;
		frameDuration = stunAirFrameDuration;
		break;

	case HornetAnimationState::StunRecover:
		frames = &stunRecoverFrames;
		frameDuration = stunRecoverFrameDuration;
		break;

	case HornetAnimationState::Wounded:
		frames = &woundedFrames;
		break;

	case HornetAnimationState::Evade:
		frames = &evadeFrames;
		break;

	case HornetAnimationState::StartBossFight:
		frames = &startBossFightFrames;
		break;

	case HornetAnimationState::Point:
		frames = &pointFrames;
		break;

	case HornetAnimationState::PointEnd:
		frames = &pointEndFrames;
		break;
	}
	
	if (frames == nullptr || frames->empty())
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

	if (currentState ==
		HornetAnimationState::GroundDashAntic)
	{
		if (currentFrame > 0)
		{
			currentFrame--;
			H_ApplyCurrentFrame(sprite);
		}
		else
		{
			animationFinished = true;
		}

		return;
	}

	currentFrame++;
	if (currentFrame >= frames->size())
	{
		if (currentState ==
			HornetAnimationState::Land ||
			currentState ==
			HornetAnimationState::GroundDashRecover ||
			currentState == HornetAnimationState::ThrowStart ||
			currentState == HornetAnimationState::Throw ||
			currentState == HornetAnimationState::ThrowRecover||
			currentState == HornetAnimationState::GrounHarpoonAntic||
			currentState == HornetAnimationState::GroundHarpoonAttack||
			currentState == HornetAnimationState::GroundHarpoonRecover||
			currentState == HornetAnimationState::AirHarpoonAntic||
			currentState == HornetAnimationState::AirHarpoonRecover||
			currentState == HornetAnimationState::StunRecover||
			currentState == HornetAnimationState::Wounded ||
			currentState == HornetAnimationState::Evade||
			currentState == HornetAnimationState::StartBossFight||
			currentState == HornetAnimationState::Point||
			currentState == HornetAnimationState::PointEnd)
		{
			currentFrame = frames->size() - 1;
			animationFinished = true;
		}
		else
		{
			currentFrame = 0;
		}
	}
	H_ApplyCurrentFrame(sprite);
}

void HornetAnimation::H_Reset(sf::Sprite& sprite)
{
	currentState = HornetAnimationState::Idle;
	currentFrame = 0;
	elapsedTime = 0.f;
	animationFinished = false;

	H_ApplyCurrentFrame(sprite);
}

void HornetAnimation::H_SetState(
	HornetAnimationState newState,
	sf::Sprite& sprite)
{
	if (currentState == newState)
	{
		return;
	}

	currentState = newState;
	currentFrame = 0;

	if (newState == HornetAnimationState::GroundDashAntic && !dashRecoverFrames.empty())
	{
		currentFrame = dashRecoverFrames.size() - 1;
	}

	elapsedTime = 0.f;
	animationFinished = false;

	H_ApplyCurrentFrame(sprite);
}

bool HornetAnimation::H_IsNeedleThreadFinished() const
{
	return needleThreadFinished;
}
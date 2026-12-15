#include "Effects/EffectEtcAnimation.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <utility>

bool EffectEtcAnimation::LoadFrames(
    const std::string& folderPath,
    const std::string& filePrefix,
    int frameCount)
{
    frames.clear();

    for (int i = 0; i < frameCount; i++)
    {
        std::ostringstream filePath;

        filePath << folderPath
            << "/"
            << filePrefix
            << "_"
            << std::setw(3)
            << std::setfill('0')
            << i
            << ".png";

        sf::Texture texture;

        if (!texture.loadFromFile(filePath.str()))
        {
            std::cout << "Effect animation load failed: "
                << filePath.str()
                << std::endl;

            frames.clear();
            return false;
        }

        frames.push_back(std::move(texture));
    }

    return true;
}

void EffectEtcAnimation::E_Reset(sf::Sprite& sprite)
{
    if (frames.empty())
    {
        return;
    }

    currentFrame = 0;
    elapsedTime = 0.f;
    animationFinished = false;

    sprite.setTexture(frames[currentFrame], true);
}

void EffectEtcAnimation::E_Update(
    float deltaTime,
    sf::Sprite& sprite)
{
    if (frames.empty() || animationFinished)
    {
        return;
    }

    elapsedTime += deltaTime;

    if (elapsedTime >= frameDuration)
    {
        elapsedTime = 0.f;
        currentFrame++;

        if (currentFrame >= frames.size())
        {
            currentFrame = frames.size() - 1;
            animationFinished = true;
        }

        sprite.setTexture(frames[currentFrame], true);
    }
}

bool EffectEtcAnimation::E_IsFinished() const
{
    return animationFinished;
}

void EffectEtcAnimation::E_UpdateLoop(float deltaTime, sf::Sprite& sprite)
{
    if (frames.empty())
    {
        return;
    }

    elapsedTime += deltaTime;

    if (elapsedTime >= frameDuration)
    {
        elapsedTime = 0.f;
        currentFrame++;


        //마지막 프레임 뒤면 다시 첫 프레임으로 돌아간다.
        if (currentFrame >= frames.size())
        {
            currentFrame = 0;
        }

        sprite.setTexture(frames[currentFrame], true);
    }
}

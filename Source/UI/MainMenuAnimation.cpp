#include "UI/MainMenuAnimation.h"

#include <iostream>
#include <sstream>
#include <iomanip>

bool MenuAnimation::Load(const std::string& folderPath, int frameCount)
{
    frames.clear();
    frames.reserve(frameCount);

    for (int i = 0; i < frameCount; ++i)
    {
        std::ostringstream fileName;

        fileName
            << folderPath
            << "/Menu_"
            << std::setw(3)
            << std::setfill('0')
            << i
            << ".png";

        frames.emplace_back();

        if (!frames.back().loadFromFile(fileName.str()))
        {
            std::cout
                << "메뉴 프레임 로드 실패: " << fileName.str() << std::endl;

            frames.pop_back();
            return false;
        }
    }

    return true;
}

void MenuAnimation::Reset(sf::Sprite& sprite)
{
    if (frames.empty())
    {
        return;
    }

    currentFrame = 0;
    elapsedTime = 0.f;

    sprite.setTexture(frames[currentFrame], true);
}

void MenuAnimation::Update(
    float deltaTime,
    sf::Sprite& sprite)
{
    if (frames.empty())
    {
        return;
    }

    elapsedTime += deltaTime;

    while (elapsedTime >= frameDuration)
    {
        elapsedTime -= frameDuration;

        currentFrame++;

        if (currentFrame >= frames.size())
        {
            currentFrame = 0;
        }
    }

    sprite.setTexture(frames[currentFrame], true);
}
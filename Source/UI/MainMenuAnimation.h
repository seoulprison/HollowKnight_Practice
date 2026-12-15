#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class MenuAnimation
{
private:
    std::vector<sf::Texture> frames;

    std::size_t currentFrame = 0;

    float elapsedTime = 0.f;
    float frameDuration = 0.1f;

public:
    bool Load(const std::string& folderPath, int frameCount);

    void Reset(sf::Sprite& sprite);

    void Update(float deltaTime, sf::Sprite& sprite);
};
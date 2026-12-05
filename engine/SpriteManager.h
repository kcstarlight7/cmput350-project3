#pragma once

#include <unordered_map>
#include <vector>
#include <stdexcept>


#include "MathUtil.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

namespace ECSEngine {

using SpriteID = size_t;

class SpriteManager {
public:
    SpriteManager() = default;
    ~SpriteManager() = default;
    [[nodiscard]] SpriteID RegisterTexture(const std::string& texturePath, const Rect& sourceRect);
    SpriteID RegisterTexture(const std::string& texturePath);
    sf::Sprite& GetSprite(SpriteID id);
    sf::Texture& GetTexture() { return mTexture; };
    SpriteID RegisterSolidColorTexture(sf::Color color);
    sf::Sprite& ResizeAndGetColorSprite(SpriteID id, Point2D size);
    sf::IntRect& GetSpriteOriginalSize(SpriteID id) { 
        return mSpriteOriginalSize.find(id)->second; 
    }

private:
    int mRowMinY, mRowMaxY, mColMinX;
    sf::Texture mTexture;
    std::unordered_map<std::string, SpriteID> mSpriteMap;
    std::vector<sf::Sprite> mSprites;
    std::unordered_map<SpriteID, sf::IntRect> mSpriteOriginalSize;
};

}  // namespace ECSEngine

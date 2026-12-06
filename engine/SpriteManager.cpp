#include "SpriteManager.h"
#include <SFML/Graphics/Image.hpp>
#include <stdexcept>

namespace ECSEngine {

SpriteID SpriteManager::RegisterTexture(const std::string& texturePath, const Rect& sourceRect) {
    // load and copy the sprite into a single internal sprite sheet / texture

    int x = static_cast<int>(sourceRect.topLeft.x);
    int y = static_cast<int>(sourceRect.topLeft.y);
    int width = static_cast<int>(sourceRect.width);
    int height = static_cast<int>(sourceRect.height);
    std::string key = texturePath + "_" + std::to_string(x) + "_" + std::to_string(y) + "_" +
                      std::to_string(width) + "_" + std::to_string(height);
    auto it = mSpriteMap.find(key);
    if (it != mSpriteMap.end()) {
        return it->second;
    }
    if (mTexture.getSize().x == 0) { // if texture doesn't have anything
        mRowMinY = 0;
        mRowMaxY = 0;
        mColMinX = 0;
        mTexture.resize(sf::Vector2u(width, height));
    } else {
        // create new texture
        sf::Texture newTexture;
        // update: mColMinX + width, mRowMinY + height or mRowMaxY
        sf::Vector2u newSize = {static_cast<unsigned int>(mColMinX + width), 
            static_cast<unsigned int>(std::max(mRowMinY + height, mRowMaxY))};
        newTexture.resize(newSize);
        newTexture.update(mTexture, sf::Vector2u(0, 0));
        mTexture = newTexture;
    }

    // copies target area into image, then updates texture with image
    sf::Image initialImage;
    initialImage.loadFromFile(texturePath);
    sf::IntRect area({x, y}, {width, height});
    sf::Image resultImage(sf::Vector2u(width, height), sf::Color::White);
    resultImage.copy(initialImage, {0, 0}, area);
    mTexture.update(resultImage, sf::Vector2u(mColMinX, mRowMinY));
    sf::Sprite sprite(mTexture);
    sprite.setTextureRect(sf::IntRect({mColMinX, mRowMinY}, {width, height}));
    //std::cout << sprite.getTextureRect().size.y << "\n";
    mSprites.push_back(sprite);

    SpriteID id = mSprites.size() - 1;
    mSpriteMap.insert(std::pair<std::string, SpriteID>(key, id));
    mSpriteOriginalSize.insert(std::pair(id, sf::IntRect({mColMinX, mRowMinY}, {width, height})));

    mColMinX = mColMinX + width;
    mRowMaxY = std::max(mRowMaxY, mRowMinY + height);

    return id;
}

SpriteID SpriteManager::RegisterTexture(const std::string& texturePath) {
    sf::Image initialImage;
    initialImage.loadFromFile(texturePath);
    sf::Vector2u imgSize = initialImage.getSize();

    int width = static_cast<int>(imgSize.x);
    int height = static_cast<int>(imgSize.y);
    
    return RegisterTexture(texturePath, ECSEngine::Rect(ECSEngine::Point2D(0, 0), width, height));
}

sf::Sprite& SpriteManager::GetSprite(SpriteID id) { return mSprites[id]; }

SpriteID SpriteManager::RegisterSolidColorTexture(sf::Color color) {
    std::string key = "r" + std::to_string(color.r) + "_" + "g" + std::to_string(color.g) + "_" +
                      "b" + std::to_string(color.b) + "_" + "a" + std::to_string(color.a);
    auto it = mSpriteMap.find(key);
    if (it != mSpriteMap.end()) {
        return it->second;
    }
    if (mTexture.getSize().x == 0) {
        mRowMinY = 0;
        mRowMaxY = 0;
        mColMinX = 0;
        mTexture.resize(sf::Vector2u(1, 1));
    } else {
        // create new texture
        sf::Texture newTexture;
        // update: mColMinX + width, mRowMinY + height or mRowMaxY
        sf::Vector2u newSize = {static_cast<unsigned int>(mColMinX + 1),
                                static_cast<unsigned int>(std::max(mRowMinY + 1, mRowMaxY))};
        newTexture.resize(newSize);
        newTexture.update(mTexture, sf::Vector2u(0, 0));
        mTexture = newTexture;
    }

    sf::Image image({1, 1}, color);
    mTexture.update(image, sf::Vector2u(mColMinX, mRowMinY));
    sf::Sprite sprite(mTexture);
    sprite.setTextureRect(sf::IntRect({mColMinX, mRowMinY}, {1, 1}));
    mSprites.push_back(sprite);

    mColMinX += 1;
    mRowMaxY = std::max(mRowMaxY, mRowMaxY + 1);

    SpriteID id = mSprites.size() - 1;
    mSpriteMap.insert(std::pair<std::string, SpriteID>(key, id));
    mSpriteOriginalSize.insert(std::pair(id, sf::IntRect({0, 0}, {1, 1})));

    return id;
}

sf::Sprite& SpriteManager::ResizeAndGetColorSprite(SpriteID id, Point2D size) { 
    sf::Sprite& sprite = mSprites[id]; 
    sprite.setScale({size.x, size.y});

    return sprite;
}

}  // namespace ECSEngine

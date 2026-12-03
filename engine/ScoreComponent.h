#pragma once

#include <unordered_map>

#include "MathUtil.h"
#include "SpriteManager.h"

namespace ECSEngine {

// The sprite rectangle is relative to the entity location in the world
// This is only defined if an entity also has a LocationComponent.
class ScoreComponent {
public:
    float score;
    int combo;
    SpriteID digitTextureID[10];
    EntityID digitID[7];
    EntityID dotEntity;
    SpriteID dotTexture;
    SpriteID transparentDigitID;
    EntityID percentEntity;
    SpriteID percentTexture;
    EntityID comboEntity;
    SpriteID comboSprite;

private:
};

}  // namespace ECSEngine

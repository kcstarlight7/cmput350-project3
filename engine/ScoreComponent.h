#pragma once

#include <unordered_map>

#include "MathUtil.h"
#include "SpriteManager.h"
#include "Entity.h"

namespace ECSEngine {

// The sprite rectangle is relative to the entity location in the world
// This is only defined if an entity also has a LocationComponent.
class ScoreComponent {
public:
    float score = 0;
    int combo = 0;
    SpriteID digitTextureID[10];
    EntityID digitID[7];
    EntityID dotEntity;
    SpriteID dotTexture;
    SpriteID transparentDigitID;
    EntityID percentEntity;
    SpriteID percentTexture;
    EntityID comboEntity;
    SpriteID comboSprite;
    EntityID comboDisplayEntity;
    int cools = 0;
    int goods = 0;
    int misses = 0;
    int maxCombo = 0;

private:
};

}  // namespace ECSEngine

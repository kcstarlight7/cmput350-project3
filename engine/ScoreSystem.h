#pragma once

#include <cmath>

namespace ECSEngine {

template <typename... Components>
class ScoreSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("ScoreSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        auto& entityManager = engine->GetEntityManager();
        int score;
        auto& scoreComponent = entityManager.template GetComponentStorage<ScoreComponent>().mStorage[0];

        score = std::round(scoreComponent.score * 10000.0);
        int digitCount = 0;
        while (score > 0) {
            // from right to left (rev order)
            int digit = score % 10;
            auto& currentEntity = scoreComponent.digitID[6 - digitCount];
            entityManager.template GetComponent<SpriteComponent>(currentEntity).textureID =
                scoreComponent.digitTextureID[digit];
            entityManager.template GetComponent<SpriteComponent>(currentEntity).worldSpace =
                false;
            score /= 10;
            digitCount++;
        }
        while (digitCount != 7) {
            // fill rest with 0 if score is less than 3 digits long
            // assumes digitTextureID is filled from 0 to 9 instead of 1 to 9 then 0
            auto& currentEntity = scoreComponent.digitID[6 - digitCount];
            SpriteComponent& spriteComp =
                entityManager.template GetComponent<SpriteComponent>(currentEntity);
            if (digitCount > 4) {
                spriteComp.textureID = scoreComponent.transparentDigitID;
            } else {
                spriteComp.textureID = scoreComponent.digitTextureID[0];
            }
            digitCount++;
        }
        for (auto& digit : scoreComponent.digitID) {
            SpriteComponent& spriteComp =
                entityManager.template GetComponent<SpriteComponent>(digit);
            if (std::round(scoreComponent.score * 10000.0) > 700000) {
                engine->GetSpriteManager().GetSprite(spriteComp.textureID).setColor(
                    sf::Color(255, 255, 0));
            } else {
                engine->GetSpriteManager().GetSprite(spriteComp.textureID).setColor(
                    sf::Color(0, 255, 255));
            }
        }
        if (std::round(scoreComponent.score * 10000.0) > 700000) {
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.dotTexture)
                .setColor(sf::Color(255, 255, 0));
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.percentTexture)
                .setColor(sf::Color(255, 255, 0));
        } else {
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.dotTexture)
                .setColor(sf::Color(0, 255, 255));
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.percentTexture)
                .setColor(sf::Color(0, 255, 255));
        }

        if (scoreComponent.combo != 0) {
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.comboSprite)
                .setColor(sf::Color(128, 182, 179, 255));
            TextComponent& textComp = engine->GetEntityManager().template GetComponent<TextComponent>(
                scoreComponent.comboDisplayEntity);
            textComp.content = std::to_string(scoreComponent.combo);
            textComp.textColor = sf::Color(155, 220, 216, 255);
        } else {
            engine->GetSpriteManager()
                .GetSprite(scoreComponent.comboSprite)
                .setColor(sf::Color(128, 182, 179, 0));
            TextComponent& textComp = engine->GetEntityManager().template GetComponent<TextComponent>(
                scoreComponent.comboDisplayEntity);
            textComp.textColor = sf::Color(155, 220, 216, 0);
        }


        return kContinue;
    }
};

}  // namespace ECSEngine

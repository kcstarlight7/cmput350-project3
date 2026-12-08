#pragma once
namespace ECSEngine {

/*
    DifficultySystem:
    @brief A system that handles the difficulty selection logic and updates the appearance of the
   difficulty buttons based on the selected difficulty.
*/
template <typename... Components>
class DifficultySystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("DifficultySystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        EntityManager<Components...>& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<DifficultyComponent>(currentID)) {
                // SPRITE/APPEARANCE UPDATE
                DifficultyComponent& diffComp =
                    entityManager.template GetComponent<DifficultyComponent>(currentID);
                float factor = engine->GetWindowManager().GetWindowBounds().width / 1920;

                // approach requires sprite origin to be set in center when added

                // SPRITE/APPEARANCE REWRITE

                for (int i = 0; i < diffComp.buttonEntities.size(); i++) {
                    SpriteComponent& spriteComp =
                        entityManager.template GetComponent<SpriteComponent>(diffComp.buttonEntities[i]);
                    LocationComponent& locComp =
                        entityManager.template GetComponent<LocationComponent>(diffComp.buttonEntities[i]);
                    if ((diffComp.selected - 1) == i) {
                        if (diffComp.selected != diffComp.lastSelected) {
                            engine->GetSpriteManager()
                                .GetSprite(diffComp.selectedBase)
                                .setColor(diffComp.colors[i]);
                            engine->GetSpriteManager()
                                .GetSprite(diffComp.selectedBase)
                                .setScale({factor, factor});
                            spriteComp.textureID = diffComp.selectedBase;
                            // 1143, 998
                            // 1120, 938
                            // locComp.loc.x -= (23 * factor);
                            // locComp.loc.y -= (60 * factor);
                            locComp.loc.x = diffComp.topLefts[i].x - (23 * factor);
                            locComp.loc.y = diffComp.topLefts[i].y - (60 * factor);

                            LocationComponent& textLoc =
                                entityManager.template GetComponent<LocationComponent>(
                                    diffComp.textEntities[i]);
                            // textLoc.loc.y -= (diffComp.adjustment * factor);
                            textLoc.loc.y = diffComp.textTLs[i].y - (diffComp.adjustment * factor);
                        
                            //reset
                            if (diffComp.lastSelected != 0) {
                                SpriteComponent& lastSprite =
                                    entityManager.template GetComponent<SpriteComponent>(
                                        diffComp.buttonEntities[diffComp.lastSelected - 1]);
                                LocationComponent& lastLoc =
                                    entityManager.template GetComponent<LocationComponent>(
                                        diffComp.buttonEntities[diffComp.lastSelected - 1]);
                                lastSprite.textureID =
                                    diffComp.buttonSprites[diffComp.lastSelected - 1];
                                lastLoc.loc = diffComp.topLefts[diffComp.lastSelected - 1];
                                LocationComponent& lastTextLoc =
                                    entityManager.template GetComponent<LocationComponent>(
                                        diffComp.textEntities[diffComp.lastSelected - 1]);
                                lastTextLoc.loc.y = diffComp.textTLs[diffComp.lastSelected - 1].y;
                            }
                        }
                        diffComp.lastSelected = diffComp.selected;
                    }
                }
            }
        }
        return kContinue;
    }
};

}  // namespace ECSEngine
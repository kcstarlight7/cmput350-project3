#pragma once

namespace ECSEngine {
/*
    MainMenuSystem:
    @brief A system that handles the menus of the game. It manages the display and interaction of the menu items.
*/

	template <typename... Components>
	class MainMenuSystem : public System<Components...> {
    public:
        const std::string& GetName() const override {
            static std::string name("MainMenuSystem");
            return name;
        }

        tSystemReturn Run(SceneView<Components...>* engine) override {
            auto& entityManager = engine->GetEntityManager();
            for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend();
                 ++iterator) {
                auto currentID = iterator->GetID();
                if (entityManager.template HasComponent<MenuComponent>(currentID)) {
                    //SPRITE/APPEARANCE UPDATE
                    MenuComponent& menuComp = entityManager.template GetComponent<MenuComponent>(currentID);
                    float factor = engine->GetWindowManager().GetWindowBounds().width / 1920;

                    //approach requires sprite origin to be set in center when added

                    //SPRITE/APPEARANCE REWRITE
                    
                    for (int i = 0; i < menuComp.menuLength; i++) {
                        SpriteComponent& spriteComp =
                            entityManager.template GetComponent<SpriteComponent>(menuComp.buttonEntities[i]);
                        LocationComponent& locComp =
                            entityManager.template GetComponent<LocationComponent>(menuComp.buttonEntities[i]);
                        if ((menuComp.lastSelected - 1) == i) {
                            // currently selected button
                            spriteComp.textureID = menuComp.buttons[1];
                            locComp.loc.y =
                                ((menuComp.startTopLeft.y + menuComp.spacingPx * i)) * factor - menuComp.adjustment; 
                            // change button y loc to startTopLeft.y + spacing*(button order) - adjustment for text lift
                        } else {
                            spriteComp.textureID = menuComp.buttons[0];
                            locComp.loc.y =
                                ((menuComp.startTopLeft.y + menuComp.spacingPx * i)) * factor;
                        }
                    }
                }
            }
            return kContinue;
        }
	};

}
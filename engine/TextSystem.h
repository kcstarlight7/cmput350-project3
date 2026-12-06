#pragma once

namespace ECSEngine {

template <typename... Components>
class TextSystem : public System<Components...> {
public: 
	const std::string& GetName() const override { 
		static std::string name("TextSystem");
        return name;
	}

	tSystemReturn Run(SceneView<Components...>* engine) override { 
		EntityManager<Components...>& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<TextComponent>(currentID) &&
                entityManager.template HasComponent<LocationComponent>(currentID)) {
                TextComponent& textComp =
                    entityManager.template GetComponent<TextComponent>(currentID);
                LocationComponent& locComp =
                    entityManager.template GetComponent<LocationComponent>(currentID);

				sf::Font font(gResourcePath + "Cutepunch.ttf");
                sf::Text text(font, textComp.content, textComp.fontSize);

				text.setFillColor(textComp.textColor);

                if (textComp.outlineThickness != 0) {
                    text.setOutlineThickness(textComp.outlineThickness);
                    text.setOutlineColor(textComp.outlineColor);
                }

				sf::FloatRect bounds = text.getGlobalBounds();

				if (textComp.align[1]) {
					//center aligned
                    text.setOrigin({bounds.size.x / 2, 0});
                } else if (textComp.align[2]) {
                    // right aligned
                    text.setOrigin({bounds.size.x, 0});
                }

                text.setPosition({locComp.loc.x, locComp.loc.y});

                engine->GetWindowManager().GetWindow()->draw(text);
			}
		}
        return kContinue;
	}

};

}
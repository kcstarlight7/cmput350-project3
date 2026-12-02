#pragma once

#include "EntityManager.h"

namespace ECSEngine {
	
template<typename... Components>
class BackgroundMovementSystem : public System<Components...> {
public: 
	const std::string& GetName() const override { 
		static std::string name("BackgroundMovementSystem");
        return name;
	}

	tSystemReturn Run(SceneView<Components...>* engine) override {
        auto& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if ((entityManager.template HasComponent<MovementComponent>(currentID)) &&
                (entityManager.GetEntityType(currentID) == "Star")) {
                if (entityManager.template GetComponent<LocationComponent>(currentID).loc.y >
                    engine->GetWindowManager().GetWindowBounds().height) {
                    entityManager.template GetComponent<LocationComponent>(currentID).loc.y -=
                        engine->GetWindowManager().GetWindowBounds().height;
                }
            }
        }
        return kContinue;
    }
};

}
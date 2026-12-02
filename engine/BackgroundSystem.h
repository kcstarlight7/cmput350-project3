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
        EntityManager<Components...>& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<MovementComponent>(currentID)) {
                if (entityManager.template GetComponent<LocationComponent>(currentID).loc.y >
                    engine->GetWindowManager().GetWindowBounds().height) {
                    if (entityManager.GetEntityType(currentID) == "Star") {
                        //loops stars, removes other entities
                        entityManager.template GetComponent<LocationComponent>(currentID).loc.y -=
                            engine->GetWindowManager().GetWindowBounds().height;
                    } else if (entityManager.GetEntityType(currentID) == "Planet") {
                        entityManager.RemoveEntity(currentID);
                    }
                }
            }
        }
        return kContinue;
    }
};

}
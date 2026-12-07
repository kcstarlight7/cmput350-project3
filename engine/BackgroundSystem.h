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
        std::vector<EntityID> toBeRemoved;
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            //if (entityManager.template HasComponent<MovementComponent>(currentID)) {
            //    if (entityManager.template GetComponent<LocationComponent>(currentID).loc.y >
            //        engine->GetWindowManager().GetWindowBounds().height) {
            //        if (entityManager.GetEntityType(currentID) == "Star") {
            //            //loops stars, removes other entities
            //            entityManager.template GetComponent<LocationComponent>(currentID).loc.y -=
            //                engine->GetWindowManager().GetWindowBounds().height;
            //        } else if (entityManager.GetEntityType(currentID) == "Planet") {
            //            entityManager.RemoveEntity(currentID);
            //        }
            //    }
            //}
            float height = engine->GetWindowManager().GetWindowBounds().height;
            if (entityManager.GetEntityType(currentID) == "Star") {
                // loops stars, removes other entities
                LocationComponent& locComp =
                    entityManager.template GetComponent<LocationComponent>(currentID);
                if (locComp.loc.y > height) {
                    locComp.loc.y -=
                        engine->GetWindowManager().GetWindowBounds().height;
                }
                
            } else if (entityManager.GetEntityType(currentID) == "Planet") {
                if (entityManager.template HasComponent<LocationComponent>(currentID)) {
                    LocationComponent& locComp =
                        entityManager.template GetComponent<LocationComponent>(currentID);
                    if (locComp.loc.y > height) {
                        toBeRemoved.push_back(currentID);
                    }
                }
            }
        }

        for (EntityID i : toBeRemoved) {
            entityManager.RemoveEntity(i);
        }
        return kContinue;
    }
};

}
#pragma once

#include <numbers>

namespace ECSEngine {
/*
    ParticleSystem:
    @brief A system that manages particle emitters and their spawned particles. It handles the
   spawning and lifetime of particles based on the properties defined in the ParticleComponent. It
   also manages the deletion of expired particles and updates the state of emitters.
*/
template <typename... Components>
class ParticleSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name = "ParticleSystem";
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        auto& entityManager = engine->GetEntityManager();
        SpriteManager& spriteManager = engine->GetSpriteManager();
        ShaderManager& shaderManager = engine->GetShaderManager();

        std::vector<EntityID> emitters;

        std::vector<EntityID> pendingDelete;
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();

            // if entity has ParticleData, decrease its lifetime. add the particle ID into pendingDelete vector if lifetime is less than 0
            if (entityManager.template HasComponent<ParticleData>(currentID)) {
                ParticleData& particleData =
                    entityManager.template GetComponent<ParticleData>(currentID);
                particleData.lifetime--;
                if (particleData.lifetime <= 0) {
                    pendingDelete.push_back(currentID);
                }
            }


            if (entityManager.template HasComponent<ParticleComponent>(currentID)) {
                ParticleComponent& particleComp =
                    entityManager.template GetComponent<ParticleComponent>(currentID);

                // create a sprite if spriteID is -1
                if (particleComp.spriteID == -1) {
                    SpriteID spriteID = spriteManager.RegisterSolidColorTexture(particleComp.color);
                    sf::Sprite& sprite = spriteManager.ResizeAndGetColorSprite(
                        spriteID, {particleComp.radius * 2, particleComp.radius * 2});
                    particleComp.spriteID = spriteID;
                }

                if (particleComp.curInterval > 0) {
                    particleComp.curInterval--;
                    continue;
                }

                if (particleComp.parCount < particleComp.limit) {
                    emitters.push_back(currentID);
                }
            }
        }

        // Delete entities that are pending deletion
        for (const auto& id : pendingDelete) {
            // decrement owner count if owner exists
            ParticleData& particleData = entityManager.template GetComponent<ParticleData>(id);
            EntityID ownerID = particleData.owner;
            if (entityManager.template HasComponent<ParticleComponent>(ownerID)) {
                ParticleComponent& ownerComp =
                    entityManager.template GetComponent<ParticleComponent>(ownerID);
                ownerComp.parCount--;
            }
            
            entityManager.RemoveEntity(id);
        }

        // iterate through emitters and spawn particles
        for (EntityID id : emitters) {
            ParticleComponent& particleComp = entityManager.template GetComponent<ParticleComponent>(id);
            LocationComponent& locComp = entityManager.template GetComponent<LocationComponent>(id);

            if (particleComp.emitterDuration == 0) {
                continue;
            }
            particleComp.emitterDuration--;

            particleComp.parCount++;

            // spawn new particle
            EntityID newParticleID = entityManager.CreateEntity("Particle");

            ParticleData newParticleData;
            newParticleData.lifetime = particleComp.lifetime;
            newParticleData.owner = id;
            entityManager.AddComponent(newParticleID, newParticleData);

            particleComp.curInterval = particleComp.interval;
            // Add components to the new particle entity as needed

            MovementComponent parMovement;
            float angle = particleComp.angle;
            // if angle is -1, then randomize angle between 0 and 2 pi
            if (angle == -1) {
                angle = static_cast<float>(rand()) / RAND_MAX * 2 * std::numbers::pi_v<float>;
            } else {
                // randomize variation multiplier from -variation to +variation
                float variationMultiplier =
                    (static_cast<float>(rand()) / RAND_MAX * 2 - 1) * particleComp.variation;
                angle += std::numbers::pi_v<float> * variationMultiplier;
            }
            // random speed
            float speed = particleComp.vMin + static_cast<float>(rand()) / RAND_MAX *
                                                  (particleComp.vMax - particleComp.vMin);
            parMovement.velocity.x = cos(angle) * speed;
            parMovement.velocity.y = sin(angle) * speed;
            entityManager.AddComponent(newParticleID, parMovement);

            SpriteComponent parSprite;
            parSprite.textureID = particleComp.spriteID;
            parSprite.bounds =
                Rect(Point2D(0, 0), particleComp.radius * 2, particleComp.radius * 2);
            parSprite.worldSpace = true;


            entityManager.AddComponent(newParticleID, parSprite);

            LocationComponent parLocation;
            parLocation.loc = locComp.loc;
            entityManager.AddComponent(newParticleID, parLocation);
        }
        
        return kContinue;
    }
};

}  // namespace ECSEngine

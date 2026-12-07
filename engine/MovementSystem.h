#pragma once

namespace ECSEngine {

template <typename... Components>
class MovementSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("MovementSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        if (engine->mVarStorage.contains("pause")) {
            if (engine->mVarStorage["pause"] == "true") {
                return kContinue;
            }
        }

        auto& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<MovementComponent>(currentID)) {
                Point2D& velocity =
                    entityManager.template GetComponent<MovementComponent>(currentID).velocity;
                Point2D& currentLoc =
                    entityManager.template GetComponent<LocationComponent>(currentID).loc;

                if (entityManager.template HasComponent<CharacterComponent>(currentID)) {
                    CharacterComponent& charaComp =
                        entityManager.template GetComponent<CharacterComponent>(currentID);
                    int bpm = engine->GetSongManager().GetSelectedSong().bpm;
                    float speed = std::pow(2.f, (bpm - 320.f) / 60.f);
                    charaComp.curveProgress += speed;
                    float scale = 2 / (3 - cos(2 * charaComp.curveProgress));
                    currentLoc.x = charaComp.initialLoc.x + 30 * (scale * cos(charaComp.curveProgress));
                    currentLoc.y = charaComp.initialLoc.y + 30 * (scale * sin(2*charaComp.curveProgress) / 2);
                    //std::cout << currentLoc << std::endl;
                    continue;
                }

                int frames = engine->GetWindowManager().framesPerSecond;
                currentLoc += velocity;
            }
        }
        return kContinue;
    }
};

}  // namespace ECSEngine

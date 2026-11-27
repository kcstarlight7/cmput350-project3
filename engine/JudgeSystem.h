#pragma once

namespace ECSEngine {

template <typename... Components>
class JudgeSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("JudgeSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        auto& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<JudgeComponent>(currentID)) {
                JudgeComponent& judgeComp =
                    entityManager.template GetComponent<JudgeComponent>(currentID);
                std::vector<EntityID> notesToErase;
                for (EntityID i : judgeComp.notes) {
                    CollisionComponent& noteCollisionComp =
                        entityManager.template GetComponent<CollisionComponent>(i);

                    if (!noteCollisionComp.collide) {
                        notesToErase.push_back(i);
                    }
                }

                for (EntityID i : notesToErase) {
                    judgeComp.notes.erase(i);
                    entityManager.RemoveEntity(i);
                }

                // do judge keydown

                if (judgeComp.keydown && judgeComp.notes.size()) {
                    // calculate judgement
                    EntityID targetNote = judgeComp.notes.extract(judgeComp.notes.begin()).value();

                    // erase note
                    
                    entityManager.RemoveEntity(targetNote);
                }
            }
        }
        
        return kContinue;
    }
};

}  // namespace ECSEngine

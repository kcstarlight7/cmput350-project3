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
                //std::vector<int> notesToErase;
                for (int i = 0; i < judgeComp.notes.size(); i++) {
                    ChartNote& note =
                        entityManager.template GetComponent<ChartNote>(judgeComp.notes[i]);

                    note.duration--;

                    //if (note.duration < 0) {
                    //    notesToErase.push_back(i);
                    //}                   
                    
                }

                /*
                for (int i : notesToErase) {
                    entityManager.RemoveEntity(judgeComp.notes.at(i));
                    judgeComp.notes.erase(judgeComp.notes.begin() + i);
                }*/ // TODO: delete oob notes

                if (judgeComp.tapped && !judgeComp.keydown) {
                    judgeComp.tapped = false;

                    //judgeComp.hold = false;
                }

                if (judgeComp.tapped && judgeComp.keydown) {
                    if (judgeComp.hold) {
                        entityManager.template GetComponent<ChartNote>(judgeComp.holdTarget)
                            .holdDuration--;
                        if (entityManager.template GetComponent<ChartNote>(judgeComp.holdTarget)
                                .holdDuration < 0) {
                            judgeComp.hold = false;
                            judgeComp.notes.pop_front();
                            entityManager.RemoveEntity(judgeComp.holdTarget);
                            judgeComp.holdTarget = -1;
                        }

                        std::cout << "hold: cool!\n"; // grant current judgement
                    }
                } else if (judgeComp.tapped == false && judgeComp.hold) {
                    judgeComp.hold = false;
                    judgeComp.notes.pop_front();
                    entityManager.RemoveEntity(judgeComp.holdTarget);
                    judgeComp.holdTarget = -1;

                    std::cout << "hold: good\n"; // grant miss
                }
                // do judge keydown

                if (judgeComp.keydown && judgeComp.notes.size() && !judgeComp.tapped) {
                    judgeComp.tapped = true;
                    // calculate judgement
                    EntityID targetNote = judgeComp.notes.front();

                    ChartNote targetNoteComp =
                        entityManager.template GetComponent<ChartNote>(targetNote);

                    // do the thing
                    if (targetNoteComp.duration < 16) {
                        if (targetNoteComp.duration < 12 && targetNoteComp.duration > 3) {
                            std::cout << "cool!\n";
                        } else {
                            std::cout << "good\n";
                        }
                        if (targetNoteComp.hold[targetNoteComp.key] && !judgeComp.hold) {
                            judgeComp.hold = true;
                            judgeComp.holdTarget = targetNote;
                        } else {
                            judgeComp.notes.pop_front();
                            entityManager.RemoveEntity(targetNote); 
                        }
                        std::cout << targetNote << "\n";
                    }


                    

                    // erase note
                    
                }


            }
        }
        
        return kContinue;
    }
};

}  // namespace ECSEngine

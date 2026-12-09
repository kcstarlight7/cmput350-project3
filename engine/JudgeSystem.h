#pragma once

namespace ECSEngine {

/*
    JudgeSystem:
    @brief A system that handles the judgment of notes in a rhythm game. It processes the input from the player and updates the game state accordingly.
*/
template <typename... Components>
class JudgeSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("JudgeSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {

        if (engine->mVarStorage.contains("pause")) {
            if (engine->mVarStorage["pause"] == "true") {
                return kContinue;
            }
        }

        int judgeCool = 0;
        int judgeGood = 0;
        int judgeMiss = 0;

        EntityID scoreEntity;


        auto& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<JudgeComponent>(currentID)) {
                JudgeComponent& judgeComp =
                    entityManager.template GetComponent<JudgeComponent>(currentID);
                scoreEntity = judgeComp.scoreEntityID;
                ScoreComponent& scoreComp =
                    entityManager.template GetComponent<ScoreComponent>(scoreEntity);
                std::vector<int> notesToErase;
                for (int i = 0; i < judgeComp.notes.size(); i++) {
                    ChartNote& note =
                        entityManager.template GetComponent<ChartNote>(judgeComp.notes[i]);

                    note.duration--;
                    note.totalDuration--;

                    if (note.totalDuration < 0 ) {
                        notesToErase.push_back(i);
                    }                   
                    
                }

                for (int i : notesToErase) {
                    entityManager.RemoveEntity(judgeComp.notes.at(i));
                    judgeComp.notes.erase(judgeComp.notes.begin() + i);
                    judgeComp.judgeMiss++;
                    scoreComp.maxCombo = std::max(scoreComp.maxCombo, scoreComp.combo);
                    scoreComp.combo = 0;
                }

                if (judgeComp.tapped && !judgeComp.keydown) {
                    judgeComp.tapped = false;

                    //judgeComp.hold = false;
                }

                if (judgeComp.keydown) {
                    entityManager
                        .template GetComponent<ParticleComponent>(judgeComp.particleEmitter)
                        .emitterDuration = 1;
                }

                if (judgeComp.tapped && judgeComp.keydown) {



                    if (judgeComp.hold) {
                        ChartNote& holdingNote =
                            entityManager.template GetComponent<ChartNote>(judgeComp.holdTarget);
                        holdingNote.holdDuration--;
                        if (holdingNote.holdDuration < 0) {
                            judgeComp.hold = false;
                            judgeComp.notes.pop_front();
                            entityManager.RemoveEntity(judgeComp.holdTarget);
                            entityManager.RemoveEntity(holdingNote.holdTargetDummies[0]);
                            entityManager.RemoveEntity(holdingNote.holdTargetDummies[1]);
                            judgeComp.holdTarget = -1;
                        }
                        if (judgeComp.holdJudgeSleep) {
                            judgeComp.holdJudgeSleep--;
                        } else {
                            judgeComp.judgeCool++;
                            scoreComp.combo++;
                            judgeComp.holdJudgeSleep = 8;
                        }
                    }
                } else if (judgeComp.tapped == false && judgeComp.hold) {
                    ChartNote& holdingNote =
                        entityManager.template GetComponent<ChartNote>(judgeComp.holdTarget);
                    judgeComp.hold = false;
                    judgeComp.notes.pop_front();
                    entityManager.RemoveEntity(judgeComp.holdTarget);
                    entityManager.RemoveEntity(holdingNote.holdTargetDummies[0]);
                    entityManager.RemoveEntity(holdingNote.holdTargetDummies[1]);
                    judgeComp.holdTarget = -1;

                    judgeComp.judgeMiss++;
                    scoreComp.maxCombo = std::max(scoreComp.maxCombo, scoreComp.combo);
                    scoreComp.combo = 0;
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
                            judgeComp.judgeCool++;
                            scoreComp.combo++;
                        } else if (targetNoteComp.duration < 16 && targetNoteComp.duration >= 0) {
                            judgeComp.judgeGood++;
                            scoreComp.combo++;
                        }

                        if (targetNoteComp.hold[targetNoteComp.key] && !judgeComp.hold) {
                            judgeComp.hold = true;
                            judgeComp.holdTarget = targetNote;
                        } else {
                            judgeComp.notes.pop_front();
                            entityManager.RemoveEntity(targetNote); 
                        }
                        //std::cout << targetNote << "\n";
                    }
                    
                    
                }

                judgeCool += judgeComp.judgeCool;
                judgeGood += judgeComp.judgeGood;
                judgeMiss += judgeComp.judgeMiss;

            }
        }

        ScoreComponent& scoreComp =
            entityManager.template GetComponent<ScoreComponent>(scoreEntity);

        scoreComp.score = (float)(judgeCool * 100 + judgeGood * 50 + judgeMiss * 0) /
                          (float)(judgeCool + judgeGood + judgeMiss);

        scoreComp.cools = judgeCool;
        scoreComp.goods = judgeGood;
        scoreComp.misses = judgeMiss;
        scoreComp.maxCombo = std::max(scoreComp.maxCombo, scoreComp.combo);

        engine->GetSongManager().RegisterResult(scoreComp);

        
        return kContinue;
    }
};

}  // namespace ECSEngine

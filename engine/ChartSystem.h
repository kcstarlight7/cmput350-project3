#pragma once

#include <fstream>

namespace ECSEngine {

template <typename... Components>
class ChartSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("ChartSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        /*
        Idea: add ChartComponent to a ChartSpawner object, and ChartSystem will spawn notes relative to the object 
        expect ChartComponent of said spawner to have .data filled out..
        .
        */

        auto& entityManager = engine->GetEntityManager();
        WindowManager& windowManager = engine->GetWindowManager();
        SpriteManager& spriteManager = engine->GetSpriteManager();
        SoundManager& soundManager = engine->GetSoundManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<ChartComponent>(currentID)) {
                std::vector<Point2D> tlNoteSpawnLoc;
                // reading is done in chart.cpp
                ChartComponent& chartComp =
                    entityManager.template GetComponent<ChartComponent>(currentID);

                if (engine->mVarStorage.contains("pause")) {
                    if (engine->mVarStorage["pause"] == "true") {
                        if (soundManager.GetSound(chartComp.songID).getStatus() ==
                            sf::Sound::Status::Playing) {
                            soundManager.GetSound(chartComp.songID).pause();
                        }
                        return kContinue;
                    } else if (engine->mVarStorage["pause"] == "false") {
                        if (soundManager.GetSound(chartComp.songID).getStatus() ==
                            sf::Sound::Status::Paused) {
                            soundManager.GetSound(chartComp.songID).play();
                        }
                    }
                }

                if (chartComp.musicDelay > 0) {
                    chartComp.musicDelay--;
                } else if (chartComp.musicDelay == 0 && soundManager.GetSound(chartComp.songID).getStatus() != sf::Sound::Status::Playing) {
                    soundManager.GetSound(chartComp.songID).play();
                }

                if (chartComp.musicDelay == -1) {
                    chartComp.musicDelay = chartComp.noteDuration - 1;
                }

                if (chartComp.sleepFrame) {
                    chartComp.sleepFrame--;
                    return kContinue;
                }

                if (chartComp.cur == chartComp.data.size()) {
                    return kExit;
                }
                
                LocationComponent& locComp =
                    entityManager.template GetComponent<LocationComponent>(currentID);

                SpriteComponent& spriteComp =
                    entityManager.template GetComponent<SpriteComponent>(currentID);
                
                for (int i = 0; i < 4; i++) {
                    tlNoteSpawnLoc.push_back(Point2D(locComp.loc.x + (spriteComp.bounds.width / 4 * i), locComp.loc.y));
                }
                
                // spawn notes

                ChartNote nextNote = chartComp.data[chartComp.cur];
                Point2D velocity(0.f, 10.f);
                // set sleep frame
                // 60 fps, bpm, division
                chartComp.sleepFrame = (int)((60.f * ((60.f / (nextNote.bpm * nextNote.subdivision)) * 4)));

                // set note expiry timer
                float windowHeight = windowManager.GetWindow()->getSize().y;
                float judgementWindow = 24;


                
                for (int i = 0; i < 4; i++) {
                    if (nextNote.lane[i]) {
                        LocationComponent noteLoc;
                        SpriteComponent noteSprite;
                        MovementComponent noteMovement;

                        float judgeYCoord =
                            entityManager
                                .template GetComponent<LocationComponent>(chartComp.laneEntity[i])
                                .loc.y;

                        noteMovement.velocity =
                            Point2D(0.f, (judgeYCoord - noteLoc.loc.y) / chartComp.noteDuration);

                        nextNote.duration = chartComp.noteDuration + chartComp.judgeFrames / 2;
                        nextNote.key = i;

                        if (nextNote.hold[i]) {
                            noteSprite.textureID =
                                spriteManager.RegisterSolidColorTexture(sf::Color::Magenta);

                            float noteLength = (60.f / (nextNote.bpm * nextNote.holdSubdivision[i]) * 4) * (noteMovement.velocity.y * 60.f) * nextNote.holdLength[i];
                            nextNote.holdDuration =
                                (60.f / (nextNote.bpm * nextNote.holdSubdivision[i]) * 4) *
                                60.f * nextNote.holdLength[i];

                            noteSprite.bounds =
                                Rect(Point2D(0, 0), spriteComp.bounds.width / 4, noteLength);
                        } else {
                            noteSprite.textureID =
                                spriteManager.RegisterSolidColorTexture(sf::Color::Cyan);
                            noteSprite.bounds =
                                Rect(Point2D(0, 0), spriteComp.bounds.width / 4, 10.0f);
                            nextNote.holdDuration = 0;
                        }

                        nextNote.totalDuration = nextNote.duration + nextNote.holdDuration;

                        noteSprite.worldSpace = true;

                        noteLoc.loc = tlNoteSpawnLoc[i];
                        noteLoc.loc.y = -noteSprite.bounds.height;

                        EntityID note = entityManager.CreateEntity("note" + i + '_' + chartComp.cur);
                        entityManager.template AddComponent<LocationComponent>(note, noteLoc);
                        entityManager.template AddComponent<SpriteComponent>(note, noteSprite);
                        entityManager.template AddComponent<MovementComponent>(note, noteMovement);
                        entityManager.template AddComponent<ChartNote>(note, nextNote);

                        engine->GetSpriteManager().ResizeAndGetColorSprite(
                            noteSprite.textureID, Point2D(noteSprite.bounds.width, noteSprite.bounds.height));

                        entityManager.template GetComponent<JudgeComponent>(chartComp.laneEntity[i])
                            .notes.push_back(note);
                    }
                }

                chartComp.cur++;
                return kContinue;
            }
        }

        return kContinue;
    }
};

}  // namespace ECSEngine

#pragma once

#include <fstream>

namespace ECSEngine {

/*
    ChartSystem:
    @brief A system that spawns notes based on the ChartComponent data of a noteSpawner entity. It
   handles the timing of note spawning, music playback, and transitions to the result scene when the
   chart is complete.
*/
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

        EntityManager<Components...>& entityManager = engine->GetEntityManager();
        WindowManager& windowManager = engine->GetWindowManager();
        SpriteManager& spriteManager = engine->GetSpriteManager();
        SoundManager& soundManager = engine->GetSoundManager();
        float factor = windowManager.GetWindowBounds().width / 1920;
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();

            if (entityManager.GetEntityType(currentID) == "noteSpawner") {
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

                if (chartComp.curFrame < chartComp.sleepFrame) {
                    chartComp.curFrame++;
                    return kContinue;
                }

                if (chartComp.cur == chartComp.data.size()) {
                    engine->mVarStorage["kSwitchTarget"] = "ResultScene";
                    soundManager.GetSound(chartComp.songID).stop();
                    return kSysSceneSwitch;
                    //return kExit;
                }
                
                LocationComponent& locComp =
                    entityManager.template GetComponent<LocationComponent>(currentID);

                SpriteComponent& spriteComp =
                    entityManager.template GetComponent<SpriteComponent>(currentID);
                
                for (int i = 0; i < 4; i++) {
                    tlNoteSpawnLoc.push_back(Point2D(locComp.loc.x + (spriteComp.bounds.width / 4 * i), locComp.loc.y));
                }
                
                // spawn notes

                ChartNote& nextNote = chartComp.data[chartComp.cur];
                Point2D velocity(0.f, 10.f);
                // set sleep frame
                // 60 fps, bpm, division
                float xComp = chartComp.curFrame - chartComp.sleepFrame;
                chartComp.curFrame += xComp * 2;

                chartComp.sleepFrame +=
                    (float)((60.f * ((60.f / (nextNote.bpm * nextNote.subdivision) * 4.f))));
                //std::cout << chartComp.sleepFrame << std::endl;

                // set note expiry timer
                float windowHeight = windowManager.GetWindow()->getSize().y;
                float judgementWindow = 24;


                
                for (int i = 0; i < 4; i++) {
                    if (nextNote.lane[i]) {
                        JudgeComponent& judgeComp =
                            entityManager.template GetComponent<JudgeComponent>(
                                chartComp.laneEntity[i]);
                        LocationComponent noteLoc;
                        SpriteComponent noteSprite;
                        MovementComponent noteMovement;

                        noteLoc.loc = tlNoteSpawnLoc[i];

                        float judgeYCoord =
                            entityManager
                                .template GetComponent<LocationComponent>(chartComp.laneEntity[i])
                                .loc.y;

                        noteMovement.velocity =
                            Point2D(0.f, (judgeYCoord - noteLoc.loc.y) / chartComp.noteDuration);

                        nextNote.duration = chartComp.noteDuration + chartComp.judgeFrames / 2;
                        nextNote.key = i;

                        if (nextNote.hold[i]) {
                            //noteSprite.textureID =
                            //    spriteManager.RegisterSolidColorTexture(sf::Color::Magenta);
                            EntityID dummyStart = entityManager.CreateEntity("HoldDummyStart");
                            EntityID dummyEnd = entityManager.CreateEntity("HoldDummyEnd");

                            LocationComponent dummyLocComp1;
                            dummyLocComp1.loc = {noteLoc.loc.x, noteLoc.loc.y};
                            LocationComponent dummyLocComp2;
                            dummyLocComp2.loc = {noteLoc.loc.x, noteLoc.loc.y};

                            SpriteComponent dummySprComp1;
                            dummySprComp1.bounds = {{0, 0}, 0, 0};
                            dummySprComp1.layer = 6;
                            dummySprComp1.worldSpace = false;
                            SpriteComponent dummySprComp2;
                            dummySprComp2.bounds = {{0, 0}, 0, 0};
                            dummySprComp2.layer = 6;
                            dummySprComp2.worldSpace = false;

                            SpriteID dummyStartEndSprite;

                            if (i == 1 || i == 2) {
                                noteSprite.textureID = chartComp.noteSprites[3];

                                dummyStartEndSprite = chartComp.noteSprites[1];
                            } else {
                                noteSprite.textureID = chartComp.noteSprites[2];

                                dummyStartEndSprite = chartComp.noteSprites[0];
                            }

                            //spriteManager.GetSprite(dummyStartEndSprite).setScale({factor, factor});
                            dummySprComp1.textureID = dummyStartEndSprite;
                            dummySprComp2.textureID = dummyStartEndSprite;

                            float noteLength = (60.f / (nextNote.bpm * nextNote.holdSubdivision[i]) * 4) * (noteMovement.velocity.y * 60.f) * nextNote.holdLength[i];
                            nextNote.holdDuration =
                                (60.f / (nextNote.bpm * nextNote.holdSubdivision[i]) * 4) *
                                60.f * nextNote.holdLength[i];
                            

                            noteSprite.bounds =
                                Rect(Point2D(0, 0), spriteComp.bounds.width / 4, noteLength);

                            spriteManager.GetSprite(noteSprite.textureID).setScale({factor, noteLength / 25});

                            noteLoc.loc.x += (15 * factor);

                            dummyLocComp2.loc.y -= noteLength;

                            entityManager.AddComponent(dummyStart, dummySprComp1);
                            entityManager.AddComponent(dummyStart, dummyLocComp1);
                            entityManager.AddComponent(dummyEnd, dummySprComp2);
                            entityManager.AddComponent(dummyEnd, dummyLocComp2);
                            entityManager.AddComponent(dummyStart, noteMovement);
                            entityManager.AddComponent(dummyEnd, noteMovement);

                            nextNote.holdTargetDummies[0] = dummyStart;
                            nextNote.holdTargetDummies[1] = dummyEnd;

                        } else {
                            //noteSprite.textureID =
                            //    spriteManager.RegisterSolidColorTexture(sf::Color::Cyan);
                            if (i == 1 || i == 2) {
                                noteSprite.textureID = chartComp.noteSprites[1];
                            } else {
                                noteSprite.textureID = chartComp.noteSprites[0];
                            }
                            noteSprite.bounds =
                                Rect(Point2D(0, 0), spriteComp.bounds.width / 4, 10.0f);
                            nextNote.holdDuration = 0;
                        }

                        nextNote.totalDuration = nextNote.duration + nextNote.holdDuration;

                        noteLoc.loc.y = -noteSprite.bounds.height;
                        //noteLoc.loc.y += xComp * noteMovement.velocity.y;
                        
                        noteSprite.layer = 5;
                        noteSprite.worldSpace = false;

                        EntityID note = entityManager.CreateEntity("note" + i + '_' + chartComp.cur);
                        entityManager.template AddComponent<LocationComponent>(note, noteLoc);
                        entityManager.template AddComponent<SpriteComponent>(note, noteSprite);
                        entityManager.template AddComponent<MovementComponent>(note, noteMovement);
                        entityManager.template AddComponent<ChartNote>(note, nextNote);

                        //engine->GetSpriteManager().ResizeAndGetColorSprite(
                        //    noteSprite.textureID, Point2D(noteSprite.bounds.width, noteSprite.bounds.height));

                        judgeComp.notes.push_back(note);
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

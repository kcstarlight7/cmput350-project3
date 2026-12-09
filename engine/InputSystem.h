#pragma once

#include "Keyboard.h"
#include "MenuComponent.h"

namespace ECSEngine {

template <typename... Components>
class InputSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("InputSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        auto& entityManager = engine->GetEntityManager();
        for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
            // loops through all entities
            auto currentID = iterator->GetID();
            if (entityManager.template HasComponent<InputComponent>(currentID)) {
                // if entity has input component
                //std::cout << "has input" << "\n";
                InputComponent& inputComp =
                    entityManager.template GetComponent<InputComponent>(currentID);
                if (inputComp.sleepFrame > 0 && !inputComp.keydown.none()) {
                    // progress sleep timer if key is still being held down
                    inputComp.sleepFrame--;
                    return kContinue;
                } else if (inputComp.keydown.none()) {
                    // reset sleep timer to 0 if key is no longer being held
                    inputComp.sleepFrame = 0;
                }
                
                
                // std::cout << inputComp.keydown.any() << "\n";
                if (inputComp.keydown[Key::Up]) {
                    //std::cout << "up" << "\n";
                    if (entityManager.template HasComponent<MenuComponent>(currentID)) {
                        MenuComponent& menuComp = entityManager.template GetComponent<MenuComponent>(currentID);
                        //std::cout << +menuComp.lastSelected << std::endl;

                        if (menuComp.lastSelected == 0) {
                            menuComp.lastSelected = 1;
                        }
                        if (menuComp.lastSelected != 1) {
                            menuComp.lastSelected -= 1;
                        }
                    }
                    
                } 
                
                if (inputComp.keydown[Key::Down]) {
                    //std::cout << "down" << "\n";
                    if (entityManager.template HasComponent<MenuComponent>(currentID)) {
                        MenuComponent& menuComp = entityManager.template GetComponent<MenuComponent>(currentID);
                        //std::cout << +menuComp.lastSelected << std::endl;

                        if (menuComp.lastSelected == 0) {
                            menuComp.lastSelected = menuComp.menuLength;
                        }
                        if (menuComp.lastSelected != menuComp.menuLength) {
                            menuComp.lastSelected += 1;
                        }
                    }
                }

                if (inputComp.keydown[Key::Left]) {
                    if (entityManager.template HasComponent<SongSelectComponent>(currentID)) {
                        SongSelectComponent& songSelect =
                            entityManager.template GetComponent<SongSelectComponent>(currentID);
                        if (songSelect.selected != 0) {
                            songSelect.previousSelected = songSelect.selected;
                            songSelect.selected -= 1;
                        }
                    }
                    if (entityManager.template HasComponent<DifficultyComponent>(currentID)) {
                        DifficultyComponent& diffSelect =
                            entityManager.template GetComponent<DifficultyComponent>(currentID);
                        if (diffSelect.selected > 1) {
                            diffSelect.selected--;
                        } else {
                            diffSelect.selected = 1;
                }
                    }
                }

                if (inputComp.keydown[Key::Right]) {
                    if (entityManager.template HasComponent<SongSelectComponent>(currentID)) {
                        SongSelectComponent& songSelect =
                            entityManager.template GetComponent<SongSelectComponent>(currentID);
                        songSelect.previousSelected = songSelect.selected;
                        songSelect.selected += 1;
                    }
                    if (entityManager.template HasComponent<DifficultyComponent>(currentID)) {
                        DifficultyComponent& diffSelect =
                            entityManager.template GetComponent<DifficultyComponent>(currentID);
                        if (diffSelect.selected == 0) {
                            diffSelect.selected = diffSelect.buttonEntities.size();
                        }
                        if (diffSelect.selected != (diffSelect.buttonEntities.size())) {
                            diffSelect.selected++;
                        }
                    }
                }

                if (inputComp.keydown[Key::Enter]) {
                    if (entityManager.template HasComponent<SongSelectComponent>(currentID)) {
                        SongSelectComponent& songSelect =
                            entityManager.template GetComponent<SongSelectComponent>(currentID);
                        SongID songID = songSelect.selected;
                        engine->GetSongManager().SelectSong(songID);
                        engine->mVarStorage["kAddTarget"] = "DifficultySelect";
                        return kSysSceneAdd;
                    }
                    if (entityManager.template HasComponent<DifficultyComponent>(currentID)) {
                        DifficultyComponent& diffSelect =
                            entityManager.template GetComponent<DifficultyComponent>(currentID);
                        if (diffSelect.selected != 0) {
                            engine->GetSongManager().SelectSong(diffSelect.selected);
                            engine->mVarStorage["kSwitchTarget"] = "Gameplay";
                            return kSysSceneSwitch;
                        }
                    }
                    if (entityManager.template HasComponent<MenuComponent>(currentID)) {
                        MenuComponent& menuComp =
                            entityManager.template GetComponent<MenuComponent>(currentID);
                        if (engine->GetName() == "Menu") {
                            if (menuComp.lastSelected == 1) {
                                engine->mVarStorage["kSwitchTarget"] = "SongSelect";
                                return kSysSceneSwitch;
                            }
                            if (menuComp.lastSelected == 2) {
                                return kExit;
                            }
                        }
                    }
                    if (engine->GetName() == "ResultScene") {
                        //exit back to song select uwu
                        engine->mVarStorage["kSwitchTarget"] = "SongSelect";
                        return kSysSceneSwitch;
                    }
                }

                if (inputComp.keydown[Key::Escape]) {
                    std::string sceneName = engine->GetName();
                    if (sceneName == "SongSelect") {
                        //exit back to main menu
                        engine->mVarStorage["kSwitchTarget"] = "Menu";
                        return kSysSceneSwitch;
                    }
                    if (sceneName == "Menu") {
                        //exit back to main menu
                        return kExit;
                    }
                    if (sceneName == "DifficultySelect") {
                        return kExit;
                    }
                    if (engine->GetName() == "ResultScene") {
                        //exit back to song select
                        engine->mVarStorage["kSwitchTarget"] = "SongSelect";
                        return kSysSceneSwitch;
                    }
                }

                if (entityManager.template HasComponent<JudgeComponent>(currentID)) {
                    JudgeComponent& judgeComp =
                        entityManager.template GetComponent<JudgeComponent>(currentID);

                    if (inputComp.keydown[judgeComp.key]) {
                        judgeComp.keydown = true;
                    } else {
                        judgeComp.keydown = false;
                    }

                    if (inputComp.keydown[Key::Escape]) {
                        engine->mVarStorage["kAddTarget"] = "Pause";
                        engine->mVarStorage["pause"] = "true";
                        return kSysSceneAdd;
                    }
                }

                if (engine->GetName() == "Pause") {
                    if (inputComp.keydown[Key::Enter]) {
                        MenuComponent& menuComp =
                            entityManager.template GetComponent<MenuComponent>(currentID);
                        if (menuComp.lastSelected == 1) {
                            //resume
                            engine->mVarStorage["pause"] = "false";
                            menuComp.lastSelected = 0;
                            return kExit;
                        } else if (menuComp.lastSelected == 2) {
                            //restart
                            engine->mVarStorage["pause"] = "false";
                            engine->mVarStorage["kSwitchTarget"] = "Gameplay";
                            engine->GetSoundManager()
                                .GetSound(engine->GetSongManager().GetSelectedSong().title)
                                .stop();
                            menuComp.lastSelected = 0;
                            return kSysSceneSwitch;
                        } else if (menuComp.lastSelected == 3) {
                            ///exit
                            engine->mVarStorage["pause"] = "false";
                            engine->mVarStorage["kSwitchTarget"] = "SongSelect";
                            engine->GetSoundManager()
                                .GetSound(engine->GetSongManager().GetSelectedSong().title)
                                .stop();
                            menuComp.lastSelected = 0;
                            return kSysSceneSwitch;
                        }
                        
                    }
                }

                if (!inputComp.keydown.none()) {
                    inputComp.sleepFrame = inputComp.delay;
                }
            }
        }
        return kContinue;
    }
};

}  // namespace ECSEngine

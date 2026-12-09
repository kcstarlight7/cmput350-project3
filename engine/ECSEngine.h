#pragma once

//#include "Scene.h"
#include "InputComponent.h"

namespace ECSEngine {

template <typename... Components>
class EngineView {
public:
    virtual std::shared_ptr<SceneView<Components...>> GetScene() = 0;
    virtual std::shared_ptr<SceneView<Components...>> MakeScene(const std::string& name) = 0;
    virtual void AddScene(std::shared_ptr<SceneView<Components...>> scene) = 0;
    virtual void PopScene() = 0;
    virtual void SyncVarStorage(
        std::shared_ptr<SceneView<Components...>>
            scene) = 0;  // Syncs the global variable storage between the engine and the scene.
    virtual void BuildGameplayScene() = 0;  // Dynamically builds the gameplay scene based on the
                                            // current song and chart.
    virtual void BuildResultScene() = 0;    // Dynamically builds the result scene based on the
                                            // player's performance in the gameplay scene.
};

template <typename... Components>
class ECSEngine : public EngineView<Components...> {
public:
    // responsible for the final display call on the window.

    ECSEngine(unsigned int width, unsigned int height, const std::string& name);
    ~ECSEngine();
    void Run();

    std::shared_ptr<SceneView<Components...>> GetScene() override { return mScenes.back(); }

    std::shared_ptr<SceneView<Components...>> MakeScene(const std::string& name) override {
        auto ptr = new ECSScene<Components...>(mWindowManager, mSongManager, mSoundManager);
        ptr->mName = name;
        return std::shared_ptr<ECSScene<Components...>>(ptr);
    }

    void AddScene(std::shared_ptr<SceneView<Components...>> scene) override {
        //mScenes.push_back(scene);
        mSceneStorage.push_back(scene);
    }

    void PopScene() { mScenes.pop_back(); }

    void SyncVarStorage(std::shared_ptr<SceneView<Components...>> scene) override {
        // iterate through varStorage and update mVarStorage
        for (auto& [key, value] : scene->mVarStorage) {
            // if key exists in mVarStorage, update value, else add new key-value pair
            if (mVarStorage.find(key) != mVarStorage.end()) {
                mVarStorage[key] = value;
            } else {
                mVarStorage.emplace(key, value);
            }
        }

        // update the scene's varStorage with the updated mVarStorage
        scene->mVarStorage = mVarStorage;
    }

    void BuildGameplayScene() override { 
        RemoveScene("Gameplay");
        auto gameplayScene = MakeScene("Gameplay");
        chartScene(*gameplayScene);
        AddScene(gameplayScene);
    }

    void BuildResultScene() override { 
        RemoveScene("ResultScene");
        auto resultScene = MakeScene("ResultScene");
        resultScreen(*resultScene);
        AddScene(resultScene);
    }

    void RemoveScene(std::string sceneName) {
        auto inStorage = std::find_if(
            mSceneStorage.begin(), mSceneStorage.end(),
            [&sceneName](const std::shared_ptr<SceneView<Components...>>& scene) {
                return scene->GetName() == sceneName;
            });
        if (inStorage != mSceneStorage.end()) {
            mSceneStorage.erase(inStorage);
        }
        auto inScenes = std::find_if(
            mScenes.begin(), mScenes.end(),
            [&sceneName](const std::shared_ptr<SceneView<Components...>>& scene) {
                return scene->GetName() == sceneName;
            });
        if (inScenes != mScenes.end()) {
            mScenes.erase(inScenes);
        }
    }
    

private: 
    bool ProcessEvents(SceneView<Components...>& scene);
    void ClearInputs(SceneView<Components...>& scene);
    std::vector<std::shared_ptr<SceneView<Components...>>> mScenes;
    std::vector<std::shared_ptr<SceneView<Components...>>> mSceneStorage;
    WindowManager mWindowManager;
    SongManager mSongManager;
    SoundManager mSoundManager;

    std::unordered_map<std::string, std::string> mVarStorage;
};

template <typename... Components>
ECSEngine<Components...>::ECSEngine(unsigned int width, unsigned int height,
                                    const std::string& name)
    : mWindowManager(width, height, name) {}

template <typename... Components>
ECSEngine<Components...>::~ECSEngine() {}

template <typename... Components>
void ECSEngine<Components...>::Run() {
    // pop a scene from storage and add it to mScenes
    mScenes.push_back(mSceneStorage.back());
    while (true) {
        if (mScenes.empty()) {
            return;
        }
        mWindowManager.GetWindow()->clear();

        for (int i = 0; i < mScenes.size(); i++) {
            auto scene = mScenes[i];
            //ClearInputs(*scene);  // clear inputs before processing events
            //if (i == mScenes.size() - 1 && !ProcessEvents(*scene)) {
            //    return;
            //}

            if (i == mScenes.size() - 1) {
                if (!ProcessEvents(*scene)) {
                    return;
                }
            } else {
                ClearInputs(*scene);
            }
            scene->mVarStorage = mVarStorage;  // sync var storage before running the scene
            tSceneReturn status = scene->DoOneFrame(this);
            SyncVarStorage(scene);
            if (status == kSceneContinue) {
                continue;
            } else if (status == kSceneDone) {
                // remove scene at index i from mScenes
                mScenes.erase(mScenes.begin() + i);
            } else if (status == kSceneSwitch) {
                // Switch to a different scene
                if (mVarStorage.contains("kSwitchTarget")) {
                    //std::cout << "pt1" << "\n";
                    std::string targetSceneName = mVarStorage["kSwitchTarget"];
                    //std::cout << targetSceneName << "\n";
                    // add scene with name targetSceneName to mScenes from mSceneStorage
                    auto it = std::find_if(
                        mSceneStorage.begin(), mSceneStorage.end(),
                        [&targetSceneName](const std::shared_ptr<SceneView<Components...>>& scene) {
                            return scene->GetName() == targetSceneName;
                        });
                    if (it != mSceneStorage.end()) {
                        //std::cout << "pt2" << "\n";
                        mScenes.clear();  // clear all scenes from mScenes
                        mScenes.push_back(*it);
                        ClearInputs(*mScenes.back());
                    }
                }

                // remove kSwitchTarget from mVarStorage
                mVarStorage.erase("kSwitchTarget");
            } else if (status == kSceneAdd) {
                // Add a new scene from mSceneStorage to mScenes with kAddTarget
                if (mVarStorage.contains("kAddTarget")) {
                    std::string targetSceneName = mVarStorage["kAddTarget"];
                    // add scene with name targetSceneName to mScenes from mSceneStorage
                    auto it = std::find_if(
                        mSceneStorage.begin(), mSceneStorage.end(),
                        [&targetSceneName](const std::shared_ptr<SceneView<Components...>>& scene) {
                            return scene->GetName() == targetSceneName;
                        });
                    if (it != mSceneStorage.end()) {
                        mScenes.push_back(*it);
                        ClearInputs(*mScenes.back());
                    }
                }

                // remove kAddTarget from mVarStorage
                mVarStorage.erase("kAddTarget");
            }
        }
        /*
        // continually runs the top scene When all scenes are complete, it returns.
        std::shared_ptr<SceneView<Components...>> scene = GetScene();
        if (!scene) {
            return;
        }
        if (!ProcessEvents(*scene)) {
            return;
        }
        tSceneReturn status = scene->DoOneFrame(this);
        */
        //SyncVarStorage(&scene->mVarStorage);
        mWindowManager.GetWindow()->display();
    }
}

template <typename... Components>
void ECSEngine<Components...>::ClearInputs(SceneView<Components...>& scene) {
    auto& entityManager = scene.GetEntityManager();
    for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
        // loops through all entities
        auto currentID = iterator->GetID();
        if (entityManager.template HasComponent<InputComponent>(currentID)) {
            InputComponent& inpComp =
                entityManager.template GetComponent<InputComponent>(currentID);
            inpComp.lastKeydown.reset();
            inpComp.keydown.reset();
        }
    }
}

template <typename... Components>
bool ECSEngine<Components...>::ProcessEvents(SceneView<Components...>& scene) {
    // process events from sfml and updating input component

    std::bitset<sf::Keyboard::ScancodeCount> keydowns{};
    std::bitset<sf::Keyboard::ScancodeCount> keyups{};

    while (const std::optional event = mWindowManager.GetWindow()->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            return false;
            mWindowManager.GetWindow()->close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            keydowns.set((int)keyPressed->scancode);
        }

        if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
            keyups.set((int)keyReleased->scancode);
        }
    }

    auto& entityManager = scene.GetEntityManager();
    for (auto iterator = entityManager.cbegin(); iterator != entityManager.cend(); ++iterator) {
        // loops through all entities
        auto currentID = iterator->GetID();
        if (entityManager.template HasComponent<InputComponent>(currentID)) {
            InputComponent& inpComp =
                entityManager.template GetComponent<InputComponent>(currentID);

            inpComp.lastKeydown = inpComp.keydown;
            inpComp.keydown |= keydowns;
            for (unsigned int i = 0; i < sf::Keyboard::ScancodeCount; i++) {
                if (inpComp.keydown.test(i) == keyups.test(i)) {
                    inpComp.keydown.reset(i);
                }
            }
        }
    }

    return true;
}

}  // namespace ECSEngine
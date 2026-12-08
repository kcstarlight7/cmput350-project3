#pragma once


namespace ECSEngine {

enum tSceneReturn {
    kSceneContinue, kSceneDone, kSceneSwitch, kSceneAdd
};

template <typename... Components>
class SceneView {
public:
    virtual EntityManager<Components...>& GetEntityManager() = 0;
    virtual WindowManager& GetWindowManager() = 0;
    virtual SystemManager<Components...>& GetSystemManager() = 0;
    virtual SpriteManager& GetSpriteManager() = 0;
    virtual SoundManager& GetSoundManager() = 0;
    virtual ShaderManager& GetShaderManager() = 0;
    virtual SongManager& GetSongManager() = 0;
    virtual std::string GetName() const = 0;
    virtual tSceneReturn DoOneFrame(EngineView<Components...>* engine) = 0;
    std::unordered_map<std::string, std::string> mVarStorage;
};


template <typename... Components>
class ECSScene : public SceneView<Components...> {
public:
    EntityManager<Components...>& GetEntityManager() override { return mEntityManager; }
    WindowManager& GetWindowManager() override { return mWindowManager; }
    SpriteManager& GetSpriteManager() override { return mSpriteManager; }
    SoundManager& GetSoundManager() override { return mSoundManager; }
    ShaderManager& GetShaderManager() override { return mShaderManager; }
    SongManager& GetSongManager() override { return mSongManager; }
    SystemManager<Components...>& GetSystemManager() override { return mSystemManager; }
    std::string GetName() const override { return mName; }
    [[nodiscard]] tSceneReturn DoOneFrame(EngineView<Components...>* engine) override {
        tSystemReturn ret = mSystemManager.Run(engine, this);
        
        if (ret == tSystemReturn::kContinue) {
            return tSceneReturn::kSceneContinue;
        }
        if (ret == tSystemReturn::kExit) {
           return tSceneReturn::kSceneDone;
        }
        if (ret == tSystemReturn::kSysSceneAdd) {
            return tSceneReturn::kSceneAdd;
        }
        if (ret == tSystemReturn::kSysSceneSwitch) {
            return tSceneReturn::kSceneSwitch;
        }
    }

    std::unordered_map<std::string, std::string>
        mVarStorage;  // updated by ecsengine to sync variables between scenes

private:
    template <typename... ECSComponents>
    friend class ECSEngine;
    ECSScene(WindowManager& windowManager, SongManager& songManager, SoundManager& soundManager)
        : mWindowManager(windowManager), mSongManager(songManager), mSoundManager(soundManager) {}
    EntityManager<Components...> mEntityManager;
    SystemManager<Components...> mSystemManager;

    WindowManager& mWindowManager;
    SpriteManager mSpriteManager;
    SoundManager& mSoundManager;
    ShaderManager mShaderManager;
    SongManager& mSongManager;
    std::string mName;
    
};

}  // namespace ECSEngine
#pragma once

#include <vector>
//#include "Scene.h"

namespace ECSEngine {

enum tSystemReturn { kContinue, kExit, kPause, kSysSceneAdd, kSysSceneSwitch};

template <typename... Components>
class EngineView;

template <typename... Components>
class SceneView;

template <typename... Components>
class System {
public:
    virtual ~System() = default;
    virtual tSystemReturn Run(SceneView<Components...>* scene) = 0;
    virtual const std::string& GetName() const = 0;
};

template <typename... Components>
class SystemManager {
public:
    tSystemReturn Run(EngineView<Components...>* engine, SceneView<Components...>* scene) {
        for (auto& system : mSystems) {
            tSystemReturn ret = system->Run(scene);
            if (ret != kContinue)  // system wants to exit
            {
                if ((ret == kSysSceneSwitch) &&
                    (scene->mVarStorage["kSwitchTarget"] == "Gameplay")) {
                    engine->BuildGameplayScene();
                }
                if ((ret == kSysSceneSwitch) &&
                    (scene->mVarStorage["kSwitchTarget"] == "ResultScene")) {
                    engine->BuildResultScene();
                }
                //std::cout << system->GetName() << " requested exit from system manager\n";
                return ret;
            }
        }
        return kContinue;
    }
    void AddSystem(std::unique_ptr<System<Components...>>&& system) {
        mSystems.push_back(std::move(system));
    }
    void ClearSystems() { mSystems.clear(); }

private:
    std::vector<std::unique_ptr<System<Components...>>> mSystems;
};

}  // namespace ECSEngine
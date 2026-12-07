#include <fstream>

std::string gResourcePath = "../../assets/";

#include "WindowManager.h"
#include "SystemManager.h" 
#include "EntityManager.h"
#include "SpriteManager.h"
#include "SoundManager.h"
#include "ShaderManager.h"
#include "SongManager.h"
#include "Scene.h"

#include "CollisionComponent.h"
#include "InputComponent.h"
#include "LocationComponent.h"
#include "ScoreComponent.h"
#include "SpawnComponent.h"
#include "SpriteComponent.h"
#include "MenuComponent.h"
#include "ChartComponent.h"
#include "JudgeComponent.h"
#include "PlanetComponent.h"
#include "SongSelectComponent.h"
#include "TextComponent.h"
#include "DifficultyComponent.h"

#include "CameraSystem.h"
#include "CollisionLateSystem.h"
#include "CollisionSystem.h"
#include "GravitySystem.h"
#include "InputSystem.h"
#include "MathUtil.h"
#include "MovementSystem.h"
#include "ScoreSystem.h"
#include "SpawnSystem.h"
#include "SpriteSystem.h"
#include "MainMenuSystem.h"
#include "ChartSystem.h"
#include "JudgeSystem.h"
#include "TextSystem.h"
#include "DifficultySystem.h"

#define COMPONENTS                                                                             \
    ECSEngine::LocationComponent, ECSEngine::MovementComponent, ECSEngine::CollisionComponent, \
        ECSEngine::SpriteComponent, ECSEngine::SpawnComponent, ECSEngine::CameraComponent,     \
        ECSEngine::CameraFollower, ECSEngine::InputComponent, ECSEngine::GravityComponent,     \
        ECSEngine::CameraShake, ECSEngine::ScoreComponent, ECSEngine::CharacterComponent,      \
        ECSEngine::MenuComponent, ECSEngine::ChartComponent, ECSEngine::ChartNote,             \
        ECSEngine::JudgeComponent, ECSEngine::PlanetComponent, ECSEngine::SongSelectComponent,  \
        ECSEngine::TextComponent, ECSEngine::DifficultyComponent

#include "SongSelectSystem.h"
#include "gameplay-ui.cpp"
#include "PlanetSystem.h"
#include "stars.cpp"
#include "gameplay-background.cpp"
#include "BackgroundSystem.h"
#include "chart.cpp"
#include "menu.cpp"
#include "pause.cpp"
#include "difficulty-select.cpp"
#include "song-select.cpp"
#include "result.cpp"

#include "ECSEngine.h"
using Engine = ECSEngine::ECSEngine<COMPONENTS>;

int main(int argc, char* argv[]) {
    if (argc >= 3 && argv[1] == std::string("-path")) {
        gResourcePath = argv[2];
    }
    std::cout << "Usage: " << argv[0] << " [-path resource_path]\n";
    std::cout << "Using resource path: " << gResourcePath << "\n";

    // Engine test code
    //Engine engine(1024, 768, "Test Engine");
    std::shared_ptr<Engine> engine = std::make_shared<Engine>(1024, 576, "Test Engine");
    
    //startMenu(engine);
    //pauseScreen(engine);
    //chartScene(*engine, gResourcePath + "charts/test/chart.txt");
    
    auto pauseScene = engine->MakeScene("Pause");
    pauseScreen(*pauseScene);
    engine->AddScene(pauseScene);
    
    auto diffSelectScene = engine->MakeScene("DifficultySelect");
    difficultySelect(*diffSelectScene);
    engine->AddScene(diffSelectScene);
    
    auto songSelectScene = engine->MakeScene("SongSelect");
    songSelect(*songSelectScene);
    engine->AddScene(songSelectScene);

    //auto gameplayScene = engine->MakeScene("Gameplay");
    //chartScene(*gameplayScene);
    //engine->AddScene(gameplayScene);
    
    auto menuScene = engine->MakeScene("Menu");
    startMenu(*menuScene);
    engine->AddScene(menuScene);
    
    //difficultySelect(*scene);

    engine->Run();
    return 0;
}

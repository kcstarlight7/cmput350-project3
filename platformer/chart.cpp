#include <fstream>

/*
    Reads chart from file and generate chart data in the scene. Also registers note textures and
   song.
*/
void chartScene(ECSEngine::SceneView<COMPONENTS>& scene) {
    float factor = scene.GetWindowManager().GetWindowBounds().width / 1920;
    //std::shared_ptr<ECSEngine::SceneView<COMPONENTS>> scene = engine.MakeScene();
    AddGameplayBackground(scene);
    ECSEngine::EntityID scoreEntity = RenderGameUI(scene);
    ECSEngine::ChartComponent chartComp;

    //registering notes
    ECSEngine::SpriteID note1 = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "gameplay-ui.png", ECSEngine::Rect({1, 186}, 153, 23));
    chartComp.noteSprites.push_back(note1);
    scene.GetSpriteManager().GetSprite(note1).setScale({factor, factor});
    ECSEngine::SpriteID note2 = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "gameplay-ui.png", ECSEngine::Rect({156, 186}, 153, 23));
    chartComp.noteSprites.push_back(note2);
    scene.GetSpriteManager().GetSprite(note2).setScale({factor, factor});
    
    chartComp.noteSprites.push_back(scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "gameplay-ui.png", ECSEngine::Rect({126, 210}, 123, 25)));
    chartComp.noteSprites.push_back(scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "gameplay-ui.png", ECSEngine::Rect({1, 210}, 123, 25)));
    
    std::vector<std::filesystem::path> chartFolders;
    std::string token;
    /*
    for (const auto& entry : std::filesystem::directory_iterator(resourcePath + "charts")) {
        chartFolders.push_back(entry.path());
    }
    */

    // load track
    
    //scene.GetSoundManager().RegisterSound(chartPath + "track.mp3", chartPath);
    ECSEngine::Song selected = scene.GetSongManager().GetSelectedSong();
    scene.GetSoundManager().RegisterSound(selected.songFile.string(), selected.title);

    chartComp.songID = selected.title;

    uint8_t selectedDiff = scene.GetSongManager().GetSelectedDifficulty();

    //std::ifstream chartFile(chartPath + "chart.txt");
    std::ifstream chartFile(selected.chartFiles.find(selectedDiff)->second);
    double bpm = 0;
    double bpmDivision = 0;
    while (getline(chartFile, token, ',')) {
        token.erase(remove_if(token.begin(), token.end(), isspace), token.end());

        //std::cout << token << '\n';

        int tokenPos = 0;

        std::vector<bool> lane(4, false);
        std::vector<bool> hold(4, false);
        std::vector<double> holdDivision(4, 0);
        std::vector<double> holdLength(4, 0);

        if (token[tokenPos] == 'd') {
            tokenPos++;
            tokenPos++;
            std::string sNum = "";
            for (int pos = tokenPos; token[pos] != '|'; pos++) {
                sNum += token[pos];
                tokenPos++;
            }

            chartComp.sleepFrame = std::stof(sNum) * 60.0f;

            tokenPos++;
        }

        if (token[tokenPos] == '(') {
            tokenPos++;
            std::string sNum = "";
            for (int bracketPos = tokenPos; token[bracketPos] != ')'; bracketPos++) {
                sNum += token[bracketPos];
                tokenPos++;
            }
            tokenPos++;

            bpm = std::stod(sNum);
        }

        if (token[tokenPos] == '{') {
            tokenPos++;
            std::string sNum = "";
            for (int bracketPos = tokenPos; token[bracketPos] != '}'; bracketPos++) {
                sNum += token[bracketPos];
                tokenPos++;
            }
            tokenPos++;

            bpmDivision = std::stod(sNum);
        }

        // read lane
        while (token[tokenPos] >= '0' && token[tokenPos] <= '4') {
            int curLaneIndex = token[tokenPos] - '0' - 1;
            lane[curLaneIndex] = true;
            tokenPos++;

            if (token[tokenPos] == 'h') {
                hold[curLaneIndex] = true;
                tokenPos += 2;

                std::string sNum = "";
                for (int bracketPos = tokenPos; token[bracketPos] != ':'; bracketPos++) {
                    sNum += token[bracketPos];
                    tokenPos++;
                }

                tokenPos++;
                holdDivision[curLaneIndex] = std::stod(sNum);

                sNum = "";
                for (int bracketPos = tokenPos; token[bracketPos] != ']'; bracketPos++) {
                    sNum += token[bracketPos];
                    tokenPos++;
                }

                holdLength[curLaneIndex] = std::stod(sNum);
                tokenPos++;
            }

            if (token[tokenPos] == '/') {
                tokenPos++;
            }
        }

        

        ECSEngine::ChartNote note;
        note.bpm = bpm;
        note.subdivision = bpmDivision;
        note.lane = lane;
        note.hold = hold;
        note.holdLength = holdLength;
        note.holdSubdivision = holdDivision;

        chartComp.data.push_back(note);
    }
    // deprecated
    //chartComp.noteTexID = scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color::Cyan);

    sf::Vector2f windowSize(scene.GetWindowManager().GetWindowBounds().width,
                            scene.GetWindowManager().GetWindowBounds().height);

    //playfield
    ECSEngine::EntityID playfield = scene.GetEntityManager().CreateEntity("Playfield");
    ECSEngine::SpriteID playfieldSprite =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "playfield.png");
    scene.GetSpriteManager()
        .GetSprite(playfieldSprite)
        .setScale({windowSize.x / 1920, windowSize.x / 1920});
    ECSEngine::SpriteComponent playfieldSprComp;
    playfieldSprComp.bounds = {{0, 0}, 0, 0};
    playfieldSprComp.layer = 4;
    playfieldSprComp.textureID = playfieldSprite;
    playfieldSprComp.worldSpace = false;
    ECSEngine::LocationComponent fieldLocComp;
    fieldLocComp.loc = {646.f * (windowSize.x / 1920.f), 0.f};
    scene.GetEntityManager().AddComponent(playfield, playfieldSprComp);
    scene.GetEntityManager().AddComponent(playfield, fieldLocComp);

    // spawner creation
    
    float judgeLineWidth = windowSize.x * 0.33;

    
    ECSEngine::EntityID noteSpawner = scene.GetEntityManager().CreateEntity("noteSpawner");

    ECSEngine::LocationComponent noteSpawnerLoc;
    noteSpawnerLoc.loc = ECSEngine::Point2D((windowSize.x / 2) - (judgeLineWidth / 2), 0.f);

    ECSEngine::SpriteComponent noteSpawnerSprite;
    noteSpawnerSprite.worldSpace = true;
    noteSpawnerSprite.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), judgeLineWidth, 20.f);
    noteSpawnerSprite.textureID =
        scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color::Transparent);
    scene.GetSpriteManager().ResizeAndGetColorSprite(noteSpawnerSprite.textureID,
                                                      ECSEngine::Point2D(judgeLineWidth, 20.f));

    ECSEngine::SpriteComponent judgeLineSprite;
    judgeLineSprite.worldSpace = true;
    judgeLineSprite.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), judgeLineWidth / 4, 5.f);
    judgeLineSprite.textureID =
        scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color::Yellow);
    scene.GetSpriteManager().ResizeAndGetColorSprite(judgeLineSprite.textureID,
                                                      ECSEngine::Point2D(judgeLineWidth / 4, 5.f));

    ECSEngine::CollisionComponent judgeLineCollision;
    judgeLineCollision.collisionBox =
        ECSEngine::Rect(ECSEngine::Point2D(0, 0), judgeLineWidth / 4 - 10, 5.f);

    ECSEngine::EntityID judgeLine1 = scene.GetEntityManager().CreateEntity("judgeLine1");
    ECSEngine::LocationComponent judgeLine1Loc;

    judgeLine1Loc.loc =
        ECSEngine::Point2D((windowSize.x / 2) - (judgeLineWidth / 2), windowSize.y * 0.8f);

    ECSEngine::JudgeComponent judgeLine1Comp;
    judgeLine1Comp.key = ECSEngine::Key::D;
    judgeLine1Comp.scoreEntityID = scoreEntity;

    ECSEngine::InputComponent judgeLine1Input(judgeLine1);

    ECSEngine::EntityID particleEmitter1 =
        scene.GetEntityManager().CreateEntity("particleEmitter1");

    ECSEngine::ParticleComponent particleComp1(3.f, 30, 15, -3.14f / 2, 0.5, 1, 2, 0, sf::Color::Cyan);
    ECSEngine::LocationComponent particleEmitterLoc1;
    particleEmitterLoc1.loc = judgeLine1Loc.loc + ECSEngine::Point2D(judgeLineWidth / 8.f, 0.f);

    scene.GetEntityManager().AddComponent(particleEmitter1, particleComp1);
    scene.GetEntityManager().AddComponent(particleEmitter1, particleEmitterLoc1);
    judgeLine1Comp.particleEmitter = particleEmitter1;

    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(judgeLine1, judgeLine1Input);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(judgeLine1,
                                                                         judgeLine1Loc);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(judgeLine1, judgeLineSprite);
    scene.GetEntityManager().AddComponent<ECSEngine::CollisionComponent>(judgeLine1, judgeLineCollision);
    scene.GetEntityManager().AddComponent<ECSEngine::JudgeComponent>(judgeLine1,
                                                                          judgeLine1Comp);

    ECSEngine::EntityID judgeLine2 = scene.GetEntityManager().CreateEntity("judgeLine2");
    ECSEngine::LocationComponent judgeLine2Loc;

    judgeLine2Loc.loc =
        ECSEngine::Point2D((windowSize.x / 2) - (judgeLineWidth / 2) + (judgeLineWidth / 4), windowSize.y * 0.8f);

    ECSEngine::JudgeComponent judgeLine2Comp;
    judgeLine2Comp.key = ECSEngine::Key::F;
    judgeLine2Comp.scoreEntityID = scoreEntity;

    ECSEngine::InputComponent judgeLine2Input(judgeLine2);

    ECSEngine::EntityID particleEmitter2 =
        scene.GetEntityManager().CreateEntity("particleEmitter2");

    ECSEngine::ParticleComponent particleComp2(3.f, 30, 15, -3.14f / 2, 0.5, 1, 2, 0,
                                               sf::Color::Cyan);
    ECSEngine::LocationComponent particleEmitterLoc2;
    particleEmitterLoc2.loc = judgeLine2Loc.loc + ECSEngine::Point2D(judgeLineWidth / 8.f, 0.f);

    scene.GetEntityManager().AddComponent(particleEmitter2, particleComp2);
    scene.GetEntityManager().AddComponent(particleEmitter2, particleEmitterLoc2);
    judgeLine2Comp.particleEmitter = particleEmitter2;

    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(judgeLine2, judgeLine2Input);

    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(judgeLine2, judgeLine2Loc);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(judgeLine2, judgeLineSprite);
    scene.GetEntityManager().AddComponent<ECSEngine::CollisionComponent>(judgeLine2,
                                                                          judgeLineCollision);
    scene.GetEntityManager().AddComponent<ECSEngine::JudgeComponent>(judgeLine2, judgeLine2Comp);

    ECSEngine::EntityID judgeLine3 = scene.GetEntityManager().CreateEntity("judgeLine3");
    ECSEngine::LocationComponent judgeLine3Loc;

    judgeLine3Loc.loc =
        ECSEngine::Point2D((windowSize.x / 2) - (judgeLineWidth / 2) + (judgeLineWidth / 4) * 2, windowSize.y * 0.8f);

    ECSEngine::JudgeComponent judgeLine3Comp;
    judgeLine3Comp.key = ECSEngine::Key::J;
    judgeLine3Comp.scoreEntityID = scoreEntity;

    ECSEngine::InputComponent judgeLine3Input(judgeLine3);

    ECSEngine::EntityID particleEmitter3 =
        scene.GetEntityManager().CreateEntity("particleEmitter3");

    ECSEngine::ParticleComponent particleComp3(3.f, 30, 15, -3.14f / 2, 0.5, 1, 2, 0,
                                               sf::Color::Cyan);
    ECSEngine::LocationComponent particleEmitterLoc3;
    particleEmitterLoc3.loc = judgeLine3Loc.loc + ECSEngine::Point2D(judgeLineWidth / 8.f, 0.f);

    scene.GetEntityManager().AddComponent(particleEmitter3, particleComp3);
    scene.GetEntityManager().AddComponent(particleEmitter3, particleEmitterLoc3);
    judgeLine3Comp.particleEmitter = particleEmitter3;

    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(judgeLine3, judgeLine3Input);
    
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(judgeLine3, judgeLine3Loc);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(judgeLine3, judgeLineSprite);
    scene.GetEntityManager().AddComponent<ECSEngine::CollisionComponent>(judgeLine3,
                                                                          judgeLineCollision);
    scene.GetEntityManager().AddComponent<ECSEngine::JudgeComponent>(judgeLine3, judgeLine3Comp);

    ECSEngine::EntityID judgeLine4 = scene.GetEntityManager().CreateEntity("judgeLine4");
    ECSEngine::LocationComponent judgeLine4Loc;

    judgeLine4Loc.loc =
        ECSEngine::Point2D((windowSize.x / 2) - (judgeLineWidth / 2) + (judgeLineWidth / 4) * 3, windowSize.y * 0.8f);

    ECSEngine::JudgeComponent judgeLine4Comp;
    judgeLine4Comp.key = ECSEngine::Key::K;
    judgeLine4Comp.scoreEntityID = scoreEntity;

    ECSEngine::InputComponent judgeLine4Input(judgeLine4);

    ECSEngine::EntityID particleEmitter4 =
        scene.GetEntityManager().CreateEntity("particleEmitter4");

    ECSEngine::ParticleComponent particleComp4(3.f, 30, 15, -3.14f / 2, 0.5, 1, 2, 0,
                                               sf::Color::Cyan);
    ECSEngine::LocationComponent particleEmitterLoc4;
    particleEmitterLoc4.loc = judgeLine4Loc.loc + ECSEngine::Point2D(judgeLineWidth / 8.f, 0.f);

    scene.GetEntityManager().AddComponent(particleEmitter4, particleComp4);
    scene.GetEntityManager().AddComponent(particleEmitter4, particleEmitterLoc4);
    judgeLine4Comp.particleEmitter = particleEmitter4;

    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(judgeLine4, judgeLine4Input);

    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(judgeLine4, judgeLine4Loc);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(judgeLine4, judgeLineSprite);
    scene.GetEntityManager().AddComponent<ECSEngine::CollisionComponent>(judgeLine4,
                                                                          judgeLineCollision);
    scene.GetEntityManager().AddComponent<ECSEngine::JudgeComponent>(judgeLine4, judgeLine4Comp);

    // add 4 lanes to chartComp
    chartComp.laneEntity.push_back(judgeLine1);
    chartComp.laneEntity.push_back(judgeLine2);
    chartComp.laneEntity.push_back(judgeLine3);
    chartComp.laneEntity.push_back(judgeLine4);


    scene.GetEntityManager().AddComponent<ECSEngine::ChartComponent>(noteSpawner, chartComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(noteSpawner,
                                                                         noteSpawnerLoc);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(noteSpawner,
                                                                       noteSpawnerSprite);

    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::ChartSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::MovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::InputSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::JudgeSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::ParticleSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::BackgroundMovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::PlanetSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::ScoreSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::TextSystem<COMPONENTS>>());
}
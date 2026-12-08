/*
    Creates the difficulty selection screen with three buttons for Easy, Normal, and Hard
   difficulties.
*/
void difficultySelect(ECSEngine::SceneView<COMPONENTS>& scene) {
    //std::shared_ptr<ECSEngine::SceneView<COMPONENTS>> scene = engine.MakeScene();
    float factor = scene.GetWindowManager().GetWindowBounds().width / 1920;
    ECSEngine::DifficultyComponent diffSelect;
    
    ECSEngine::EntityID easyEntity = scene.GetEntityManager().CreateEntity("DifficultyEasy");
    ECSEngine::EntityID normalEntity = scene.GetEntityManager().CreateEntity("DifficultyNormal");
    ECSEngine::EntityID hardEntity = scene.GetEntityManager().CreateEntity("DifficultyHard");
    diffSelect.buttonEntities.push_back(easyEntity);
    diffSelect.buttonEntities.push_back(normalEntity);
    diffSelect.buttonEntities.push_back(hardEntity);

    ECSEngine::EntityID easyTextEntity = scene.GetEntityManager().CreateEntity("EasyText");
    ECSEngine::EntityID normalTextEntity = scene.GetEntityManager().CreateEntity("NormalText");
    ECSEngine::EntityID hardTextEntity = scene.GetEntityManager().CreateEntity("HardText");
    diffSelect.textEntities.push_back(easyTextEntity);
    diffSelect.textEntities.push_back(normalTextEntity);
    diffSelect.textEntities.push_back(hardTextEntity);

    ECSEngine::SpriteID easyDiff =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "difficulty-tab.png", ECSEngine::Rect({0,0}, 346, 81));
    ECSEngine::SpriteID normalDiff = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "difficulty-tab.png", ECSEngine::Rect({356, 0}, 346, 81));
    ECSEngine::SpriteID hardDiff = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "difficulty-tab.png", ECSEngine::Rect({709, 0}, 346, 81));
    scene.GetSpriteManager().GetSprite(easyDiff).setScale({factor, factor});
    scene.GetSpriteManager().GetSprite(normalDiff).setScale({factor, factor});
    scene.GetSpriteManager().GetSprite(hardDiff).setScale({factor, factor});
    diffSelect.buttonSprites.push_back(easyDiff);
    diffSelect.buttonSprites.push_back(normalDiff);
    diffSelect.buttonSprites.push_back(hardDiff);
    diffSelect.selectedBase =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "difficulty-tab-selected.png");

    
    ECSEngine::SpriteComponent easySpriteComp;
    easySpriteComp.textureID = easyDiff;
    easySpriteComp.bounds = {{0, 0}, 0, 0};
    easySpriteComp.layer = 3;
    easySpriteComp.worldSpace = 0;
    ECSEngine::SpriteComponent normalSpriteComp;
    normalSpriteComp.textureID = normalDiff;
    normalSpriteComp.bounds = {{0, 0}, 0, 0};
    normalSpriteComp.layer = 3;
    normalSpriteComp.worldSpace = 0;
    ECSEngine::SpriteComponent hardSpriteComp;
    hardSpriteComp.textureID = hardDiff;
    hardSpriteComp.bounds = {{0, 0}, 0, 0};
    hardSpriteComp.layer = 3;
    hardSpriteComp.worldSpace = 0;
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(easyEntity, easySpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(normalEntity, normalSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(hardEntity, hardSpriteComp);

    ECSEngine::LocationComponent easySpriteLoc;
    easySpriteLoc.loc = {435 * factor, 999 * factor};
    ECSEngine::LocationComponent normalSpriteLoc;
    normalSpriteLoc.loc = {790 * factor, 999 * factor};
    ECSEngine::LocationComponent hardSpriteLoc;
    hardSpriteLoc.loc = {1143 * factor, 999 * factor};
    diffSelect.topLefts[0] = {435 * factor, 999 * factor};
    diffSelect.topLefts[1] = {790 * factor, 999 * factor};
    diffSelect.topLefts[2] = {1143 * factor, 999 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(easyEntity, easySpriteLoc);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(normalEntity, normalSpriteLoc);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(hardEntity, hardSpriteLoc);

    ECSEngine::SpriteID easyTextSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "difficulty-text.png", ECSEngine::Rect({0, 0}, 147, 45));
    ECSEngine::SpriteID normalTextSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "difficulty-text.png", ECSEngine::Rect({0, 45}, 241, 45));
    ECSEngine::SpriteID hardTextSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "difficulty-text.png", ECSEngine::Rect({0, 90}, 155, 45));
    scene.GetSpriteManager().GetSprite(easyTextSprite).setScale({factor, factor});
    scene.GetSpriteManager().GetSprite(normalTextSprite).setScale({factor, factor});
    scene.GetSpriteManager().GetSprite(hardTextSprite).setScale({factor, factor});
    diffSelect.text.push_back(easyTextSprite);
    diffSelect.text.push_back(normalTextSprite);
    diffSelect.text.push_back(hardTextSprite);

    ECSEngine::SpriteComponent easyTextSpriteComp;
    easyTextSpriteComp.textureID = easyTextSprite;
    easyTextSpriteComp.bounds = {{0, 0}, 0, 0};
    easyTextSpriteComp.layer = 4;
    easyTextSpriteComp.worldSpace = 0;
    ECSEngine::SpriteComponent normalTextSpriteComp;
    normalTextSpriteComp.textureID = normalTextSprite;
    normalTextSpriteComp.bounds = {{0, 0}, 0, 0};
    normalTextSpriteComp.layer = 4;
    normalTextSpriteComp.worldSpace = 0;
    ECSEngine::SpriteComponent hardTextSpriteComp;
    hardTextSpriteComp.textureID = hardTextSprite;
    hardTextSpriteComp.bounds = {{0, 0}, 0, 0};
    hardTextSpriteComp.layer = 4;
    hardTextSpriteComp.worldSpace = 0;
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(easyTextEntity,
                                                                      easyTextSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(normalTextEntity,
                                                                      normalTextSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(hardTextEntity,
                                                                      hardTextSpriteComp);

    ECSEngine::LocationComponent easyTextSpriteLoc;
    easyTextSpriteLoc.loc = {535 * factor, 1020 * factor};
    ECSEngine::LocationComponent normalTextSpriteLoc;
    normalTextSpriteLoc.loc = {848 * factor, 1020 * factor};
    ECSEngine::LocationComponent hardTextSpriteLoc;
    hardTextSpriteLoc.loc = {1244 * factor, 1020 * factor};
    diffSelect.textTLs[0] = {535 * factor, 1020 * factor};
    diffSelect.textTLs[1] = {848 * factor, 1020 * factor};
    diffSelect.textTLs[2] = {1244 * factor, 1020 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(easyTextEntity,
                                                                        easyTextSpriteLoc);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(normalTextEntity,
                                                                        normalTextSpriteLoc);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(hardTextEntity,
                                                                        hardTextSpriteLoc);

    diffSelect.colors[0] = sf::Color(0, 255, 0);
    diffSelect.colors[1] = sf::Color(255, 255, 0);
    diffSelect.colors[2] = sf::Color(255, 0, 0);

    diffSelect.adjustment = 20;

    ECSEngine::InputComponent inputComp(easyTextEntity);
    inputComp.delay = 60;
    inputComp.sleepFrame = 60;
    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(easyTextEntity, inputComp);
    scene.GetEntityManager().AddComponent<ECSEngine::DifficultyComponent>(easyTextEntity, diffSelect);

    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::InputSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::DifficultySystem<COMPONENTS>>());
}
void resultScreen(ECSEngine::SceneView<COMPONENTS>& scene) {
    sf::Vector2f windowSize(scene.GetWindowManager().GetWindowBounds().width,
                            scene.GetWindowManager().GetWindowBounds().height);
    float factor = windowSize.x / 1920;
    generateStars(scene, ECSEngine::Rect(ECSEngine::Point2D(0, 0), windowSize.x, windowSize.y));

    ECSEngine::ScoreComponent& playerResult = scene.GetSongManager().GetResult();

    //Result text
    ECSEngine::EntityID resultText = scene.GetEntityManager().CreateEntity("ResultText");
    ECSEngine::SpriteID resultSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "result.png", ECSEngine::Rect({0, 0}, 470, 104));
    ECSEngine::SpriteComponent resultTextSpriteComp;
    resultTextSpriteComp.textureID = resultSprite;
    resultTextSpriteComp.bounds = {{0, 0}, 0, 0};
    resultTextSpriteComp.layer = 1;
    resultTextSpriteComp.worldSpace = false;
    ECSEngine::LocationComponent resTextLocComp;
    resTextLocComp.loc = {103 * factor, 81 * factor};
    scene.GetSpriteManager().GetSprite(resultSprite).setScale({factor, factor});
    scene.GetEntityManager().AddComponent(resultText, resultTextSpriteComp);
    scene.GetEntityManager().AddComponent(resultText, resTextLocComp);

    ECSEngine::Song selectedSong = scene.GetSongManager().GetSelectedSong();
    //Song jacket
    ECSEngine::EntityID songJacket = scene.GetEntityManager().CreateEntity("SongJacket");
    ECSEngine::SpriteID songJkSprite = scene.GetSpriteManager().RegisterTexture(scene.GetSongManager().GetSelectedSong().coverFile.string());
    //ECSEngine::SpriteID songJkSprite = scene.GetSpriteManager().RegisterTexture(
        //gResourcePath + "/charts/worlds-eclipse/cover.png");
    sf::Vector2f size = scene.GetSpriteManager().GetSprite(songJkSprite).getGlobalBounds().size;
    float jkFactor = 563.f / size.y * factor;
    scene.GetSpriteManager().GetSprite(songJkSprite).setScale({jkFactor, jkFactor});
    ECSEngine::SpriteComponent songJkSprComp;
    songJkSprComp.textureID = songJkSprite;
    songJkSprComp.bounds = {{0, 0}, 0, 0};
    songJkSprComp.layer = 1;
    songJkSprComp.worldSpace = false;
    ECSEngine::LocationComponent songJkLocComp;
    songJkLocComp.loc = {206 * factor, 258 * factor};
    scene.GetEntityManager().AddComponent(songJacket, songJkSprComp);
    scene.GetEntityManager().AddComponent(songJacket, songJkLocComp);

    //Frame behind clear grade
    ECSEngine::EntityID gradeFrame = scene.GetEntityManager().CreateEntity("ClearGradeFrame");
    ECSEngine::SpriteID frameSprite =
        scene.GetSpriteManager()
            .RegisterTexture(gResourcePath + "result.png", ECSEngine::Rect({0, 107}, 699, 163));
    scene.GetSpriteManager().GetSprite(frameSprite).setScale({factor, factor});
    ECSEngine::SpriteComponent frameSprComp;
    frameSprComp.textureID = frameSprite;
    frameSprComp.bounds = {{0, 0}, 0, 0};
    frameSprComp.layer = 1;
    frameSprComp.worldSpace = false;
    ECSEngine::LocationComponent frameLocComp;
    frameLocComp.loc = {998 * factor, 126 * factor};
    scene.GetEntityManager().AddComponent(gradeFrame, frameSprComp);
    scene.GetEntityManager().AddComponent(gradeFrame, frameLocComp);

    //Clear grade
    ECSEngine::EntityID clearGrade = scene.GetEntityManager().CreateEntity("ClearGradeText");
    ECSEngine::LocationComponent clearGradeLoc;
    if (playerResult.score == 100) {
        //paafekuto
        ECSEngine::SpriteID perfectSprite = scene.GetSpriteManager().RegisterTexture(
            gResourcePath + "result.png", {{0, 269}, 521, 95});
        ECSEngine::SpriteComponent gradeSprComp;
        gradeSprComp.bounds = {{0, 0}, 0, 0};
        gradeSprComp.layer = 2;
        gradeSprComp.textureID = perfectSprite;
        gradeSprComp.worldSpace = false;
        clearGradeLoc.loc = {1093 * factor, 161 * factor};
        scene.GetSpriteManager().GetSprite(perfectSprite).setScale({factor, factor});
        scene.GetEntityManager().AddComponent(clearGrade, gradeSprComp);
    } else if (playerResult.score > 95) {
        //excellent
        ECSEngine::TextComponent exTextComp;
        exTextComp.content = "EXCELLENT!";
        exTextComp.align[1] = 1;
        exTextComp.textColor = sf::Color(255, 242, 47);
        exTextComp.fontSize = 125 * factor;
        exTextComp.outlineThickness = 4 * factor;
        exTextComp.outlineColor = sf::Color::Black;
        clearGradeLoc.loc = {1349 * factor, 128 * factor};
        scene.GetEntityManager().AddComponent(clearGrade, exTextComp);
    } else if (playerResult.score > 80) {
        //great
        ECSEngine::TextComponent exTextComp;
        exTextComp.content = "GREAT!";
        exTextComp.align[1] = 1;
        exTextComp.textColor = sf::Color(0, 255, 0);
        exTextComp.fontSize = 125 * factor;
        exTextComp.outlineThickness = 4 * factor;
        exTextComp.outlineColor = sf::Color::Black;
        clearGradeLoc.loc = {1349 * factor, 128 * factor};
        scene.GetEntityManager().AddComponent(clearGrade, exTextComp);
    } else if (playerResult.score > 70) {
        //clear
        ECSEngine::TextComponent exTextComp;
        exTextComp.content = "CLEAR!";
        exTextComp.align[1] = 1;
        exTextComp.textColor = sf::Color(170, 255, 255);
        exTextComp.fontSize = 125 * factor;
        exTextComp.outlineThickness = 4 * factor;
        exTextComp.outlineColor = sf::Color::Black;
        clearGradeLoc.loc = {1349 * factor, 128 * factor};
        scene.GetEntityManager().AddComponent(clearGrade, exTextComp);
    } else {
        //fail
        ECSEngine::TextComponent exTextComp;
        exTextComp.content = "FAILED...";
        exTextComp.align[1] = 1;
        exTextComp.textColor = sf::Color(143, 143, 143);
        exTextComp.fontSize = 125 * factor;
        exTextComp.outlineThickness = 4 * factor;
        exTextComp.outlineColor = sf::Color::Black;
        clearGradeLoc.loc = {1349 * factor, 128 * factor};
        scene.GetEntityManager().AddComponent(clearGrade, exTextComp);
    }
    scene.GetEntityManager().AddComponent(clearGrade, clearGradeLoc);

    //Song info display
    ECSEngine::EntityID titleEntity = scene.GetEntityManager().CreateEntity("SongTitle");
    ECSEngine::TextComponent titleText;
    titleText.content = scene.GetSongManager().GetSelectedSong().title;
    //titleText.content = "World's Eclipse";
    titleText.align[1] = 1;
    titleText.fontSize = 63 * factor;
    titleText.textColor = sf::Color::White;
    ECSEngine::LocationComponent titleLocComp;
    titleLocComp.loc = {488 * factor, 828 * factor};
    scene.GetEntityManager().AddComponent(titleEntity, titleText);
    scene.GetEntityManager().AddComponent(titleEntity, titleLocComp);
    ECSEngine::EntityID artistEntity = scene.GetEntityManager().CreateEntity("SongArtist");
    ECSEngine::TextComponent artistText;
    artistText.content = scene.GetSongManager().GetSelectedSong().artist;
    //artistText.content = "D-D-Dice";
    artistText.align[1] = 1;
    artistText.fontSize = 63 * factor;
    artistText.textColor = sf::Color::White;
    ECSEngine::LocationComponent artistLocComp;
    artistLocComp.loc = {488 * factor, 891 * factor};
    scene.GetEntityManager().AddComponent(artistEntity, artistText);
    scene.GetEntityManager().AddComponent(artistEntity, artistLocComp);

    //Judgments display
    ECSEngine::EntityID coolEntity = scene.GetEntityManager().CreateEntity("CoolText");
    ECSEngine::TextComponent coolText;
    coolText.content = "Cool";
    coolText.align[0] = 1;
    coolText.fontSize = 65 * factor;
    coolText.textColor = sf::Color::White;
    ECSEngine::LocationComponent coolLocComp;
    coolLocComp.loc = {1018 * factor, 352 * factor};
    scene.GetEntityManager().AddComponent(coolEntity, coolText);
    scene.GetEntityManager().AddComponent(coolEntity, coolLocComp);
    ECSEngine::EntityID goodEntity = scene.GetEntityManager().CreateEntity("GoodText");
    ECSEngine::TextComponent goodText;
    goodText.content = "Good";
    goodText.align[0] = 1;
    goodText.fontSize = 65 * factor;
    goodText.textColor = sf::Color::White;
    ECSEngine::LocationComponent goodLocComp;
    goodLocComp.loc = {1018 * factor, 459 * factor};
    scene.GetEntityManager().AddComponent(goodEntity, goodText);
    scene.GetEntityManager().AddComponent(goodEntity, goodLocComp);
    ECSEngine::EntityID missEntity = scene.GetEntityManager().CreateEntity("MissText");
    ECSEngine::TextComponent missText;
    missText.content = "Miss";
    missText.align[0] = 1;
    missText.fontSize = 65 * factor;
    missText.textColor = sf::Color::White;
    ECSEngine::LocationComponent missLocComp;
    missLocComp.loc = {1018 * factor, 566 * factor};
    scene.GetEntityManager().AddComponent(missEntity, missText);
    scene.GetEntityManager().AddComponent(missEntity, missLocComp);

    ECSEngine::EntityID coolCounts = scene.GetEntityManager().CreateEntity("CoolCount");
    ECSEngine::TextComponent coolCountsText;
    coolCountsText.content = std::to_string(playerResult.cools);
    coolCountsText.align[2] = 1;
    coolCountsText.fontSize = 65 * factor;
    coolCountsText.textColor = sf::Color::White;
    ECSEngine::LocationComponent coolCountsLocComp;
    coolCountsLocComp.loc = {1678 * factor, 352 * factor};
    scene.GetEntityManager().AddComponent(coolCounts, coolCountsText);
    scene.GetEntityManager().AddComponent(coolCounts, coolCountsLocComp);
    ECSEngine::EntityID goodCounts = scene.GetEntityManager().CreateEntity("GoodCount");
    ECSEngine::TextComponent goodCountsText;
    goodCountsText.content = std::to_string(playerResult.goods);
    goodCountsText.align[2] = 1;
    goodCountsText.fontSize = 65 * factor;
    goodCountsText.textColor = sf::Color::White;
    ECSEngine::LocationComponent goodCountsLocComp;
    goodCountsLocComp.loc = {1678 * factor, 459 * factor};
    scene.GetEntityManager().AddComponent(goodCounts, goodCountsText);
    scene.GetEntityManager().AddComponent(goodCounts, goodCountsLocComp);
    ECSEngine::EntityID missCounts = scene.GetEntityManager().CreateEntity("MissCount");
    ECSEngine::TextComponent missCountsText;
    missCountsText.content = std::to_string(playerResult.misses);
    missCountsText.align[2] = 1;
    missCountsText.fontSize = 65 * factor;
    missCountsText.textColor = sf::Color::White;
    ECSEngine::LocationComponent missCountsLocComp;
    missCountsLocComp.loc = {1678 * factor, 566 * factor};
    scene.GetEntityManager().AddComponent(missCounts, missCountsText);
    scene.GetEntityManager().AddComponent(missCounts, missCountsLocComp);

    //Max combo display 
    ECSEngine::EntityID comboEntity = scene.GetEntityManager().CreateEntity("ComboText");
    ECSEngine::TextComponent comboText;
    comboText.content = "Max Combo";
    comboText.align[0] = 1;
    comboText.fontSize = 65 * factor;
    comboText.textColor = sf::Color::White;
    ECSEngine::LocationComponent comboLocComp;
    comboLocComp.loc = {1018 * factor, 720 * factor};
    scene.GetEntityManager().AddComponent(comboEntity, comboText);
    scene.GetEntityManager().AddComponent(comboEntity, comboLocComp);
    ECSEngine::EntityID comboCount = scene.GetEntityManager().CreateEntity("ComboCount");
    ECSEngine::TextComponent comboCountsText;
    comboCountsText.content = std::to_string(playerResult.maxCombo);
    comboCountsText.align[2] = 1;
    comboCountsText.fontSize = 65 * factor;
    comboCountsText.textColor = sf::Color::White;
    ECSEngine::LocationComponent comboCountsLocComp;
    comboCountsLocComp.loc = {1678 * factor, 720 * factor};
    scene.GetEntityManager().AddComponent(comboCount, comboCountsText);
    scene.GetEntityManager().AddComponent(comboCount, comboCountsLocComp);

    //Percentage display
    ECSEngine::EntityID accEntity = scene.GetEntityManager().CreateEntity("Accuracy");
    ECSEngine::TextComponent accText;
    accText.content = std::format("{:.4f}", playerResult.score) + "%";
    accText.align[1] = 1;
    accText.fontSize = 70 * factor;
    accText.textColor = sf::Color::White;
    ECSEngine::LocationComponent accLocComp;
    accLocComp.loc = {1350 * factor, 870 * factor};
    scene.GetEntityManager().AddComponent(accEntity, accText);
    scene.GetEntityManager().AddComponent(accEntity, accLocComp);

    ECSEngine::EntityID continuePrompt = scene.GetEntityManager().CreateEntity("ContinuePrompt");
    ECSEngine::TextComponent continueText;
    continueText.content = "Press Enter to Continue...";
    continueText.align[1] = 1;
    continueText.fontSize = 50 * factor;
    continueText.textColor = sf::Color(202, 202, 202);
    ECSEngine::LocationComponent continueLocComp;
    continueLocComp.loc = {windowSize.x / 2, 1018 * factor};
    scene.GetEntityManager().AddComponent(continuePrompt, continueText);
    scene.GetEntityManager().AddComponent(continuePrompt, continueLocComp);
    ECSEngine::InputComponent inputComp(continuePrompt);
    inputComp.sleepFrame = 15;
    inputComp.delay = 15;
    scene.GetEntityManager().AddComponent(continuePrompt, inputComp);


    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::InputSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::MovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::BackgroundMovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::TextSystem<COMPONENTS>>());
}
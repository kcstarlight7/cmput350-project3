

ECSEngine::EntityID RenderGameUI(ECSEngine::SceneView<COMPONENTS>& scene) {
    //sf::Font defaultFont;
    //if (!defaultFont.openFromFile(gResourcePath + "Cutepunch.ttf")) {
    //    fprintf(stderr, "WARNING: Font did not load.\n");
    //}

    sf::Vector2f windowSize(scene.GetWindowManager().GetWindowBounds().width,
                            scene.GetWindowManager().GetWindowBounds().height);
    float factor = windowSize.x / 1920;

    //ACCURACY DISPLAY
    ECSEngine::EntityID accuracyFrameEntity =
        scene.GetEntityManager().CreateEntity("AccuracyFrame");
    ECSEngine::SpriteID accuracyFrameSprite =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "gameplay-ui.png", ECSEngine::Rect(ECSEngine::Point2D(0, 0), 530, 142));
    scene.GetSpriteManager().GetSprite(accuracyFrameSprite).setScale({factor, factor});
    ECSEngine::SpriteComponent frameSpriteComp;
    frameSpriteComp.textureID = accuracyFrameSprite;
    frameSpriteComp.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), 530, 142);
    frameSpriteComp.worldSpace = false;
    frameSpriteComp.layer = 11;
    ECSEngine::LocationComponent frameLocComp;
    frameLocComp.loc = {25 * factor, 30 * factor};

    //numbers my be-hate-d
    float accuracyScale = 1.7 * factor;
    ECSEngine::ScoreComponent accuracyComp;
    ECSEngine::EntityID score1 = scene.GetEntityManager().CreateEntity("score_1");
    ECSEngine::EntityID score2 = scene.GetEntityManager().CreateEntity("score_2");
    ECSEngine::EntityID score3 = scene.GetEntityManager().CreateEntity("score_3");
    ECSEngine::EntityID score4 = scene.GetEntityManager().CreateEntity("score_4");
    ECSEngine::EntityID score5 = scene.GetEntityManager().CreateEntity("score_5");
    ECSEngine::EntityID score6 = scene.GetEntityManager().CreateEntity("score_6");
    ECSEngine::EntityID score7 = scene.GetEntityManager().CreateEntity("score_7");
    ECSEngine::EntityID decimal = scene.GetEntityManager().CreateEntity("decimal");
    accuracyComp.digitID[0] = score1;
    accuracyComp.digitID[1] = score2;
    accuracyComp.digitID[2] = score3;
    accuracyComp.digitID[3] = score4;
    accuracyComp.digitID[4] = score5;
    accuracyComp.digitID[5] = score6;
    accuracyComp.digitID[6] = score7;
    accuracyComp.dotEntity = decimal;
    ECSEngine::SpriteID transparentID =
        scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color::Transparent);
    accuracyComp.transparentDigitID = transparentID;
    scene.GetSpriteManager().ResizeAndGetColorSprite(accuracyComp.transparentDigitID, ECSEngine::Point2D(0, 0));
    accuracyComp.digitTextureID[0] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(437, 2), 32, 40));
    accuracyComp.digitTextureID[1] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(0, 2), 32, 40));
    accuracyComp.digitTextureID[2] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(49, 2), 32, 40));
    accuracyComp.digitTextureID[3] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(96, 2), 32, 40));
    accuracyComp.digitTextureID[4] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(145, 2), 32, 40));
    accuracyComp.digitTextureID[5] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(193, 2), 32, 40));
    accuracyComp.digitTextureID[6] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(240, 2), 32, 40));
    accuracyComp.digitTextureID[7] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(289, 2), 32, 40));
    accuracyComp.digitTextureID[8] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(337, 2), 32, 40));
    accuracyComp.digitTextureID[9] = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(387, 2), 32, 40));
    accuracyComp.dotTexture = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(487, 2), 12, 40));
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[0])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[1])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[2])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[3])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[4])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[5])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[6])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[7])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[8])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.digitTextureID[9])
        .setScale({accuracyScale, accuracyScale});
    scene.GetSpriteManager()
        .GetSprite(accuracyComp.dotTexture)
        .setScale({accuracyScale, accuracyScale});
    
    ECSEngine::LocationComponent score1LocComp;
    score1LocComp.loc = ECSEngine::Point2D(48 * factor, 98 * factor);
    ECSEngine::LocationComponent score2LocComp;
    score2LocComp.loc = ECSEngine::Point2D(104 * factor, 98 * factor);
    ECSEngine::LocationComponent score3LocComp;
    score3LocComp.loc = ECSEngine::Point2D(160 * factor, 98 * factor);
    ECSEngine::LocationComponent score4LocComp;
    score4LocComp.loc = ECSEngine::Point2D(236 * factor, 98 * factor);
    ECSEngine::LocationComponent score5LocComp;
    score5LocComp.loc = {291 * factor, 98 * factor};
    ECSEngine::LocationComponent score6LocComp;
    score6LocComp.loc = {347 * factor, 98 * factor};
    ECSEngine::LocationComponent score7LocComp;
    score7LocComp.loc = {402 * factor, 98 * factor};
    ECSEngine::LocationComponent dotLocComp;
    dotLocComp.loc = {215 * factor, 98 * factor};
    ECSEngine::SpriteComponent score1SpriteComp;
    score1SpriteComp.textureID = transparentID;
    score1SpriteComp.bounds = {{0, 0}, 32, 40};
    score1SpriteComp.worldSpace = 0;
    score1SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score2SpriteComp;
    score2SpriteComp.textureID = transparentID;
    score2SpriteComp.bounds = {{0, 0}, 32, 40};
    score2SpriteComp.worldSpace = 0;
    score2SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score3SpriteComp;
    score3SpriteComp.textureID = accuracyComp.digitTextureID[0];
    score3SpriteComp.bounds = {{0, 0}, 32, 40};
    score3SpriteComp.worldSpace = 0;
    score3SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score4SpriteComp;
    score4SpriteComp.textureID = accuracyComp.digitTextureID[0];
    score4SpriteComp.bounds = {{0, 0}, 32, 40};
    score4SpriteComp.worldSpace = 0;
    score4SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score5SpriteComp;
    score5SpriteComp.textureID = accuracyComp.digitTextureID[0];
    score5SpriteComp.bounds = {{0, 0}, 32, 40};
    score5SpriteComp.worldSpace = 0;
    score5SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score6SpriteComp;
    score6SpriteComp.textureID = accuracyComp.digitTextureID[0];
    score6SpriteComp.bounds = {{0, 0}, 32, 40};
    score6SpriteComp.worldSpace = 0;
    score6SpriteComp.layer = 12;
    ECSEngine::SpriteComponent score7SpriteComp;
    score7SpriteComp.textureID = accuracyComp.digitTextureID[0];
    score7SpriteComp.bounds = {{0, 0}, 32, 40};
    score7SpriteComp.worldSpace = 0;
    score7SpriteComp.layer = 12;
    ECSEngine::SpriteComponent decimalSpriteComp;
    decimalSpriteComp.textureID = accuracyComp.dotTexture;
    decimalSpriteComp.bounds = {{0, 0}, 12, 40};
    decimalSpriteComp.worldSpace = 0;
    decimalSpriteComp.layer = 12;
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score1, score1SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score1, score1LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score2, score2SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score2, score2LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score3, score3SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score3, score3LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score4, score4SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score4, score4LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score5, score5SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score5, score5LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score6, score6SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score6, score6LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(score7, score7SpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(score7, score7LocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(decimal, decimalSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(decimal, dotLocComp);

    ECSEngine::EntityID percentEntity = scene.GetEntityManager().CreateEntity("Percent");
    ECSEngine::SpriteID percentSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(517, 2), 41, 42));
    ECSEngine::LocationComponent percentLoc;
    percentLoc.loc = {457 * factor, 98 * factor};
    ECSEngine::SpriteComponent percentSpriteComp;
    percentSpriteComp.bounds = {{0, 0}, 41, 42};
    percentSpriteComp.textureID = percentSprite;
    percentSpriteComp.worldSpace = false;
    percentSpriteComp.layer = 12;
    scene.GetSpriteManager()
        .GetSprite(percentSprite)
        .setScale({accuracyScale, accuracyScale});

    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(percentEntity,
                                                                      percentSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(percentEntity, percentLoc);

    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(accuracyFrameEntity,
                                                                      frameSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(accuracyFrameEntity,
                                                                        frameLocComp);
    

    ECSEngine::EntityID accuracyTextEntity = scene.GetEntityManager().CreateEntity("AccuracyText");
    ECSEngine::SpriteID accTextSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(13, 48), 253, 47));
    scene.GetSpriteManager().GetSprite(accTextSprite).setScale({0.81f * factor, 0.81f * factor});
    scene.GetSpriteManager().GetSprite(accTextSprite).setColor(sf::Color(128, 182, 179));
    ECSEngine::SpriteComponent accTextSpriComp;
    accTextSpriComp.bounds = {{0, 0}, 253, 47};
    accTextSpriComp.textureID = accTextSprite;
    accTextSpriComp.worldSpace = false;
    accTextSpriComp.layer = 12;
    ECSEngine::LocationComponent accTextLocComp;
    accTextLocComp.loc = {44 * factor, 43 * factor};

    accuracyComp.percentEntity = percentEntity;
    accuracyComp.percentTexture = percentSprite;
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(accuracyTextEntity,
                                                                      accTextSpriComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(accuracyTextEntity,
                                                                        accTextLocComp);

    ECSEngine::EntityID comboEntity = scene.GetEntityManager().CreateEntity("ComboText");
    ECSEngine::SpriteID comboSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "numbers.png", ECSEngine::Rect(ECSEngine::Point2D(14, 99), 183, 34));
    scene.GetSpriteManager().GetSprite(comboSprite).setScale({factor, factor});
    ECSEngine::SpriteComponent comboSprComp;
    comboSprComp.textureID = comboSprite;
    comboSprComp.bounds = {{0, 0}, 183, 34};
    comboSprComp.worldSpace = false;
    comboSprComp.layer = 12;
    ECSEngine::LocationComponent comboLoc;
    comboLoc.loc = {864 * factor, 564 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(comboEntity, comboSprComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(comboEntity, comboLoc);
    accuracyComp.comboEntity = comboEntity;
    accuracyComp.comboSprite = comboSprite;

    ECSEngine::EntityID comboDisplayEntity = scene.GetEntityManager().CreateEntity("ComboDisplay");
    ECSEngine::LocationComponent comboDisplayLoc;
    comboDisplayLoc.loc = {960 * factor, 600 * factor};
    ECSEngine::TextComponent comboText;
    comboText.align[1] = 1;
    comboText.fontSize = 80 * factor;
    comboText.textColor = sf::Color(155, 220, 216);
    comboText.content = "";
    scene.GetEntityManager().AddComponent(comboDisplayEntity, comboDisplayLoc);
    scene.GetEntityManager().AddComponent(comboDisplayEntity, comboText);

    accuracyComp.comboDisplayEntity = comboDisplayEntity;

    scene.GetEntityManager().AddComponent<ECSEngine::ScoreComponent>(accuracyFrameEntity,
                                                                     accuracyComp);

    return accuracyFrameEntity;
}
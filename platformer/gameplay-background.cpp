/*
    Add background for gameplay scene, including stars, planets, and characters.
*/
void AddGameplayBackground(ECSEngine::SceneView<COMPONENTS>& scene) { 
	generateStars(scene, ECSEngine::Rect(ECSEngine::Point2D(-1, -1), 0, 0));

    sf::Vector2f windowSize(scene.GetWindowManager().GetWindowBounds().width,
                            scene.GetWindowManager().GetWindowBounds().height);
    float factor = windowSize.x / 1920;

	// ADDING CHARACTERS
    ECSEngine::EntityID charaLeftEntity = scene.GetEntityManager().CreateEntity("LeftCharacter");
    ECSEngine::SpriteID charaLeftSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "character-resource.png",
        ECSEngine::Rect(ECSEngine::Point2D(0, 0), 142, 329));
    scene.GetSpriteManager().GetSprite(charaLeftSprite).setScale({factor, factor});
    
    ECSEngine::SpriteComponent leftSpriteComp;
    leftSpriteComp.textureID = charaLeftSprite;
    leftSpriteComp.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), 142, 329);
    leftSpriteComp.worldSpace = false;
    leftSpriteComp.layer = 2;
    ECSEngine::LocationComponent leftLocComp;
    leftLocComp.loc =
        ECSEngine::Point2D(0.325 * windowSize.x / 2, (windowSize.y / 2) + (72 * factor));

    ECSEngine::MovementComponent leftMoveComp;
    leftMoveComp.velocity = {0, 0};
    ECSEngine::CharacterComponent leftCharaComp;
    leftCharaComp.initialLoc =
        ECSEngine::Point2D(0.325 * windowSize.x / 2, (windowSize.y / 2) + (72 * factor));

    scene.GetEntityManager().AddComponent<ECSEngine::MovementComponent>(charaLeftEntity,
                                                                        leftMoveComp);
    scene.GetEntityManager().AddComponent<ECSEngine::CharacterComponent>(charaLeftEntity,
                                                                         leftCharaComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(charaLeftEntity,
                                                                      leftSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine ::LocationComponent>(charaLeftEntity,
                                                                         leftLocComp);

    ECSEngine::EntityID charaRightEntity = scene.GetEntityManager().CreateEntity("LeftCharacter");
    ECSEngine::SpriteID charaRightSprite = scene.GetSpriteManager().RegisterTexture(
        gResourcePath + "character-resource.png",
        ECSEngine::Rect(ECSEngine::Point2D(142, 0), 142, 337));
    scene.GetSpriteManager().GetSprite(charaRightSprite).setScale({factor, factor});

    ECSEngine::SpriteComponent rightSpriteComp;
    rightSpriteComp.textureID = charaRightSprite;
    rightSpriteComp.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), 142, 337);
    rightSpriteComp.worldSpace = false;
    rightSpriteComp.layer = 2;
    ECSEngine::LocationComponent rightLocComp;
    rightLocComp.loc = ECSEngine::Point2D(windowSize.x - (0.325 * windowSize.x / 2) - (142*factor),
                                          (windowSize.y / 2) + (72 * factor) - 8);

    ECSEngine::MovementComponent rightMoveComp;
    rightMoveComp.velocity = {0, 0};
    ECSEngine::CharacterComponent rightCharaComp;
    rightCharaComp.initialLoc =
        ECSEngine::Point2D(windowSize.x - (0.325 * windowSize.x / 2) - (142 * factor),
                           (windowSize.y / 2) + (72 * factor) - 8);
    rightCharaComp.curveProgress = 0.5;

    scene.GetEntityManager().AddComponent<ECSEngine::MovementComponent>(charaRightEntity,
                                                                        rightMoveComp);
    scene.GetEntityManager().AddComponent<ECSEngine::CharacterComponent>(charaRightEntity,
                                                                         rightCharaComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(charaRightEntity,
                                                                      rightSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine ::LocationComponent>(charaRightEntity,
                                                                         rightLocComp);
    //CHARACTERS DONE

    //ADD BLACK OVERLAY
    ECSEngine::EntityID overlayEntity = scene.GetEntityManager().CreateEntity("BlackOverlay");
    ECSEngine::SpriteID overlaySprite =
        scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color(0, 0, 0, (255.f * 0.6)));
    scene.GetSpriteManager().ResizeAndGetColorSprite(overlaySprite, {windowSize.x, windowSize.y});
    ECSEngine::SpriteComponent overlaySpriteComp;
    overlaySpriteComp.textureID = overlaySprite;
    overlaySpriteComp.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), 1, 1);
    overlaySpriteComp.worldSpace = false;
    overlaySpriteComp.layer = 3;
    ECSEngine::LocationComponent overlayLocComp;
    overlayLocComp.loc = {0, 0};
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(overlayEntity,
                                                                      overlaySpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(overlayEntity,
                                                                        overlayLocComp);
}
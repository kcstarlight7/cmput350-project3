void generateStars(ECSEngine::SceneView<COMPONENTS>& scene, ECSEngine::Rect bounds) {
    std::vector<ECSEngine::Point2D> starPositions;
    std::mt19937 randomGen;

    if (bounds.topLeft == ECSEngine::Point2D(-1, -1)) {
        bounds = scene.GetWindowManager().GetWindowBounds();
    }

    std::uniform_int_distribution<int> mXRand(bounds.topLeft.x, bounds.topLeft.x + bounds.width);
    std::uniform_int_distribution<int> mYRand(bounds.topLeft.y, bounds.topLeft.y + bounds.height);

    for (int x = 0; x < 50; x++) {
        starPositions.emplace_back(mXRand(randomGen), mYRand(randomGen));
    }

    sf::Color colors[4] = {sf::Color::White, sf::Color::Green, sf::Color::Magenta, sf::Color::White};

    static int skip = 0;
    int curr = 0;
    skip++;
    
    for (auto& star : starPositions) {
        curr++;
        if ((curr + skip / 5) % (starPositions.size() / 20) != 0) {
            //draw circle at star of 1pixel radius, with colors[(curr) % 4] color
            ECSEngine::SpriteID starSprite = scene.GetSpriteManager().RegisterSolidColorTexture(colors[(curr) % 4]);
            ECSEngine::EntityID starID = scene.GetEntityManager().CreateEntity("Star");
            scene.GetSpriteManager().ResizeAndGetColorSprite(starSprite, ECSEngine::Point2D(2, 2));

            ECSEngine::SpriteComponent spriteComp;
            spriteComp.textureID = starSprite;
            spriteComp.bounds = ECSEngine::Rect(ECSEngine::Point2D(0, 0), 2, 2);
            spriteComp.layer = 0;
            
            ECSEngine::LocationComponent locComp;
            locComp.loc = star;

            ECSEngine::MovementComponent moveComp;
            moveComp.velocity = {0, 2};

            scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(starID, spriteComp);
            scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(starID, locComp);
            scene.GetEntityManager().AddComponent<ECSEngine::MovementComponent>(starID, moveComp);
        }
    }
}
#include "json.hpp"

void songSelect(ECSEngine::SceneView<COMPONENTS>& scene) { 
    //std::shared_ptr<ECSEngine::SceneView<COMPONENTS>> scene = engine.MakeScene();
    sf::Vector2f windowSize(scene.GetWindowManager().GetWindowBounds().width,
                            scene.GetWindowManager().GetWindowBounds().height);
    float factor = windowSize.x / 1920;
	std::filesystem::path chartsDir = gResourcePath + "charts";
    std::vector<std::filesystem::path> allCharts;

	for (const auto& folder : std::filesystem::recursive_directory_iterator(chartsDir)) {
        if (folder.is_directory()) {
            allCharts.push_back(folder.path());
		}
	}

    ECSEngine::SongSelectComponent songSelectComp;

	for (const auto& folder : allCharts) {
        std::ifstream dataFile(folder / "data.json");
        nlohmann::json data = nlohmann::json::parse(dataFile);

		ECSEngine::Song newSong;
        newSong.title = data["song"]["title"];
        newSong.artist = data["song"]["artist"];
        newSong.bpm = data["song"]["bpm"];
        newSong.previewStart = data["audio"]["preview-start"];
        newSong.length = data["audio"]["length"];
        newSong.hasCover = data["art"]["has-cover"];
        newSong.songFile = folder / (data["audio"]["song-file"].get<std::string>());
        if (newSong.hasCover) {
            std::string coverString =
                folder.string() + "/" + data["art"]["cover-file"].get<std::string>();
            newSong.coverFile = coverString;
        } else {
            newSong.coverFile = gResourcePath + "default-cover.png";
        }
        ECSEngine::SpriteID currentSprite =
            scene.GetSpriteManager().RegisterTexture(newSong.coverFile.string());
        sf::Vector2f size =
            scene.GetSpriteManager().GetSprite(currentSprite).getGlobalBounds().size;
        float scale = 923.f / size.y * factor;
        scene.GetSpriteManager()
            .GetSprite(currentSprite).setScale({scale, scale});
        songSelectComp.coverSprites.push_back(currentSprite);
        
        
        for (const auto& file : std::filesystem::directory_iterator(folder)) {
            if (file.is_regular_file() && file.path().extension() == ".txt") {
                if (file.path().stem() == "1") {
                    newSong.chartFiles.insert({1, file.path()});
                } else if (file.path().stem() == "2") {
                    newSong.chartFiles.insert({2, file.path()});
                } else if (file.path().stem() == "3") {
                    newSong.chartFiles.insert({3, file.path()});
                }
            }
        }

        scene.GetSongManager().RegisterSong(newSong);
	}

    // actual ui uwu
    uint8_t selected = 0;
    ECSEngine::SongManager& songManager = scene.GetSongManager();
    generateStars(scene, ECSEngine::Rect(ECSEngine::Point2D(0, 0), windowSize.x, windowSize.y));

    ECSEngine::Song& displaying = songManager.GetSong(selected);

    ECSEngine::EntityID centersongID = scene.GetEntityManager().CreateEntity("CenterSong");
    ECSEngine::EntityID rightSongID = scene.GetEntityManager().CreateEntity("RightSong");
    ECSEngine::EntityID leftSongID = scene.GetEntityManager().CreateEntity("LeftSong");


    ECSEngine::LocationComponent centerLocComp;
    centerLocComp.loc = {588 * factor, 75 * factor};
    ECSEngine::SpriteComponent centerSpriteComp;
    //centerSpriteComp.textureID = displaying.coverFile;
    centerSpriteComp.textureID = scene.GetSpriteManager().RegisterTexture(displaying.coverFile.string());
    centerSpriteComp.bounds = {{0, 0}, 0, 0};
    centerSpriteComp.layer = 1;
    centerSpriteComp.worldSpace = 0;
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(centersongID,
                                                                         centerLocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(centersongID,
                                                                       centerSpriteComp);
    
    sf::IntRect currentRect =
        scene.GetSpriteManager().GetSprite(centerSpriteComp.textureID).getTextureRect();

    int centerMargin = static_cast<int>(currentRect.size.x * 0.10f);

    scene.GetSpriteManager()
        .GetSprite(centerSpriteComp.textureID)
        .setTextureRect(sf::IntRect({currentRect.position.x + centerMargin, currentRect.position.y},
                                    {currentRect.size.x - (centerMargin * 2), currentRect.size.y}));

    ECSEngine::SpriteID transparentID = scene.GetSpriteManager().RegisterSolidColorTexture(sf::Color::Transparent);
    ECSEngine::SpriteComponent rightFrameSpriteComp;
    ECSEngine::SpriteComponent leftFrameSpriteComp;
    scene.GetShaderManager().RegisterShader("song.frag", "UnselectedSong");
    
    rightFrameSpriteComp.textureID = transparentID;
    rightFrameSpriteComp.bounds = {{0, 0}, 0, 0};
    rightFrameSpriteComp.layer = 1;
    rightFrameSpriteComp.worldSpace = 0;
    rightFrameSpriteComp.shaderExist = 1;
    rightFrameSpriteComp.shaderName = "UnselectedSong";

    leftFrameSpriteComp.textureID = transparentID;
    leftFrameSpriteComp.bounds = {{0, 0}, 0, 0};
    leftFrameSpriteComp.layer = 1;
    leftFrameSpriteComp.worldSpace = 0;
    leftFrameSpriteComp.shaderExist = 1;
    leftFrameSpriteComp.shaderName = "UnselectedSong";

    ECSEngine::LocationComponent rightLocComp;
    rightLocComp.loc = {1357 * factor, 75 * factor};
    ECSEngine::LocationComponent leftLocComp;
    leftLocComp.loc = {250 * factor, 75 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(rightSongID, rightLocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(rightSongID,
                                                                       rightFrameSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(leftSongID, leftLocComp);
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(leftSongID,
                                                                       leftFrameSpriteComp);

    ECSEngine::SpriteID rightArrow =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "arrow.png", {{0, 0}, 39, 39});
    ECSEngine::SpriteID leftArrow = scene.GetSpriteManager().RegisterTexture(gResourcePath + "arrow.png", {{39, 0}, 39, 39});
    ECSEngine::EntityID rightArrowEntity = scene.GetEntityManager().CreateEntity("RightArrow");
    ECSEngine::EntityID leftArrowEntity = scene.GetEntityManager().CreateEntity("LeftArrow");
    ECSEngine::SpriteComponent rightSpriteComp;
    rightSpriteComp.textureID = rightArrow;
    rightSpriteComp.bounds = {{0, 0}, 0, 0};
    rightSpriteComp.layer = 1;
    rightSpriteComp.worldSpace = false;
    ECSEngine::LocationComponent rightArrowLocComp;
    rightArrowLocComp.loc = {windowSize.x - (120 * factor), windowSize.y / 2 - (39 * factor)};
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(rightArrowEntity,
                                                                       rightSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(rightArrowEntity,
                                                                         rightArrowLocComp);
    ECSEngine::SpriteComponent leftSpriteComp;
    leftSpriteComp.textureID = leftArrow;
    leftSpriteComp.bounds = {{0, 0}, 0, 0};
    leftSpriteComp.layer = 1;
    leftSpriteComp.worldSpace = false;
    ECSEngine::LocationComponent leftArrowLocComp;
    leftArrowLocComp.loc = {0 + (40 * factor), windowSize.y / 2 - (39 * factor)};
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(leftArrowEntity,
                                                                       leftSpriteComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(leftArrowEntity,
                                                                         leftArrowLocComp);

    
    songSelectComp.selected = 0;
    songSelectComp.songSelectFrames[0] = leftSongID;
    songSelectComp.songSelectFrames[1] = centersongID;
    songSelectComp.songSelectFrames[2] = rightSongID;

    
    ECSEngine::InputComponent inputComp(leftArrowEntity);
    inputComp.sleepFrame = 15;
    inputComp.delay = 15;
    scene.GetEntityManager().AddComponent<ECSEngine::InputComponent>(leftArrowEntity, inputComp);


    ECSEngine::EntityID centerFade = scene.GetEntityManager().CreateEntity("Fade");
    ECSEngine::SpriteID fadeSprite =
        scene.GetSpriteManager().RegisterTexture(gResourcePath + "album-cover-fade.png");
    scene.GetSpriteManager().GetSprite(fadeSprite).setScale({factor, factor});
    ECSEngine::SpriteComponent fadeSprComp;
    fadeSprComp.textureID = fadeSprite;
    fadeSprComp.bounds = {{0, 0}, 0, 0};
    fadeSprComp.worldSpace = false;
    fadeSprComp.layer = 2;
    ECSEngine::LocationComponent fadeLocComp;
    fadeLocComp.loc = {589 * factor, 551 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::SpriteComponent>(centerFade, fadeSprComp);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(centerFade, fadeLocComp);

    //text drawing
    ECSEngine::EntityID songTitleEntity = scene.GetEntityManager().CreateEntity("SongTitle");
    ECSEngine::TextComponent titleText;
    titleText.content = displaying.title;
    titleText.align[2] = 1;
    titleText.fontSize = 65*factor;
    titleText.textColor = sf::Color::White;
    ECSEngine::LocationComponent titleLoc;
    titleLoc.loc = {1326 * factor, 858 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::TextComponent>(songTitleEntity, titleText);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(songTitleEntity, titleLoc);
    ECSEngine::EntityID songArtistEntity = scene.GetEntityManager().CreateEntity("SongArtist");
    ECSEngine::TextComponent artistText;
    artistText.content = displaying.artist;
    artistText.align[2] = 1;
    artistText.fontSize = 65 * factor;
    artistText.textColor = sf::Color::White;
    ECSEngine::LocationComponent artistLoc;
    artistLoc.loc = {1326 * factor, 921 * factor};
    scene.GetEntityManager().AddComponent<ECSEngine::TextComponent>(songArtistEntity, artistText);
    scene.GetEntityManager().AddComponent<ECSEngine::LocationComponent>(songArtistEntity, artistLoc);


    songSelectComp.songInfos[0] = songTitleEntity;
    songSelectComp.songInfos[1] = songArtistEntity;
    scene.GetEntityManager().AddComponent<ECSEngine::SongSelectComponent>(leftArrowEntity,
                                                                           songSelectComp);
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::InputSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::SongSelectSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::MovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::BackgroundMovementSystem<COMPONENTS>>());
    scene.GetSystemManager().AddSystem(std::make_unique<ECSEngine::TextSystem<COMPONENTS>>());

}
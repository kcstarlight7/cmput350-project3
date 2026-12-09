#pragma once

namespace ECSEngine {

/*
    SongSelectSystem:
    @brief A system that handles the song selection process in a rhythm game. It makes a menu of
   songs available for the player to choose from, and updates the display based on the selected
   song. It also manages the cover art and song information display.
*/
template <typename... Components>
class SongSelectSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("SongSelectSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override {
        EntityManager<Components...>& entityManager = engine->GetEntityManager();
        SpriteManager& spriteManager = engine->GetSpriteManager();
        SongManager& songManager = engine->GetSongManager();

        for (SongSelectComponent& songSelectComp :
             entityManager.template GetComponentStorage<SongSelectComponent>().mStorage) {
            //std::cout << +songSelectComp.selected << std::endl;
            if ((songSelectComp.selected) > (songManager.GetListSize() - 1)) {
                songSelectComp.selected--;
                return kContinue;
            }
            // render center
            //SpriteID centerSpriteID = songManager.GetSong(songSelectComp.selected).coverFile;
            SpriteID centerSpriteID = songSelectComp.coverSprites[songSelectComp.selected];
            entityManager.template GetComponent<SpriteComponent>(songSelectComp.songSelectFrames[1])
                .textureID = centerSpriteID;
            sf::IntRect currentRect = spriteManager.GetSpriteOriginalSize(centerSpriteID);

            int centerMargin = static_cast<int>(currentRect.size.x * 0.10f);

            spriteManager.GetSprite(centerSpriteID)
                .setTextureRect(
                    sf::IntRect({currentRect.position.x + centerMargin, currentRect.position.y},
                                {currentRect.size.x - (centerMargin * 2), currentRect.size.y}));

            if (songSelectComp.previousSelected == (songSelectComp.selected - 1)) {
                //previousSelected is to left of selected
                //SpriteID prevSpriteID =
                    //songManager.GetSong(songSelectComp.previousSelected).coverFile;
                SpriteID prevSpriteID =
                    songSelectComp.coverSprites[songSelectComp.previousSelected];
                sf::IntRect prevRect = spriteManager.GetSpriteOriginalSize(prevSpriteID);
                int prevMargin = static_cast<int>(prevRect.size.x * 0.35f);
                spriteManager.GetSprite(prevSpriteID)
                    .setTextureRect(
                        sf::IntRect({prevRect.position.x + prevMargin, prevRect.position.y},
                                    {prevRect.size.x - (prevMargin * 2), prevRect.size.y}));
            } 
            if (songSelectComp.previousSelected == (songSelectComp.selected + 1)) {
                // previousSelected is to right of selected
                SpriteID prevSpriteID =
                    songSelectComp.coverSprites[songSelectComp.previousSelected];
                sf::IntRect prevRect = spriteManager.GetSpriteOriginalSize(prevSpriteID);
                int prevMargin = static_cast<int>(prevRect.size.x * 0.35f);
                spriteManager.GetSprite(prevSpriteID)
                    .setTextureRect(
                        sf::IntRect({prevRect.position.x + prevMargin, prevRect.position.y},
                                    {prevRect.size.x - (prevMargin * 2), prevRect.size.y}));
            } 

            // if left exists
            if (songSelectComp.selected > 0) {
                //SpriteID leftSpriteID = songManager.GetSong(songSelectComp.selected - 1).coverFile;
                SpriteID leftSpriteID =
                    songSelectComp.coverSprites[songSelectComp.selected - 1];
                entityManager.template GetComponent<SpriteComponent>(songSelectComp.songSelectFrames[0])
                    .textureID = leftSpriteID;

                sf::IntRect leftRect = spriteManager.GetSpriteOriginalSize(leftSpriteID);
                int leftMargin = static_cast<int>(leftRect.size.x * 0.35f);

                spriteManager.GetSprite(leftSpriteID)
                    .setTextureRect(
                        sf::IntRect({leftRect.position.x + leftMargin, leftRect.position.y},
                                    {leftRect.size.x - (leftMargin * 2), leftRect.size.y}));
            } else {
                entityManager.template GetComponent<SpriteComponent>(songSelectComp.songSelectFrames[0])
                    .textureID = spriteManager.RegisterSolidColorTexture(sf::Color::Transparent);
            }
            //if right exists
            if (!((songSelectComp.selected + 1) > (songManager.GetListSize() - 1))) {
                //SpriteID rightSpriteID = songManager.GetSong(songSelectComp.selected + 1).coverFile;
                SpriteID rightSpriteID = songSelectComp.coverSprites[songSelectComp.selected + 1];
                entityManager.template GetComponent<SpriteComponent>(songSelectComp.songSelectFrames[2])
                    .textureID = rightSpriteID;
                sf::IntRect rightRect = spriteManager.GetSpriteOriginalSize(rightSpriteID);
                int rightMargin = static_cast<int>(rightRect.size.x * 0.35f);
                spriteManager.GetSprite(rightSpriteID)
                    .setTextureRect(
                        sf::IntRect({rightRect.position.x + rightMargin, rightRect.position.y},
                                    {rightRect.size.x - (rightMargin * 2), rightRect.size.y}));
            } else {
                entityManager.template GetComponent<SpriteComponent>(songSelectComp.songSelectFrames[2])
                    .textureID = spriteManager.RegisterSolidColorTexture(sf::Color::Transparent);
            }

            //update song infos
            TextComponent& titleTextComp =
                entityManager.template GetComponent<TextComponent>(songSelectComp.songInfos[0]);
            titleTextComp.content = songManager.GetSong(songSelectComp.selected).title;
            TextComponent& artistTextComp =
                entityManager.template GetComponent<TextComponent>(songSelectComp.songInfos[1]);
            artistTextComp.content = songManager.GetSong(songSelectComp.selected).artist;

        }

        return kContinue;
    }
};
}  // namespace ECSEngine
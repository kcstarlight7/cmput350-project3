#pragma once

/*
    DifficultyComponent:
    @brief Represents the difficulty settings for the chart.
*/

namespace ECSEngine {

	struct DifficultyComponent {
	public:
        std::vector<EntityID> buttonEntities;
        std::vector<EntityID> textEntities;
        std::vector<SpriteID> buttonSprites;
        std::vector<SpriteID> text;
        uint8_t selected = 0; // 1 indexed
        uint8_t lastSelected = 0; // 1 indexed
        SpriteID selectedBase;
        sf::Color colors[3];
        float adjustment;
        Point2D topLefts[3];
        Point2D textTLs[3];
	};

}
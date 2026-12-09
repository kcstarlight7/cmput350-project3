#pragma once

#include "SpriteComponent.h"
#include "Entity.h"

namespace ECSEngine {
	/**
	 * @brief A component that represents a menu in the game. It contains information about the menu's appearance, behavior, and state.
	 */
	struct MenuComponent {
	public:
        std::string key;
        int menuLength = 2;
        std::vector<EntityID> buttonEntities; //entities of buttons, [top, bottom]
        std::vector<EntityID> textEntities;
		SpriteID buttons[2]; //button sprites, [unselected, selected]
		std::vector<SpriteID> text; //text sprites, [top, bottom]
        uint8_t lastSelected = 0; // last selected option, 1 index'd (0 represents never selected)
        Point2D startTopLeft; // store in unscaled loc
        int spacingPx; //spacing between buttons
        float adjustment; // adjustment for text lifting
    };

}
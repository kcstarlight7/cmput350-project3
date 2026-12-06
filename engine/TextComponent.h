#pragma once
#include <string>
#include <SFML/Graphics/Color.hpp>

namespace ECSEngine {

	struct TextComponent {
	public: 
		std::string content;
        uint8_t align[3] = {0, 0, 0};  // mark 1 in alignment, [left, middle, right]
        uint8_t fontSize;
        sf::Color textColor;
        uint8_t outlineThickness = 0;
        sf::Color outlineColor;
	};

}
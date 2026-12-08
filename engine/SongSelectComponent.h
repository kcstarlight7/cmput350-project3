#pragma once

namespace ECSEngine {
/*
    Represents the song select screen, which keeps track of the selected song and its associated
   entities.
*/
	struct SongSelectComponent {
	public: 
		uint8_t selected = 0;
        EntityID songSelectFrames[3];
        uint8_t previousSelected;
        EntityID songInfos[2]; // entity ids of title and artist display entities
        std::vector<SpriteID> coverSprites;
	};

}
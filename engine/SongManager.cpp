#include "SongManager.h"
#include <fstream>
// Holds shared song metadata across scenes.
namespace ECSEngine {

	void SongManager::RegisterSong(const Song song) { 
		mSongs.insert({mSongs.size(), song});
	}

	Song& SongManager::GetSong(SongID songid) {
        if (mSongs.find(songid) == mSongs.end()) {
        } else {
            return mSongs.find(songid)->second;
		}
	}

}  // namespace ECSEngine

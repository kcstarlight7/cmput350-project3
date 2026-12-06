#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <utility>
#include "SpriteComponent.h"
#include "ScoreComponent.h"

namespace ECSEngine {

using SongID = size_t;
    
struct Song {
public:
    std::string title;
    std::string artist;
    int length;
    int previewStart = 0;
    uint8_t hasCover = 0;
    SpriteID coverFile;
    std::filesystem::path songFile;
    std::unordered_map<int, std::filesystem::path> chartFiles;
};

class SongManager {
public: 
	SongManager() = default;
    ~SongManager() = default;
    void RegisterSong(const Song song);
    Song& GetSong(SongID song);
    std::unordered_map<SongID, Song>& GetSongList() { return mSongs; };
    int GetListSize() { return mSongs.size(); };
    void SelectSong(SongID song) { selectedSong = song; }
    void SelectSong(uint8_t diff) { selectedDiff = diff; }
    SongID& GetSelectedSong() { return selectedSong; }
    void RegisterResult(ScoreComponent score) { playerResult = score; }
    ScoreComponent& GetResult() { return playerResult; }

private:
    std::unordered_map<SongID, Song> mSongs;
    SongID selectedSong;
    uint8_t selectedDiff;
    ScoreComponent playerResult;

};

}
#pragma once

//#include <iostream>
#include <vector>

namespace ECSEngine {


/*
    Represents a single note in a chart.
*/
struct ChartNote {
    double bpm;
    double subdivision;

    // parallel arrays
    std::vector<bool> lane;
    std::vector<bool> hold;
    std::vector<double> holdSubdivision;
    std::vector<double> holdLength;
    EntityID holdTargetDummies[2];
    int key = 0;

    int holdDuration = 0;
    double duration = 0;
    double totalDuration = -1;
    bool collide = false;
};

/*
    Represents the chart.
*/
struct ChartComponent {
    std::vector<ChartNote> data;
    std::vector<EntityID> laneEntity;
    std::vector<SpriteID> noteSprites; //normalblue-normalpink-holdblue-holdpink
    std::string songID;
    SpriteID noteTexID;
    int cur = 0;
    double noteDuration = 60;  // frames
    double judgeFrames = 16;

    double sleepFrame = 0;
    double curFrame = 0;

    sf::Clock musicClock;
    sf::Time nextNoteTime = sf::seconds(0);
    sf::Time prevDeltaTime = sf::seconds(0);

    sf::Time musicDelay = sf::seconds(0);
};

}  // namespace ECSEngine

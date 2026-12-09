#pragma once

//#include <iostream>
#include <vector>

namespace ECSEngine {


/*
    Represents a single note in a chart.
*/
struct ChartNote {
    float bpm;
    float subdivision;

    // parallel arrays
    std::vector<bool> lane;
    std::vector<bool> hold;
    std::vector<float> holdSubdivision;
    std::vector<float> holdLength;
    EntityID holdTargetDummies[2];
    int key = 0;

    int holdDuration = 0;
    float duration = 0;
    float totalDuration = -1;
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
    float noteDuration = 60;  // frames
    float judgeFrames = 16;

    float sleepFrame = 0;
    float curFrame = 0;

    int musicDelay = -1;
};

}  // namespace ECSEngine

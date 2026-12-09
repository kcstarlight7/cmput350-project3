#pragma once

#include <deque>

namespace ECSEngine {

/*
    JudgeComponent:
    @brief A component that handles the judgment of notes in a rhythm game. It keeps track of the
   notes, key presses, scoring information, and particle emitter for visual effects.
*/
struct JudgeComponent {
    std::deque<EntityID> notes;
    bool keydown = false;
    bool tapped = false;

    bool hold = false;
    int holdDuration;
    int holdJudgeSleep = 0;
    EntityID holdTarget = -1;
    EntityID scoreEntityID = -1;

    int judgeCool = 0;
    int judgeGood = 0;
    int judgeMiss = 0;
    
    unsigned int key;

    EntityID particleEmitter = -1;
};

}  // namespace ECSEngine

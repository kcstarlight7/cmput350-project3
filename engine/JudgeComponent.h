#pragma once

#include <deque>

namespace ECSEngine {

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

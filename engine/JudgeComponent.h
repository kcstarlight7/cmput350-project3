#pragma once

#include <deque>

namespace ECSEngine {

struct JudgeComponent {
    std::deque<EntityID> notes;
    bool keydown = false;
    bool tapped = false;

    bool hold = false;
    int holdDuration;
    EntityID holdTarget = -1;
    
    unsigned int key;
};

}  // namespace ECSEngine

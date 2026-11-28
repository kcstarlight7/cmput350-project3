#pragma once

#include <deque>

namespace ECSEngine {

struct JudgeComponent {
    std::deque<EntityID> notes;
    bool keydown = false;
    bool tapped = false;
    unsigned int key;
};

}  // namespace ECSEngine

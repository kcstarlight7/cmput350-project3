#pragma once

#include <set>

namespace ECSEngine {

struct JudgeComponent {
    std::set<EntityID> notes;
    bool keydown = false;
    unsigned int key;
};

}  // namespace ECSEngine

#pragma once

#include <deque>

namespace ECSEngine {

// given to every spawned particle to keep track of lifetime and owner
struct ParticleData {
    int lifetime; // frames
    EntityID owner;  // the entity that spawned this particle
};

/*
    ParticleComponent:
    @brief A component that defines the properties of a particle emitter. It specifies the behavior
   of the particles, such as their lifetime, velocity, color, and emission angle. It also keeps
   track of the number of particles spawned by the emitter.
*/
struct ParticleComponent {
    ParticleComponent(float radius, int lifetime, int limit, float angle, float variation, float vMin, float vMax, float interval, sf::Color color)
        : radius(radius),
          lifetime(lifetime),
          limit(limit),
          angle(angle),
          variation(variation),
          vMin(vMin),
          vMax(vMax),
          interval(interval),
          color(color) {}

    float radius;
    int lifetime; // frames
    int limit = 100;
    float angle = -1; // -1 = 360, else at single direction
    float variation = 0;  // variation of angle, 0 = no variation, 1 = full variation
    float vMin = 1; // min velocity
    float vMax = 5; // max velocity
    float interval = 0; // frames of interval
    sf::Color color = sf::Color::White;  // color of the particle
    float emitterDuration = 0;          // duration of the emitter, -1 = infinite

    // internals
    float curInterval = 0;  // current interval counter
    SpriteID spriteID = -1;  // sprite ID for the particle
    int parCount = 0;        // keep track of particles spawned by own emitter
};

}  // namespace ECSEngine

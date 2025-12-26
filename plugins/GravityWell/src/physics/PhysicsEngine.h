#pragma once
#include "Particle.h"
#include "Attractor.h"
#include <array>
#include <functional>

namespace gravwell {

constexpr int MAX_PARTICLES = 8;
constexpr int MAX_ATTRACTORS = 7;

class PhysicsEngine {
public:
    PhysicsEngine();

    void setGravity(float g) { gravity = g; }
    void setDamping(float d) { damping = d; }
    void setActiveParticles(int n);

    void step(float dt);
    void reset();
    void randomize();

    // Callback when particle crosses attractor threshold
    using NoteCallback = std::function<void(int particleIdx, int attractorIdx, float velocity)>;
    void setNoteCallback(NoteCallback cb) { noteCallback = cb; }

    const std::array<Particle, MAX_PARTICLES>& getParticles() const { return particles; }
    const std::array<Attractor, MAX_ATTRACTORS>& getAttractors() const { return attractors; }

    void setupAttractorsForScale();  // Position attractors in circle

private:
    std::array<Particle, MAX_PARTICLES> particles;
    std::array<Attractor, MAX_ATTRACTORS> attractors;

    float gravity = 1.0f;
    float damping = 0.01f;
    int activeParticleCount = 4;

    NoteCallback noteCallback;
    std::array<int, MAX_PARTICLES> lastClosestAttractor;

    Vec2 computeAcceleration(const Particle& p) const;
    void rk4Step(Particle& p, float dt);
    void checkAttractorProximity();
};

} // namespace gravwell

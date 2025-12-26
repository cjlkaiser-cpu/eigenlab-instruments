#include "PhysicsEngine.h"
#include <cmath>
#include <random>
#include <algorithm>

namespace gravwell {

PhysicsEngine::PhysicsEngine() {
    lastClosestAttractor.fill(-1);
    setupAttractorsForScale();
    randomize();
}

void PhysicsEngine::setupAttractorsForScale() {
    // Position 7 attractors in a circle (one per scale degree)
    float radius = 0.7f;
    for (int i = 0; i < MAX_ATTRACTORS; ++i) {
        float angle = static_cast<float>(i) * 2.0f * 3.14159f / MAX_ATTRACTORS;
        attractors[i].position = {radius * std::cos(angle), radius * std::sin(angle)};
        attractors[i].scaleIndex = i;
        attractors[i].mass = 100.0f;
        attractors[i].active = true;
    }
}

void PhysicsEngine::setActiveParticles(int n) {
    activeParticleCount = std::clamp(n, 1, MAX_PARTICLES);
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        particles[i].active = (i < activeParticleCount);
    }
}

Vec2 PhysicsEngine::computeAcceleration(const Particle& p) const {
    Vec2 totalForce{0.0f, 0.0f};

    for (const auto& att : attractors) {
        if (att.active) {
            Vec2 f = att.forceOn(p, gravity);
            totalForce = totalForce + f;
        }
    }

    // Add damping
    totalForce = totalForce - p.velocity * damping;

    return totalForce * (1.0f / p.mass);
}

void PhysicsEngine::rk4Step(Particle& p, float dt) {
    // RK4 integration
    Vec2 k1v = computeAcceleration(p) * dt;
    Vec2 k1x = p.velocity * dt;

    Particle temp = p;
    temp.position = p.position + k1x * 0.5f;
    temp.velocity = p.velocity + k1v * 0.5f;
    Vec2 k2v = computeAcceleration(temp) * dt;
    Vec2 k2x = temp.velocity * dt;

    temp.position = p.position + k2x * 0.5f;
    temp.velocity = p.velocity + k2v * 0.5f;
    Vec2 k3v = computeAcceleration(temp) * dt;
    Vec2 k3x = temp.velocity * dt;

    temp.position = p.position + k3x;
    temp.velocity = p.velocity + k3v;
    Vec2 k4v = computeAcceleration(temp) * dt;
    Vec2 k4x = temp.velocity * dt;

    p.velocity = p.velocity + (k1v + k2v * 2.0f + k3v * 2.0f + k4v) * (1.0f / 6.0f);
    p.position = p.position + (k1x + k2x * 2.0f + k3x * 2.0f + k4x) * (1.0f / 6.0f);

    // Boundary wrap
    if (p.position.x > 1.0f) p.position.x -= 2.0f;
    if (p.position.x < -1.0f) p.position.x += 2.0f;
    if (p.position.y > 1.0f) p.position.y -= 2.0f;
    if (p.position.y < -1.0f) p.position.y += 2.0f;
}

void PhysicsEngine::step(float dt) {
    for (int i = 0; i < activeParticleCount; ++i) {
        if (particles[i].active) {
            rk4Step(particles[i], dt);
            particles[i].updateTrail();
        }
    }
    checkAttractorProximity();
}

void PhysicsEngine::checkAttractorProximity() {
    constexpr float TRIGGER_RADIUS = 0.15f;

    for (int pi = 0; pi < activeParticleCount; ++pi) {
        if (!particles[pi].active) continue;

        int closest = -1;
        float closestDist = 999.0f;

        for (int ai = 0; ai < MAX_ATTRACTORS; ++ai) {
            if (!attractors[ai].active) continue;
            float dist = (particles[pi].position - attractors[ai].position).length();
            if (dist < closestDist) {
                closestDist = dist;
                closest = ai;
            }
        }

        // Trigger note if crossed into new attractor zone
        if (closest != lastClosestAttractor[pi] && closestDist < TRIGGER_RADIUS) {
            if (noteCallback) {
                float vel = std::min(particles[pi].velocity.length() * 2.0f, 1.0f);
                noteCallback(pi, closest, vel);
            }
        }
        lastClosestAttractor[pi] = closest;
    }
}

void PhysicsEngine::randomize() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> posDist(-0.5f, 0.5f);
    std::uniform_real_distribution<float> velDist(-0.3f, 0.3f);

    for (int i = 0; i < MAX_PARTICLES; ++i) {
        particles[i].position = {posDist(gen), posDist(gen)};
        particles[i].velocity = {velDist(gen), velDist(gen)};
        particles[i].active = (i < activeParticleCount);
    }
}

void PhysicsEngine::reset() {
    for (auto& p : particles) {
        p.position = {0.0f, 0.0f};
        p.velocity = {0.0f, 0.0f};
    }
    lastClosestAttractor.fill(-1);
}

} // namespace gravwell

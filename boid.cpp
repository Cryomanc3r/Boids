#include "boid.h"
#include "logger.h"
#include <cstdlib>
#include <algorithm>
#include <GL/glut.h> 

Boid::Boid(const Vector3& pos, const Vector3& vel) 
    : position(pos), velocity(vel), acceleration(0, 0, 0), 
      smoothedAcceleration(0, 0, 0), wingAngle(0), flapSpeed(0) {

    flapSpeed = 3.5f + (rand() % 6); // 3.5 - 8.5 (valores do exemplo)
    
    Logger::debug("Boid criado em (" + std::to_string(pos.x) + ", " + 
                 std::to_string(pos.y) + ", " + std::to_string(pos.z) + 
                 ") com flapSpeed: " + std::to_string(flapSpeed));
}

void Boid::update(float deltaTime) {
    smoothedAcceleration = smoothedAcceleration * 0.7f + acceleration * 0.3f;
    velocity = velocity + acceleration * deltaTime;
    position = position + velocity * deltaTime;
    updateWing();
    acceleration = Vector3(0, 0, 0);
}

void Boid::updateWing() {

    float currentTime = glutGet(GLUT_ELAPSED_TIME) * 0.001f; // Converter para segundos
    wingAngle = sin(currentTime * flapSpeed) * 45.0f;

    float speedFactor = std::min(velocity.length() / 10.0f, 1.5f);
    float adjustedFlapSpeed = flapSpeed * (1.0f + speedFactor * 0.3f);
    
    wingAngle = sin(currentTime * adjustedFlapSpeed) * 45.0f;
}


Vector3 Boid::separationRule(const std::vector<Boid>& boids, float separationDistance) const {
    Vector3 steer(0, 0, 0);
    int count = 0;
    
    for (const auto& other : boids) {
        Vector3 diff = position - other.position;
        float dist = diff.length();
        
        if (dist > 0 && dist < separationDistance) {
            steer = steer + diff.normalized() * (1.0f / dist);
            count++;
        }
    }
    
    return count > 0 ? steer * (1.0f / count) : steer;
}

Vector3 Boid::cohesionRule(const std::vector<Boid>& boids, float neighborDistance) const {
    Vector3 center(0, 0, 0);
    int count = 0;
    
    for (const auto& other : boids) {
        float dist = (position - other.position).length();
        if (dist < neighborDistance) {
            center = center + other.position;
            count++;
        }
    }
    
    return count > 0 ? (center * (1.0f / count) - position).normalized() : Vector3(0, 0, 0);
}

Vector3 Boid::alignmentRule(const std::vector<Boid>& boids, float neighborDistance) const {
    Vector3 avgVelocity(0, 0, 0);
    int count = 0;
    
    for (const auto& other : boids) {
        float dist = (position - other.position).length();
        if (dist < neighborDistance) {
            avgVelocity = avgVelocity + other.velocity;
            count++;
        }
    }
    
    return count > 0 ? avgVelocity.normalized() : Vector3(0, 0, 0);
}

Vector3 Boid::targetRule(const Vector3& targetPosition) const {
    return (targetPosition - position).normalized();
}

void Boid::applyRules(const std::vector<Boid>& boids, const Vector3& targetPosition, 
                     float separationWeight, float cohesionWeight, 
                     float alignmentWeight, float targetWeight,
                     float separationDistance, float neighborDistance) {
    
    acceleration = acceleration + separationRule(boids, separationDistance) * separationWeight;
    acceleration = acceleration + cohesionRule(boids, neighborDistance) * cohesionWeight;
    acceleration = acceleration + alignmentRule(boids, neighborDistance) * alignmentWeight;
    acceleration = acceleration + targetRule(targetPosition) * targetWeight;
}

void Boid::limitVelocity(float maxSpeed) {
    float speed = velocity.length();
    if (speed > maxSpeed) {
        velocity = velocity * (maxSpeed / speed);
    }
}
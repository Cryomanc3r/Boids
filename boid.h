#ifndef BOID_H
#define BOID_H

#include "vector3.h"
#include <vector>

class Boid {
private:
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
    Vector3 smoothedAcceleration;
    float wingAngle;
    float flapSpeed;  // Sistema do passaro.cpp - velocidade constante do batimento
    
public:
    Boid(const Vector3& pos, const Vector3& vel);
    
    // Getters
    Vector3 getPosition() const { return position; }
    Vector3 getVelocity() const { return velocity; }
    Vector3 getAcceleration() const { return acceleration; }
    Vector3 getSmoothedAcceleration() const { return smoothedAcceleration; }
    float getWingAngle() const { return wingAngle; }
    float getFlapSpeed() const { return flapSpeed; }
    
    // Setters
    void setPosition(const Vector3& pos) { position = pos; }
    void setVelocity(const Vector3& vel) { velocity = vel; }
    void setAcceleration(const Vector3& acc) { acceleration = acc; }
    void setFlapSpeed(float speed) { flapSpeed = speed; }
    
    void update(float deltaTime);
    void updateWing();
    
    // Regras de comportamento
    void applyRules(const std::vector<Boid>& boids, const Vector3& targetPosition, 
                   float separationWeight, float cohesionWeight, 
                   float alignmentWeight, float targetWeight,
                   float separationDistance, float neighborDistance);
    
    void limitVelocity(float maxSpeed);

private:
    // Regras internas
    Vector3 separationRule(const std::vector<Boid>& boids, float separationDistance) const;
    Vector3 cohesionRule(const std::vector<Boid>& boids, float neighborDistance) const;
    Vector3 alignmentRule(const std::vector<Boid>& boids, float neighborDistance) const;
    Vector3 targetRule(const Vector3& targetPosition) const;
};

#endif
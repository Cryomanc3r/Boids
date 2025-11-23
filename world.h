#ifndef WORLD_H
#define WORLD_H

#include "vector3.h"
#include "boid.h"
#include <vector>

class World {
private:
    std::vector<Boid> boids;
    Vector3 targetBoid;
    Vector3 targetVelocity;
    Vector3 obstaclePosition;
    
    // Configurações do mundo
    const float worldSize;
    const float towerHeight;
    const float towerRadius;
    const float obstacleSize;
    
    // Parâmetros de comportamento
    float separationWeight;
    float cohesionWeight;
    float alignmentWeight;
    float targetWeight;
    const float separationDistance;
    const float neighborDistance;
    const float maxBoidSpeed;
    const float maxTargetSpeed;
    
    bool intensePursuitMode; //Modo de perseguição intensa
    
public:
    World(float size = 100.0f);
    
    void initializeBoids(int initialCount);
    void update(float deltaTime);
    void addBoid();
    void removeBoid();
    void toggleIntensePursuit(); // Alterna modo de perseguição
    
    // Getters
    const std::vector<Boid>& getBoids() const { return boids; }
    Vector3 getTargetBoid() const { return targetBoid; }
    Vector3 getTargetVelocity() const { return targetVelocity; }
    Vector3 getObstaclePosition() const { return obstaclePosition; }
    float getWorldSize() const { return worldSize; }
    float getTowerHeight() const { return towerHeight; }
    float getTowerRadius() const { return towerRadius; }
    float getObstacleSize() const { return obstacleSize; }
    int getBoidCount() const { return boids.size(); }
    bool getIntensePursuitMode() const { return intensePursuitMode; }
    
    void adjustTargetVelocity(float dx, float dy, float dz);

private:
    void keepInBounds(Vector3& position);
    void keepBoidInBounds(Boid& boid);
    void avoidTower(Boid& boid);
    void avoidGround(Boid& boid);
    void avoidWalls(Boid& boid);
    void avoidObstacle(Boid& boid);
    Vector3 getRandomPositionNearTarget() const;
    Vector3 getRandomVelocity() const;
};

#endif
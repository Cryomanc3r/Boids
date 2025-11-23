#include "world.h"
#include "logger.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

World::World(float size) 
    : worldSize(size), towerHeight(20.0f), towerRadius(5.0f), obstacleSize(8.0f),
      separationWeight(1.5f), cohesionWeight(1.0f), alignmentWeight(1.0f), targetWeight(1.0f),
      separationDistance(5.0f), neighborDistance(15.0f), maxBoidSpeed(15.0f), maxTargetSpeed(10.0f),
      intensePursuitMode(false) {
    
    srand(time(nullptr));
    
    obstaclePosition = Vector3(-30, 0, -30);
    
    Logger::info("Mundo criado com tamanho: " + std::to_string(worldSize));
}

void World::toggleIntensePursuit() {
    intensePursuitMode = !intensePursuitMode;
    
    if (intensePursuitMode) {
        // Modo intenso: mais foco no alvo, menos nas outras regras
        targetWeight = 8.0f; // Intensidade pode ser ajustada aqui!
        cohesionWeight = 0.8f;
        alignmentWeight = 0.8f;
        separationWeight = 1.2f;
        Logger::info("Modo de perseguição intensa ATIVADO");
    } else {
        // Modo normal
        targetWeight = 1.0f;
        cohesionWeight = 1.0f;
        alignmentWeight = 1.0f;
        separationWeight = 1.5f;
        Logger::info("Modo de perseguição intensa DESATIVADO");
    }
}

void World::initializeBoids(int initialCount) {
    boids.clear();
    for (int i = 0; i < initialCount; i++) {
        boids.push_back(Boid(getRandomPositionNearTarget(), getRandomVelocity()));
    }
    Logger::info("Inicializados " + std::to_string(initialCount) + " boids");
}

void World::update(float deltaTime) {
    // Atualizar boid alvo
    targetBoid = targetBoid + targetVelocity * deltaTime;
    keepInBounds(targetBoid);
    targetBoid.y = std::max(2.0f, std::min(targetBoid.y, worldSize/2));
    
    // Atualizar cada boid
    for (auto& boid : boids) {
        boid.applyRules(boids, targetBoid, separationWeight, cohesionWeight, 
                       alignmentWeight, targetWeight, separationDistance, neighborDistance);
        
        // Aplicar comportamentos de evasão
        avoidWalls(boid);
        avoidGround(boid);
        avoidTower(boid);
        avoidObstacle(boid);
        
        boid.limitVelocity(maxBoidSpeed);
        boid.update(deltaTime);
        keepBoidInBounds(boid);
    }
}


void World::addBoid() {
    if (boids.size() < 100) {
        boids.push_back(Boid(getRandomPositionNearTarget(), getRandomVelocity()));
        Logger::info("Boid adicionado. Total: " + std::to_string(boids.size()));
    } else {
        Logger::warning("Limite máximo de boids atingido (100)");
    }
}

void World::removeBoid() {
    if (boids.size() > 1) {
        boids.pop_back();
        Logger::info("Boid removido. Total: " + std::to_string(boids.size()));
    } else {
        Logger::warning("Não é possível remover o último boid");
    }
}

void World::adjustTargetVelocity(float dx, float dy, float dz) {
    targetVelocity.x += dx;
    targetVelocity.y += dy;
    targetVelocity.z += dz;
    
    // Limitar velocidade do alvo
    float speed = targetVelocity.length();
    if (speed > maxTargetSpeed) {
        targetVelocity = targetVelocity * (maxTargetSpeed / speed);
    }
}

void World::keepInBounds(Vector3& position) {
    position.x = std::max(-worldSize/2, std::min(position.x, worldSize/2));
    position.z = std::max(-worldSize/2, std::min(position.z, worldSize/2));
}

void World::keepBoidInBounds(Boid& boid) {
    Vector3 pos = boid.getPosition();
    Vector3 vel = boid.getVelocity();
    bool adjusted = false;
    
    // Limites horizontais
    if (pos.x < -worldSize/2 || pos.x > worldSize/2 || 
        pos.z < -worldSize/2 || pos.z > worldSize/2) {
        keepInBounds(pos);
        adjusted = true;
    }
    
    // Limites verticais
    const float minHeight = 2.0f;
    const float maxHeight = worldSize/2;
    
    if (pos.y < minHeight) {
        pos.y = minHeight;
        if (vel.y < 0) vel.y = -vel.y * 0.3f;
        adjusted = true;
    } else if (pos.y > maxHeight) {
        pos.y = maxHeight;
        if (vel.y > 0) vel.y = -vel.y * 0.3f;
        adjusted = true;
    }
    
    if (adjusted) {
        boid.setPosition(pos);
        boid.setVelocity(vel);
    }
}

void World::avoidGround(Boid& boid) {
    Vector3 pos = boid.getPosition();
    Vector3 vel = boid.getVelocity();
    
    const float groundLevel = 2.0f;
    const float safeHeight = 5.0f;
    const float avoidanceStrength = 15.0f;
    
    if (pos.y < groundLevel) {
        float pushForce = (groundLevel - pos.y) * avoidanceStrength;
        boid.setAcceleration(boid.getAcceleration() + Vector3(0, pushForce, 0));
        
        if (vel.y < 0) {
            boid.setVelocity(Vector3(vel.x, -vel.y * 0.5f, vel.z));
        }
    } else if (pos.y < safeHeight && vel.y < -2.0f) {
        float liftForce = (safeHeight - pos.y) * avoidanceStrength * 0.5f;
        boid.setAcceleration(boid.getAcceleration() + Vector3(0, liftForce, 0));
    }
}

void World::avoidTower(Boid& boid) {
    Vector3 boidPos = boid.getPosition();
    Vector3 toBoid = boidPos - Vector3(0, 0, 0);
    
    float horizontalDist = sqrt(toBoid.x * toBoid.x + toBoid.z * toBoid.z);
    float safeDistance = towerRadius + 3.0f;
    
    if (horizontalDist < safeDistance && boidPos.y < towerHeight * 1.2f) {
        Vector3 avoidanceDir = Vector3(toBoid.x, 0, toBoid.z).normalized();
        float avoidanceForce = (safeDistance - horizontalDist) / safeDistance * 20.0f;
        avoidanceForce = std::max(5.0f, std::min(20.0f, avoidanceForce));
        
        boid.setAcceleration(boid.getAcceleration() + avoidanceDir * avoidanceForce);
        
        if (horizontalDist < towerRadius + 1.0f) {
            boid.setAcceleration(boid.getAcceleration() + Vector3(0, 10.0f, 0));
        }
    }
}

void World::avoidWalls(Boid& boid) {
    Vector3 pos = boid.getPosition();
    Vector3 vel = boid.getVelocity();
    
    float wallSafeDistance = 15.0f;
    float wallAvoidanceStrength = 8.0f;
    
    Vector3 avoidanceForce(0, 0, 0);
    
    if (pos.x < -worldSize/2 + wallSafeDistance) {
        float distanceFactor = 1.0f - (pos.x + worldSize/2) / wallSafeDistance;
        avoidanceForce.x += distanceFactor * wallAvoidanceStrength;
    }
    else if (pos.x > worldSize/2 - wallSafeDistance) {
        float distanceFactor = 1.0f - (worldSize/2 - pos.x) / wallSafeDistance;
        avoidanceForce.x -= distanceFactor * wallAvoidanceStrength;
    }
    
    if (pos.z < -worldSize/2 + wallSafeDistance) {
        float distanceFactor = 1.0f - (pos.z + worldSize/2) / wallSafeDistance;
        avoidanceForce.z += distanceFactor * wallAvoidanceStrength;
    }
    else if (pos.z > worldSize/2 - wallSafeDistance) {
        float distanceFactor = 1.0f - (worldSize/2 - pos.z) / wallSafeDistance;
        avoidanceForce.z -= distanceFactor * wallAvoidanceStrength;
    }
    
    if (avoidanceForce.length() > 0.1f) {
        boid.setAcceleration(boid.getAcceleration() + avoidanceForce);
    }
    
    float emergencyDistance = 5.0f;
    Vector3 emergencyForce(0, 0, 0);
    
    if (pos.x < -worldSize/2 + emergencyDistance) {
        emergencyForce.x += 12.0f;
    }
    else if (pos.x > worldSize/2 - emergencyDistance) {
        emergencyForce.x -= 12.0f;
    }
    
    if (pos.z < -worldSize/2 + emergencyDistance) {
        emergencyForce.z += 12.0f;
    }
    else if (pos.z > worldSize/2 - emergencyDistance) {
        emergencyForce.z -= 12.0f;
    }
    
    if (emergencyForce.length() > 0.1f) {
        boid.setAcceleration(boid.getAcceleration() + emergencyForce);
        
        if (vel.length() > 0.1f) {
            Vector3 newVel = vel + emergencyForce * 0.5f;
            newVel.normalize();
            boid.setVelocity(newVel * vel.length());
        }
    }
}

void World::avoidObstacle(Boid& boid) {
    Vector3 boidPos = boid.getPosition();
    Vector3 toObstacle = boidPos - getObstaclePosition();
    float dist = toObstacle.length();
    
    float safeDistance = obstacleSize + 5.0f;
    
    if (dist < safeDistance) {
        Vector3 avoidanceDir = toObstacle.normalized();
        float avoidanceForce = (safeDistance - dist) / safeDistance * 25.0f;
        avoidanceForce = std::max(8.0f, std::min(25.0f, avoidanceForce));
        
        boid.setAcceleration(boid.getAcceleration() + avoidanceDir * avoidanceForce);
        
        // Se muito perto, empurrar para longe mais fortemente
        if (dist < obstacleSize + 2.0f) {
            boid.setAcceleration(boid.getAcceleration() + avoidanceDir * 15.0f);
        }
        
        Logger::debug("Boid evitando obstáculo - dist: " + std::to_string(dist));
    }
}

Vector3 World::getRandomPositionNearTarget() const {
    return Vector3(
        targetBoid.x + (rand() % 20 - 10),
        targetBoid.y + (rand() % 10),
        targetBoid.z + (rand() % 20 - 10)
    );
}

Vector3 World::getRandomVelocity() const {
    return Vector3(
        (rand() % 10 - 5.0f) * 0.5f,
        0,
        (rand() % 10 - 5.0f) * 0.5f
    );
}
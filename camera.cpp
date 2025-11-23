#include "camera.h"
#include "logger.h"
#include <GL/glut.h>

Camera::Camera() : currentView(TOWER_VIEW) {
    Logger::info("Câmera inicializada no modo Torre");
}

void Camera::setViewMode(ViewMode mode) {
    ViewMode oldMode = currentView;
    currentView = mode;
    
    std::string modeNames[] = {"Torre", "Seguir", "Lateral", "Superior"};
    Logger::info("Câmera alterada de " + modeNames[oldMode] + " para " + modeNames[mode]);
}

std::string Camera::getViewModeName() const {
    switch(currentView) {
        case TOWER_VIEW: return "Torre";
        case FOLLOW_VIEW: return "Seguir";
        case SIDE_VIEW: return "Lateral";
        case TOP_VIEW: return "Superior";
        default: return "Desconhecido";
    }
}

void Camera::calculateBoidCenter(const std::vector<Boid>& boids) {
    boidCenter = Vector3(0, 0, 0);
    if (boids.empty()) return;
    
    for (const auto& boid : boids) {
        boidCenter = boidCenter + boid.getPosition();
    }
    boidCenter = boidCenter / boids.size();
}

void Camera::calculateBoidAverageVelocity(const std::vector<Boid>& boids) {
    boidAverageVelocity = Vector3(0, 0, 0);
    if (boids.empty()) return;
    
    for (const auto& boid : boids) {
        boidAverageVelocity = boidAverageVelocity + boid.getVelocity();
    }
    boidAverageVelocity = boidAverageVelocity / boids.size();
}

void Camera::setupCamera(const std::vector<Boid>& boids, float towerHeight, float worldSize) {
    calculateBoidCenter(boids);
    calculateBoidAverageVelocity(boids);
    
    // Vetor up sempre perpendicular ao plano do chão (eixo Y)
    Vector3 upVector(0, 1, 0);
    
    switch (currentView) {
        case TOWER_VIEW:
            // Posicionar câmera na PLATAFORMA da torre, não no topo
            gluLookAt(30, towerHeight * 1.1f, 0,   // Na plataforma de observação
                      boidCenter.x, boidCenter.y, boidCenter.z,
                      0, 1, 0);
            break;
            
        case FOLLOW_VIEW: {
            // MODO 2: Atrás do bando, à uma distância fixa
            if (!boids.empty()) {
                // Usa a velocidade média do bando para determinar a direção
                Vector3 flockDirection = boidAverageVelocity;
                if (flockDirection.length() < 0.1f) {
                    flockDirection = Vector3(0, 0, 1); // Direção padrão se parado
                }
                flockDirection.normalize();
                
                // Posição da câmera: atrás do centro do bando
                float followDistance = 40.0f;
                Vector3 eyePosition = boidCenter - flockDirection * followDistance;
                eyePosition.y += 8.0f; // Levanta um pouco a câmera
                
                // Direção: do olho para o centro do bando
                Vector3 lookAtPoint = boidCenter;
                
                gluLookAt(eyePosition.x, eyePosition.y, eyePosition.z,
                          lookAtPoint.x, lookAtPoint.y, lookAtPoint.z,
                          upVector.x, upVector.y, upVector.z);
            }
            break;
        }
            
        case SIDE_VIEW: {
            // MODO 3: Perpendicular ao vetor velocidade do bando, paralelo ao plano do chão
            if (!boids.empty() && boidAverageVelocity.length() > 0.1f) {
                Vector3 flockDirection = boidAverageVelocity.normalized();
                
                // Vetor perpendicular à direção do bando (lateral)
                Vector3 sideDirection = Vector3::cross(flockDirection, upVector);
                sideDirection.normalize();
                
                // Posição da câmera: lateral ao bando
                float sideDistance = 20.0f;
                Vector3 eyePosition = boidCenter + sideDirection * sideDistance;
                eyePosition.y = boidCenter.y + 5.0f; // Manter altura similar ao bando
                
                // Direção: do olho para o centro do bando
                Vector3 lookAtPoint = boidCenter;
                
                gluLookAt(eyePosition.x, eyePosition.y, eyePosition.z,
                          lookAtPoint.x, lookAtPoint.y, lookAtPoint.z,
                          upVector.x, upVector.y, upVector.z);
            }
            break;
        }
            
        case TOP_VIEW: {
            // MODO 4: Vista superior, perpendicular à torre, bastante distante
            float topDistance = worldSize * 2.0f;
            Vector3 eyePosition(0, topDistance, 0);
            
            // Direção: de cima para baixo
            Vector3 lookAtPoint(0, 0, 0);
            
            // Ajustar o vetor up para manter orientação correta
            Vector3 topUpVector(0, 0, -1); // Para vista superior
            
            gluLookAt(eyePosition.x, eyePosition.y, eyePosition.z,
                      lookAtPoint.x, lookAtPoint.y, lookAtPoint.z,
                      topUpVector.x, topUpVector.y, topUpVector.z);
            break;
        }
    }
}

void Camera::setupProjection(int windowWidth, int windowHeight) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float fov = (currentView == TOP_VIEW) ? 30.0f : 60.0f;
    gluPerspective(fov, (float)windowWidth/windowHeight, 0.1f, 500.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
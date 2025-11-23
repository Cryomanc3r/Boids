#ifndef CAMERA_H
#define CAMERA_H

#include "vector3.h"
#include <vector>
#include "boid.h"

enum ViewMode { 
    TOWER_VIEW,      // Olho no alto da torre
    FOLLOW_VIEW,     // Atrás do bando
    SIDE_VIEW,       // Perpendicular à velocidade do bando
    TOP_VIEW         // Vista superior
};

class Camera {
private:
    ViewMode currentView;
    Vector3 boidCenter;
    Vector3 boidAverageVelocity;
    
    void calculateBoidCenter(const std::vector<Boid>& boids);
    void calculateBoidAverageVelocity(const std::vector<Boid>& boids);
    
public:
    Camera();
    
    void setViewMode(ViewMode mode);
    ViewMode getViewMode() const { return currentView; }
    std::string getViewModeName() const;
    
    void setupCamera(const std::vector<Boid>& boids, float towerHeight, float worldSize);
    void setupProjection(int windowWidth, int windowHeight);
};

#endif
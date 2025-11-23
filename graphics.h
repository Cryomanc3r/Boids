#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "world.h"
#include "camera.h"

class Graphics {
private:
    World& world;
    Camera& camera;
    bool fogEnabled;
    
public:
    Graphics(World& w, Camera& c) : world(w), camera(c), fogEnabled(false) {}
    
    void initialize();
    void drawScene();
    void drawGround();
    void drawTower();
    void drawBoid(const Boid& boid);
    void drawBoidShadow(const Boid& boid);
    void drawTargetBoid();
    void drawObstacle();
    void setupLighting();
    void toggleFog();
    
private:
    void drawPyramid();
    void drawPyramid(float w, float h, float r, float g, float b);
    void drawGroundGrid();
    void setupFog();
};

#endif
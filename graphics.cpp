#include "graphics.h"
#include "logger.h"
#include <GL/glut.h>
#include <cmath>

void Graphics::initialize() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    
    GLfloat lightPos[] = {world.getWorldSize()/2, world.getWorldSize(), world.getWorldSize()/2, 1.0f};
    GLfloat lightAmbient[] = {0.3f, 0.3f, 0.3f, 1.0f};
    GLfloat lightDiffuse[] = {0.7f, 0.7f, 0.7f, 1.0f};
    
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    
    Logger::info("Sistema gráfico inicializado");
}

void Graphics::toggleFog() {
    fogEnabled = !fogEnabled;
    if (fogEnabled) {
        setupFog();
        Logger::info("Neblina ativada");
    } else {
        glDisable(GL_FOG);
        Logger::info("Neblina desativada");
    }
}

void Graphics::setupFog() {
    glEnable(GL_FOG);
    
    // Configurações da neblina
    GLfloat fogColor[4] = {0.7f, 0.8f, 0.9f, 1.0f};
    
    glFogi(GL_FOG_MODE, GL_LINEAR);    
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogf(GL_FOG_DENSITY, 0.05f);
    glFogf(GL_FOG_START, 20.0f);
    glFogf(GL_FOG_END, 80.0f);
    glHint(GL_FOG_HINT, GL_NICEST);
}

void Graphics::drawScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    camera.setupProjection(800, 600);
    camera.setupCamera(world.getBoids(), world.getTowerHeight(), world.getWorldSize());
    setupLighting();
    
    if (fogEnabled) {
        setupFog();
    }
    
    if (camera.getViewMode() == TOP_VIEW) {
        drawGroundGrid();
    }
    
    drawGround();
    drawTower();
    drawObstacle();
    drawTargetBoid();
    
    // Desenhar sombras
    for (const auto& boid : world.getBoids()) {
        drawBoidShadow(boid);
    }
    
    // Desenhar boids
    for (const auto& boid : world.getBoids()) {
        drawBoid(boid);
    }
}

void Graphics::drawGround() {
    float worldSize = world.getWorldSize();
    
    glColor3f(0.3f, 0.5f, 0.3f);
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glVertex3f(-worldSize/2, 0, -worldSize/2);
    glVertex3f(worldSize/2, 0, -worldSize/2);
    glVertex3f(worldSize/2, 0, worldSize/2);
    glVertex3f(-worldSize/2, 0, worldSize/2);
    glEnd();
}

void Graphics::drawGroundGrid() {
    float worldSize = world.getWorldSize();
    float gridSize = worldSize / 10.0f;
    
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_LINES);
    
    for (float x = -worldSize/2; x <= worldSize/2; x += gridSize) {
        glVertex3f(x, 0.1f, -worldSize/2);
        glVertex3f(x, 0.1f, worldSize/2);
    }
    
    for (float z = -worldSize/2; z <= worldSize/2; z += gridSize) {
        glVertex3f(-worldSize/2, 0.1f, z);
        glVertex3f(worldSize/2, 0.1f, z);
    }
    
    glEnd();
}

void Graphics::drawTower() {
    float towerHeight = world.getTowerHeight();
    float towerRadius = world.getTowerRadius();
    
    glColor3f(0.6f, 0.6f, 0.6f);
    
    // Base da torre
    glPushMatrix();
    glTranslatef(0, 0, 0);
    glRotatef(-90, 1, 0, 0);
    GLUquadric* quadric = gluNewQuadric();
    gluCylinder(quadric, towerRadius, towerRadius, towerHeight, 20, 20);
    gluDeleteQuadric(quadric);
    glPopMatrix();
    
    // Topo da torre
    glPushMatrix();
    glTranslatef(0, towerHeight, 0);
    glRotatef(-90, 1, 0, 0);
    quadric = gluNewQuadric();
    gluCylinder(quadric, towerRadius, 0.1f, towerHeight * 0.3f, 20, 20);
    gluDeleteQuadric(quadric);
    glPopMatrix();
    
    // Base circular no chão
    glPushMatrix();
    glTranslatef(0, 0, 0);
    glRotatef(-90, 1, 0, 0);
    quadric = gluNewQuadric();
    gluDisk(quadric, 0, towerRadius * 1.1f, 20, 1);
    gluDeleteQuadric(quadric);
    glPopMatrix();
}

// Sombra do boid no chão
void Graphics::drawBoidShadow(const Boid& boid) {
    glPushMatrix();
    
    Vector3 pos = boid.getPosition();
    
    // Posicionar a sombra no chão (y = 0.1 para evitar z-fighting)
    glTranslatef(pos.x, 0.01f, pos.z);
    
    // Projeção paralela simples - manter a orientação do boid mas achatar no chão
    Vector3 vel = boid.getVelocity();
    if (vel.length() > 0.1f) {
        Vector3 dir = vel.normalized();
        
        // Manter apenas a rotação horizontal (yaw)
        float angle = atan2(dir.x, dir.z) * 180.0f / M_PI;
        glRotatef(angle, 0, 1, 0);
    }
    
    // Parâmetros da sombra
    float shadowSize = 0.5f;
    float shadowAlpha = 0.2f;

    glDisable(GL_LIGHTING);
    glColor4f(0.11f, 0.11f, 0.11f, shadowAlpha);
    
    // Desenhar sombra
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f); // Centro
    
    // Criar um círculo com vários segmentos
    int segments = 12;
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        float x = cos(angle) * shadowSize;
        float z = sin(angle) * shadowSize * 0.7f; // Elongação na direção do movimento
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    // Re-habilitar iluminação
    glEnable(GL_LIGHTING);
    
    glPopMatrix();
}

void Graphics::drawPyramid(float w, float h, float r, float g, float b) {
    glBegin(GL_TRIANGLES);
        // Face 1
        glColor3f(r, g, b);
        glVertex3f(0.0f, h, 0.0f);
        glVertex3f(-w, 0.0f, w);
        glVertex3f(w, 0.0f, w);

        // Face 2
        glColor3f(r * 0.9f, g * 0.9f, b * 0.9f);
        glVertex3f(0.0f, h, 0.0f);
        glVertex3f(w, 0.0f, w);
        glVertex3f(w, 0.0f, -w);

        // Face 3
        glColor3f(r * 0.8f, g * 0.8f, b * 0.8f);
        glVertex3f(0.0f, h, 0.0f);
        glVertex3f(w, 0.0f, -w);
        glVertex3f(-w, 0.0f, -w);

        // Face 4
        glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
        glVertex3f(0.0f, h, 0.0f);
        glVertex3f(-w, 0.0f, -w);
        glVertex3f(-w, 0.0f, w);
        
        // Base (fechamento)
        glColor3f(r * 0.5f, g * 0.5f, b * 0.5f);
        glVertex3f( w, 0.0f,  w);
        glVertex3f( w, 0.0f, -w);
        glVertex3f(-w, 0.0f, -w);
        glVertex3f(-w, 0.0f, -w);
        glVertex3f(-w, 0.0f,  w);
        glVertex3f( w, 0.0f,  w);
    glEnd();
}

void Graphics::drawBoid(const Boid& boid) {
    glPushMatrix();
    
    Vector3 pos = boid.getPosition();
    glTranslatef(pos.x, pos.y, pos.z);
    
    // Orientar o boid na direção da velocidade
    Vector3 vel = boid.getVelocity();
    if (vel.length() > 0.1f) {
        Vector3 dir = vel.normalized();
        
        // Rotação para alinhar com a direção do movimento
        float angle = atan2(dir.x, dir.z) * 180.0f / M_PI;
        glRotatef(angle, 0, 1, 0);
        
        float pitch = asin(dir.y) * 180.0f / M_PI;
        glRotatef(pitch, 1, 0, 0);
        
        // Banking
        Vector3 right = Vector3::cross(dir, Vector3(0, 1, 0));
        if (right.length() > 0.1f) {
            Vector3 acceleration = boid.getSmoothedAcceleration();
            float bankAngle = Vector3::dot(acceleration, right) * 3.0f;
            bankAngle = std::max(-20.0f, std::min(20.0f, bankAngle));
            glRotatef(bankAngle, 0, 0, 1);
        }
    }
    
    // Parâmetros do pássaro
    float bodySize = 0.8f;
    float wingSpan = 1.2f;
    float flapAngle = boid.getWingAngle();
    
    // Movimento suave de "bob" vertical
    float currentTime = glutGet(GLUT_ELAPSED_TIME) * 0.001f;
    float bob = sin(currentTime) * 0.2f;
    glTranslatef(0.0f, bob, 0.0f);
    
    // --- CORPO PRINCIPAL ---
    glPushMatrix();
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        drawPyramid(bodySize * 0.3f, bodySize, 0.8f, 0.2f, 0.2f); // Vermelho
    glPopMatrix();
    
    // --- CABEÇA ---
    glPushMatrix();
        glTranslatef(0.0f, bodySize * 0.3f, bodySize * 0.7f); 
        
        // Cabeça
        glPushMatrix();
            drawPyramid(bodySize * 0.15f, bodySize * 0.29f, 0.9f, 0.3f, 0.3f); // Vermelho mais claro
        glPopMatrix();
        
        // --- BICO ---
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, bodySize * 0.15f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            drawPyramid(bodySize * 0.05f, bodySize * 0.3f, 1.0f, 0.8f, 0.0f); // Amarelo
        glPopMatrix();
    glPopMatrix();
    
    // --- ASA ESQUERDA ---
    glPushMatrix();
        glTranslatef(bodySize * 0.15f, bodySize * 0.1f, 0.0f);
        glRotatef(flapAngle, 0.0f, 0.0f, 1.0f); // Animação de batimento
        glScalef(1.0f, 0.08f, 1.0f); 
        
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
        drawPyramid(bodySize * 0.3f, wingSpan, 0.2f, 0.4f, 0.8f); // Azul
    glPopMatrix();
    
    // --- ASA DIREITA ---
    glPushMatrix();
        glTranslatef(-bodySize * 0.15f, bodySize * 0.1f, 0.0f);
        glRotatef(-flapAngle, 0.0f, 0.0f, 1.0f); // Animação simétrica
        glScalef(1.0f, 0.08f, 1.0f);
        
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        drawPyramid(bodySize * 0.3f, wingSpan, 0.2f, 0.4f, 0.8f); // Azul
    glPopMatrix();
    
    // --- CAUDA ---
    glPushMatrix();
        glTranslatef(0.0f, bodySize * 0.01f, -bodySize * 0.2f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        glScalef(0.6f, 0.1f, 1.9f);
        drawPyramid(bodySize * 0.2f, bodySize * 0.4f, 0.7f, 0.2f, 0.2f); // Vermelho
    glPopMatrix();
    
    glPopMatrix();
}

void Graphics::drawTargetBoid() {
    Vector3 targetPos = world.getTargetBoid();
    
    glPushMatrix();
    glTranslatef(targetPos.x, targetPos.y, targetPos.z);
    glColor3f(0.2f, 0.8f, 0.2f);
    glutSolidSphere(0.8f, 10, 10);
    glPopMatrix();
}

void Graphics::setupLighting() {
}

// Função sem parametros para desenhar uma pirâmide padrão
void Graphics::drawPyramid() {
    drawPyramid(0.5f, 1.0f, 0.8f, 0.2f, 0.2f);
}

void Graphics::drawObstacle() {
    Vector3 obstaclePos = world.getObstaclePosition();
    float obstacleSize = world.getObstacleSize();
    
    glPushMatrix();
    glTranslatef(obstaclePos.x, obstaclePos.y, obstaclePos.z);
    
    // Cor roxa para o obstáculo
    glColor3f(0.6f, 0.2f, 0.8f);
    
    drawPyramid(obstacleSize * 0.3f, obstacleSize * 3.5f, 0.6f, 0.2f, 0.8f);
    
    glPopMatrix();
}
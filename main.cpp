#include <GL/glut.h>
#include <iostream>
#include "world.h"
#include "camera.h"
#include "graphics.h"
#include "logger.h"

// Variáveis globais
World world(100.0f);
Camera camera;
Graphics graphics(world, camera);

bool paused = false;
int windowWidth = 800;
int windowHeight = 600;

void display() {
    graphics.drawScene();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    Logger::info("Janela redimensionada para " + std::to_string(w) + "x" + std::to_string(h));
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '1':
            camera.setViewMode(TOWER_VIEW);
            break;
        case '2':
            camera.setViewMode(FOLLOW_VIEW);
            break;
        case '3':
            camera.setViewMode(SIDE_VIEW);
            break;
        case '4':
            camera.setViewMode(TOP_VIEW);
            break;
        case '+':
            world.addBoid();
            break;
        case '-':
            world.removeBoid();
            break;
        case 'p':
        case 'P':
            paused = !paused;
            Logger::info(paused ? "Simulação pausada" : "Simulação continuada");
            break;
        case 'f':
        case 'F':
            graphics.toggleFog();
            break;
        case 'g':
        case 'G':
            world.toggleIntensePursuit();
            break;
        case 'w':
        case 'W':
            world.adjustTargetVelocity(0, 0, -1.0f);
            break;
        case 's':
        case 'S':
            world.adjustTargetVelocity(0, 0, 1.0f);
            break;
        case 'a':
        case 'A':
            world.adjustTargetVelocity(-1.0f, 0, 0);
            break;
        case 'd':
        case 'D':
            world.adjustTargetVelocity(1.0f, 0, 0);
            break;
        case 'q':
        case 'Q':
            world.adjustTargetVelocity(0, 1.0f, 0);
            break;
        case 'e':
        case 'E':
            world.adjustTargetVelocity(0, -1.0f, 0);
            break;
        case 'i':
        case 'I':
            Logger::info("=== STATUS DA SIMULAÇÃO ===");
            Logger::info("Boids: " + std::to_string(world.getBoidCount()));
            Logger::info("Modo de câmera: " + camera.getViewModeName());
            Logger::info("Estado: " + std::string(paused ? "Pausado" : "Executando"));
            break;
        case 27: // ESC
            Logger::info("Saindo da simulação...");
            exit(0);
            break;
    }
    
    glutPostRedisplay();
}

void idle() {
    static int lastTime = 0;
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    
    if (lastTime == 0) {
        lastTime = currentTime;
        return;
    }
    
    if (!paused) {
        world.update(deltaTime);
    }
    
    lastTime = currentTime;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Boids Simulation - Sistema Modularizado");
    
    Logger::info("=== INICIALIZANDO SIMULAÇÃO BOIDS ===");
    
    // Inicializar sistemas
    world.initializeBoids(20);
    graphics.initialize();
    
    // Configurar callbacks do GLUT
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);
    
    // Configurar cor de fundo (céu)
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    
    Logger::info("Simulação inicializada com sucesso!");
    Logger::info("Controles:");
    Logger::info("  1 - Modo Torre (alto da torre)");
    Logger::info("  2 - Modo Seguir (atrás do bando)");
    Logger::info("  3 - Modo Lateral (perpendicular à velocidade)");
    Logger::info("  4 - Modo Superior (vista de cima)");
    Logger::info("  +,- - Adicionar/remover boids");
    Logger::info("  F - Ativar/desativar neblina");
    Logger::info("  W,A,S,D,Q,E - Controlar boid alvo");
    Logger::info("  P - Pausar/continuar");
    Logger::info("  I - Mostrar informações");
    Logger::info("  ESC - Sair");
    
    glutMainLoop();
    
    return 0;
}
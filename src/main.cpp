/**

Instruções:
    - Clique e arraste o mouse para controlar a câmera
    - Pressione 'n' para exibir as normais
    - Pressione 'p' para exibir em wireframe
    - Pressione 'espaço' para mover/parar a câmera
    - Pressione 'esc' para sair

Extras:
    - Exibir normais
    - Iluminação rotacionando, simulando um sol
    - LOD
    - Icosaedro
*/

#include <GL/glut.h>
#include <stdlib.h>
#include <ctype.h>
#include <cstdlib>
#include <math.h>
#include <vector>

#include "Tree.h"
#include "Terrain.h"
#include "Camera.h"
#include "ObjectsManager.h"
#include "Frames.h"

#define SCREEN_X 1000
#define SCREEN_Y 1000

#define NUMBER_TREES 50

Terrain *terrain;
Camera *camera;
ObjectsManager *objectsManager;
Frames *fpsController;

GLfloat mat_specular[] = {1, 1, 1, 1};
GLfloat mat_diffuse[] = {0.8, 0.5, 0.3, 1};
GLfloat mat_shininess[] = {50};

GLfloat light_0_position[] = {0, 80, 0, 1}; // Em cima da origem
GLfloat light_0_direction[] = {0, -1, 0};  // Para a origem

GLfloat light_0_diffuse[] = {1, 1, 1, 1};
GLfloat light_0_specular[] = {1, 1, 1, 1};
GLfloat light_0_ambient[] = {0.1, 0.1, 0.1, 1};
GLint light_0_cutoff = 180; // Ângulo de abertura. Max é 180.

float lastx = 0, lasty=0;

int render_mode = GL_FILL;

float radius = 150.0; // Radio da rotação da luz
float rotation_angle = 0; // Ângulo de rotação da luz
float rotation_speed = 0.06; // Velocidade de rotação da luz (rad/s)

void renderLightSource() {
    glPushMatrix();
    glTranslatef(light_0_position[0], light_0_position[1], light_0_position[2]);
    glColor3f(1.0, 1.0, 0.0);
    glutSolidSphere(7.0, 20, 20);
    glPopMatrix();
}

void updateLightPosition() {
    light_0_position[1] = radius * sin(rotation_angle);
    light_0_position[2] = radius * cos(rotation_angle);

    glLightfv(GL_LIGHT0, GL_POSITION, light_0_position); // Atualiza a posição da luz

    // Incrementa o ângulo de rotação
    rotation_angle += rotation_speed / Frames::fps;
    if(rotation_angle > 2 * PI) {
        rotation_angle -= 2 * PI;
    }
}

void createTrees() {
    for(int i=0; i<NUMBER_TREES; i++) {
        int max = TERRAIN_SIZE/2;
        int min = -max;
        float x = rand()%(max-min+1)+min;
        float z = rand()%(max-min+1)+min;
        float y = terrain->getHeight(x, z);
        float size = rand()%(12-8+1)+8;
        int toptree = rand()%3;
        objectsManager->addObject(new Tree({x,y,z}, size, toptree));
    }
}

void init() {
    fpsController = new Frames();
    objectsManager = new ObjectsManager();
    terrain = new Terrain();
    createTrees();
    camera = new Camera({0,20,0}, {1,0,0});
    glShadeModel(GL_SMOOTH);

    glClearColor(0, 0, 0, 1);

    // Mudar o modo de renderização para preenchimento
    glPolygonMode(GL_FRONT_AND_BACK, render_mode);
    glEnable(GL_DEPTH_TEST);

    // Habilitar iluminação
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE); // As copas usam glScalef, que altera o tamanho das normais

    // Definir propriedades da luz
    glLightfv(GL_LIGHT0, GL_POSITION, light_0_position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, light_0_direction);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_0_specular);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_0_ambient);
    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, light_0_cutoff);

    // Definir propriedades do material
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

     // Habilitar o uso de cor para material
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Definir propriedades do material
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// Ajusta a projeção ao tamanho da janela
void reshape(int w, int h) {
    float abertura = 90.0;
    float znear = 1;
    float zfar = TERRAIN_SIZE;
    float aspect = (float) w / (h > 0 ? h : 1);

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(abertura, aspect, znear, zfar);
    glMatrixMode(GL_MODELVIEW);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    fpsController->calculateFps();

    glLoadIdentity();

    camera->lookAt();
    camera->move();

    updateLightPosition();
    renderLightSource();

    terrain->render();

    objectsManager->render(camera->position);

    glutSwapBuffers();
}

// Faz a leitura da entrada do usuário
void keyboard(unsigned char key, int x, int y)
{
    key = tolower(key);

    switch (key) {
    case 27:
        exit(0);
        break;

    case 32:
        camera->stopOrMove();
        break;

    case 'p':
         if(render_mode == GL_FILL) {
            render_mode = GL_LINE;
        }else{
            render_mode = GL_FILL;
        }
        glPolygonMode(GL_FRONT_AND_BACK, render_mode);
        break;

        case 'n':
            objectsManager->changeNormalVisualization();
        break;
    }
}

// Guarda onde o arraste começou, para a câmera não saltar no primeiro movimento
void mouse(int button, int state, int x, int y) {
    lastx = x;
    lasty = y;
}

void MotionFunc(int x, int y) {
    float dx = x - lastx;
    float dy = y - lasty;

    lastx = x;
    lasty = y;

    camera->updateYaw(dx);
    camera->updatePitch(dy);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(SCREEN_X, SCREEN_Y);
    glutInitWindowPosition(450, 10);
    /* create window */
    glutCreateWindow("T5 - Daniel Seitenfus");
    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(MotionFunc);
    glutIdleFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}

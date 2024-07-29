/**
Extras:
    - Exibir normais
    - Parar a câmera
    - Iluminação rotacionando, simulando um sol
*/


#include <GL/glut.h>
#include <stdlib.h>
#include <ctype.h>
#include <cstdlib>
#include <math.h>
#include <vector>

#include "Tree.h"
#include "Terreain.h"
#include "Camera.h"
#include "ObjectsManager.h"

// Remover
#include <stdio.h>

#define SCREEN_X 1000
#define SCREEN_Y 1000

#define NUMBER_TREES 50



Tree* trees[NUMBER_TREES];
Terrain *terrain;
Camera *camera;

ObjectsManager *objectsManager;

GLfloat mat_specular[] = {1, 1, 1, 1};
GLfloat mat_diffuse[] = {0.8, 0.5, 0.3, 1};
GLfloat mat_shininess[] = {50};

GLfloat light_0_position[] = {0, 80, 0, 1}; // Em cima da origem
GLfloat light_0_direction[] = {0, -1, 0};  // Para a origem

GLfloat light_0_diffuse[] = {1, 1, 1, 1};
GLfloat light_0_specular[] = {1, 1, 1, 1};
GLfloat light_0_ambient[] = {0.1, 0.1, 0.1, 1};
GLint light_0_cutoff = 180; // Ângulo de abertura. Max é 180.

float rx = 0, rz = 0;

int render_mode = GL_FILL;

bool camera_movemente_enabled = true;

float rotation_angle = 0; // Ângulo de rotação da luz



void renderLightSource() {
    glPushMatrix();
    glTranslatef(light_0_position[0], light_0_position[1], light_0_position[2]);
    glColor3f(1.0, 1.0, 0.0); // Cor amarela para a luz
    glutSolidSphere(7.0, 20, 20); // Desenha uma esfera sólida com raio 1
    glPopMatrix();
}


void updateLightPosition() {
    // Define o raio da rotação
    float radius = 150.0;

    // Calcula a nova posição da luz
    light_0_position[1] = radius * sin(rotation_angle);
    light_0_position[2] = radius * cos(rotation_angle);

    //float y = dir.y * cos(a) - dir.z * sin(a);
     //   float z = dir.y * sin(a) + dir.z * cos(a);

    // Atualiza a posição da luz
    glLightfv(GL_LIGHT0, GL_POSITION, light_0_position);

    // Incrementa o ângulo de rotação
    rotation_angle += 0.001;
    if(rotation_angle > 2 * PI) {
        rotation_angle -= 2 * PI;
    }
}



void creatreTrees() {
    for(int i=0; i<NUMBER_TREES; i++) {
        int max = TERRAIN_SIZE/2;
        int min = -max;
        float x = rand()%(max-min+1)+min;
        float z = rand()%(max-min+1)+min;
        float y = 0;
        float size = rand()%(12-8+1)+8;
        int toptree = rand()%2;

        objectsManager->addObject(new Tree({x,y,z}, size, toptree));
    }
}

void init() {
    objectsManager = new ObjectsManager();
    terrain = new Terrain();
    creatreTrees();
    camera = new Camera({0,20,0}, {1,0,0});
    float abertura = 90.0;
    float znear = 1;
    float zfar = TERRAIN_SIZE;
    float aspect = 1;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(abertura, aspect, znear, zfar);
    glMatrixMode(GL_MODELVIEW);
    glShadeModel(GL_SMOOTH);

    glClearColor(0, 0, 0, 1);

    // Mudar o modo de renderização para preenchimento
    glPolygonMode(GL_FRONT_AND_BACK, render_mode);
    glEnable(GL_DEPTH_TEST);

    // Habilitar iluminação
   glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    //glEnable(GL_NORMALIZE);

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



void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    camera->lookAt();
    if(camera_movemente_enabled) {
        camera->move();
    }

   // updateLightPosition();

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
        camera_movemente_enabled = !camera_movemente_enabled;
        break;


    case 'z':
        camera->rotateZ(1);
        break;

    case 'x':
        camera->rotateZ(-1);
        break;

    case 'w':
        camera->rotateX(-1);
        break;

    case 's':
        camera->rotateX(1);
        break;

    case 'd':
        camera->rotateY(-1);
        break;

     case 'a':
        camera->rotateY(1);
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

float lastx = 0;

void MotionFunc(int x, int y) {

    float dx = x - lastx;
    lastx = x;

    printf("\n dx: %f", dx);

    camera->updateYaw(dx);

    rx = x;
    rz = y;
}

////////////////////////////////////////////////////////////////////////////////////////
int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(SCREEN_X, SCREEN_Y);
    glutInitWindowPosition(450, 10);
    /* create window */
    glutCreateWindow("Iluminacao Spot");
    init();

    glutDisplayFunc(display);
    glutMotionFunc(MotionFunc);
    glutIdleFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}

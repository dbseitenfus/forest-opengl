#include <GL/glut.h>
#include <stdlib.h>
#include <ctype.h>
#include <cstdlib>
#include <math.h>

#include "Tree.h"
#include "Terreain.h"

// Remover
#include <stdio.h>

#define SCREEN_X 1000
#define SCREEN_Y 1000

#define NUMBER_TREES 300

Tree* trees[NUMBER_TREES];
Terrain *terrain;

GLfloat mat_specular[] = {1, 1, 1, 1};
GLfloat mat_diffuse[] = {0.8, 0.5, 0.3, 1};
GLfloat mat_shininess[] = {50};

GLfloat light_0_position[] = {0, 40, 0, 1}; // Em cima da origem
GLfloat light_0_direction[] = {0, -1, 0};  // Para a origem

GLfloat light_0_diffuse[] = {1, 1, 1, 1};
GLfloat light_0_specular[] = {1, 1, 1, 1};
GLfloat light_0_ambient[] = {0.3, 0.3, 0.3, 1};
GLint light_0_cutoff = 180; // Ângulo de abertura. Max é 180.

float rx = 0, rz = 0;


// Camera
float zoom = 3.0f;
float camerax = 0.0f;
float cameray = 0.0f;
float cameraz = 30.0f;


void creatreTrees() {
    for(int i=0; i<NUMBER_TREES; i++) {
        int max = TERRAIN_SIZE/2;
        int min = -max;
        float x = rand()%(max-min+1)+min;
        float y = 0;
        float z = rand()%(max-min+1)+min;
        float size = rand()%(7-3+1)+3;
        int toptree = rand()%2;
        trees[i] = new Tree({x,y,z}, size, toptree);
    }
}

void init()
{
    terrain = new Terrain();
    creatreTrees();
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
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glEnable(GL_DEPTH_TEST);

    // Habilitar iluminação
   glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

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



////////////////////////////////////////////////////////////////////////////////////////
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();
    gluLookAt(camerax, cameray, cameraz,  // De onde a câmera está posicionada
              rx, 0, rz,                   // Para onde a câmera está olhando
              0, 1, 0);                  // Vetor Up

    // A luz sofre transformação apenas do lookat
    glLightfv(GL_LIGHT0, GL_POSITION, light_0_position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, light_0_direction);

    // Transformação dos modelos
   // glRotatef((GLfloat)rx, 0.0f, 1.0f, 0.0f);
    //glRotatef((GLfloat)rz, 1.0f, 0.0f, 0.0f);

    terrain->render();

   //renderTree(0, 0, 0, 5);
   for(int i=0; i<NUMBER_TREES; i++) {
    trees[i]->render();
   }
    glutSwapBuffers();
}

void applyZoom(float value)
{
    zoom += value;
    cameraz = zoom;
}

// Faz a leitura da entrada do usuário
void keyboard(unsigned char key, int x, int y)
{
    key = tolower(key);
    switch (key)
    {
    case 27:
        exit(0);
        break;

    case 'i': // i
        applyZoom(-0.2);
        break;

    case 'o': // o
        applyZoom(0.2);
        break;

    case 'a': // a
        camerax -= 0.1;
        break;

    case 'd': // d
        camerax += 0.1;
        break;

    case 'w': // w
        cameray += 0.1;
        break;

    case 's': // s
        cameray -= 0.1;
        break;

    case 'x': // x
        cameraz += 0.1;
        break;

    case 'y': // y
        cameray += 0.1;
        break;

    case 'z': // z
        camerax += 0.1;
        break;
    }
}

void MotionFunc(int x, int y)
{
    rx = x;
    rz = y;
}

////////////////////////////////////////////////////////////////////////////////////////
int main(int argc, char **argv)
{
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

#include <GL/glut.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

// Remover
#include <stdio.h>

#define SCREEN_X 500
#define SCREEN_Y 500

#define TERRAIN_SIZE 100
#define MAX_HEIGHT 5.0f

#define PI 3.1415926535897932

GLfloat mat_specular[] = {1, 1, 1, 1};
GLfloat mat_diffuse[] = {0.8, 0.5, 0.3, 1};
GLfloat mat_shininess[] = {50};

GLfloat light_0_position[] = {0, 10, 0, 1}; // Em cima da origem
GLfloat light_0_direction[] = {0, -1, 0};  // Para a origem

GLfloat light_0_diffuse[] = {1, 1, 1, 1};
GLfloat light_0_specular[] = {1, 1, 1, 1};
GLfloat light_0_ambient[] = {0.2, 0.2, 0.2, 1};
GLint light_0_cutoff = 180; // Ângulo de abertura. Max é 180.

float rx = 0, rz = 0;

GLfloat heightmap[TERRAIN_SIZE][TERRAIN_SIZE];

// Camera
float zoom = 3.0f;
float camerax = 0.0f;
float cameray = 0.0f;
float cameraz = 30.0f;

void createTerrain()
{
    // Gerar alturas do terreno usando uma função de ruído simples (exemplo: função senoidal)
    for (int x = 0; x < TERRAIN_SIZE; x++)
    {
        for (int z = 0; z < TERRAIN_SIZE; z++)
        {
            //heightmap[x][z] = MAX_HEIGHT * sin(x * 0.06) * cos(z * 0.06);
            heightmap[x][z] = 0;
        }
    }
}

void init()
{
    float abertura = 45.0;
    float znear = 1;
    float zfar = 50;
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
  /* glEnable(GL_LIGHTING);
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
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);*/
}



void renderTree(float x, float y, float z, float size) {
 // Renderizar cilindro
    float radius = 0.5, halfLength = 2;
    int slices = 20;
    glPushMatrix();
    glTranslatef(x, y, z);
    float height = size;
    glColor3f(0.8,0.48,0.3);
         glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; ++i) {
        float theta = 2.0f * PI * float(i) / float(slices); // Angulo
        float x = radius * cosf(theta); // Coordenada x
        float z = radius * sinf(theta); // Coordenada z

        // Topo do cilindro
        glVertex3f(x, height, z);
        // Base do cilindro
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glPopMatrix();

    // Renderizar esfera
    glPushMatrix();
        glColor3f(0,1,0);
        glTranslatef(x, size, z); // Posicionar esfera acima do cilindro
        glutSolidSphere(2, 20, 20);
    glPopMatrix();
}



void renderTrees(int number) {
   for(int i=0; i<number; i++) {
      renderTree(i*3, 0,sin(i)*3, i+2);
   }

}

////////////////////////////////////////////////////////////////////////////////////////
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();
    gluLookAt(camerax, cameray, cameraz,  // De onde a câmera está posicionada
              0, 0, 0,                   // Para onde a câmera está olhando
              0, 1, 0);                  // Vetor Up

    // A luz sofre transformação apenas do lookat
    glLightfv(GL_LIGHT0, GL_POSITION, light_0_position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, light_0_direction);

    // Transformação dos modelos
    glRotatef((GLfloat)rx, 0.0f, 1.0f, 0.0f);
    glRotatef((GLfloat)rz, 1.0f, 0.0f, 0.0f);

    printf("rx: %f, rz: %f\n", rx, rz);

    glPushMatrix();
        // Escalar e centralizar o terreno
        glScalef(1, 1, 1);
        glTranslatef(-TERRAIN_SIZE / 2, 0, -TERRAIN_SIZE / 2);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        // Renderizar terreno
        glNormal3f(0, 1, 0);
        for (int x = 0; x < TERRAIN_SIZE - 1; x++)
        {
            for (int z = 0; z < TERRAIN_SIZE - 1; z++)
            {
                glBegin(GL_QUADS);
                glVertex3f(x, heightmap[x][z], z);
                glVertex3f(x, heightmap[x][z + 1], z + 1);
                glVertex3f(x + 1, heightmap[x + 1][z + 1], z + 1);
                glVertex3f(x + 1, heightmap[x + 1][z], z);
                glEnd();
            }
        }
    glPopMatrix();

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
   renderTree(0, 0, 0, 5);
    renderTree(3, 0, 0, 6);
    renderTree(5, 0, 1, 4);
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
    printf("\nkey: %d", key);
    switch (key)
    {
    case 27:
        exit(0);
        break;

    case 'i': // i
        applyZoom(-0.1);
        break;

    case 'o': // o
        applyZoom(0.1);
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

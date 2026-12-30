#ifndef TERRAIN_H_INCLUDED
#define TERRAIN_H_INCLUDED

#include <GL/glut.h>
#include <algorithm>
#include <math.h>

#define TERRAIN_SIZE 200

class Terrain {

    GLfloat heightmap[TERRAIN_SIZE][TERRAIN_SIZE];
    GLfloat normals[TERRAIN_SIZE][TERRAIN_SIZE][3];

public:

    Terrain() {
        for (int x = 0; x < TERRAIN_SIZE; x++){
            for (int z = 0; z < TERRAIN_SIZE; z++){
                heightmap[x][z] = 3 * sin(x * 0.1) * cos(z * 0.1);
            }
        }

        calculateNormals();
    }

    void calculateNormals() {
        const int last = TERRAIN_SIZE - 1;
        for (int x = 0; x < TERRAIN_SIZE; x++) {
            for (int z = 0; z < TERRAIN_SIZE; z++) {
                // Nas bordas, usa o próprio vértice no lugar do vizinho que falta
                float left = heightmap[std::max(x - 1, 0)][z];
                float right = heightmap[std::min(x + 1, last)][z];
                float down = heightmap[x][std::max(z - 1, 0)];
                float up = heightmap[x][std::min(z + 1, last)];

                normals[x][z][0] = left - right;
                normals[x][z][1] = 2.0f;
                normals[x][z][2] = down - up;

                // Normalize the normal
                float length = sqrt(normals[x][z][0] * normals[x][z][0] +
                                    normals[x][z][1] * normals[x][z][1] +
                                    normals[x][z][2] * normals[x][z][2]);
                if (length != 0) {
                    normals[x][z][0] /= length;
                    normals[x][z][1] /= length;
                    normals[x][z][2] /= length;
                }
            }
        }
    }

    // Altura do terreno em coordenadas do mundo (terreno centralizado na origem)
    float getHeight(float worldX, float worldZ) {
        const int last = TERRAIN_SIZE - 1;
        int x = std::max(0, std::min(last, (int) roundf(worldX) + TERRAIN_SIZE / 2));
        int z = std::max(0, std::min(last, (int) roundf(worldZ) + TERRAIN_SIZE / 2));
        return heightmap[x][z];
    }

    void render() {
        glPushMatrix();
        glColor3f(0.196, 0.8, 0.196);
        glTranslatef(-TERRAIN_SIZE / 2, 0, -TERRAIN_SIZE / 2); //centraliza com base na origem
        glBegin(GL_QUADS);
        for (int x = 0; x < TERRAIN_SIZE - 1; x++) {
            for (int z = 0; z < TERRAIN_SIZE - 1; z++) {
                glNormal3fv(normals[x][z]);
                glVertex3f(x, heightmap[x][z], z);

                glNormal3fv(normals[x][z + 1]);
                glVertex3f(x, heightmap[x][z + 1], z + 1);

                glNormal3fv(normals[x + 1][z + 1]);
                glVertex3f(x + 1, heightmap[x + 1][z + 1], z + 1);

                glNormal3fv(normals[x + 1][z]);
                glVertex3f(x + 1, heightmap[x + 1][z], z);
            }
        }
        glEnd();
        glPopMatrix();
    }

};

#endif // TERRAIN_H_INCLUDED

#ifndef TERREAIN_H_INCLUDED
#define TERREAIN_H_INCLUDED

#define TERRAIN_SIZE 300

class Terrain {

    GLfloat heightmap[TERRAIN_SIZE][TERRAIN_SIZE];
    GLfloat normals[TERRAIN_SIZE][TERRAIN_SIZE][3];


public:

    Terrain() {
        for (int x = 0; x < TERRAIN_SIZE; x++){
            for (int z = 0; z < TERRAIN_SIZE; z++){
                heightmap[x][z] = 3 * sin(x * 0.06) * cos(z * 0.06);
                //heightmap[x][z] = 0;
            }
        }

        calculateNormals();
    }

    void calculateNormals() {
        for (int x = 1; x < TERRAIN_SIZE - 1; x++) {
            for (int z = 1; z < TERRAIN_SIZE - 1; z++) {
                float left = heightmap[x - 1][z];
                float right = heightmap[x + 1][z];
                float down = heightmap[x][z - 1];
                float up = heightmap[x][z + 1];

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

    void render() {
        glPushMatrix();
        glColor3f(0.196, 0.8, 0.196);
        glTranslatef(-TERRAIN_SIZE / 2, 0, -TERRAIN_SIZE / 2); //centraliza com base na origem
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        for (int x = 0; x < TERRAIN_SIZE - 1; x++) {
            for (int z = 0; z < TERRAIN_SIZE - 1; z++) {
                glBegin(GL_QUADS);
                glNormal3fv(normals[x][z]);
                glVertex3f(x, heightmap[x][z], z);

                glNormal3fv(normals[x][z + 1]);
                glVertex3f(x, heightmap[x][z + 1], z + 1);

                glNormal3fv(normals[x + 1][z + 1]);
                glVertex3f(x + 1, heightmap[x + 1][z + 1], z + 1);

                glNormal3fv(normals[x + 1][z]);
                glVertex3f(x + 1, heightmap[x + 1][z], z);
                glEnd();
            }
        }
        glPopMatrix();
    }

};

#endif // TERREAIN_H_INCLUDED

#ifndef TORUS_H_INCLUDED
#define TORUS_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <cmath>


class Torus {
public:
    float R; // Raio do círculo maior
    float r; // Raio do círculo menor

    Torus(float R = 5.0f, float r = 1.0f) : R(R), r(r) {}

    void render() {
        glPushMatrix();
        glPointSize(3);
        glColor3f(1, 1, 1);
        glBegin(GL_POINTS);

        int numMajorSteps = 100; // Divisões ao longo do círculo maior
        int numMinorSteps = 50; // Divisões ao longo do círculo menor

        for (int i = 0; i < 2*PI * 10; ++i) {
            float cosTheta = cos(i);
            float sinTheta = sin(i);

            for (int j = 0; j < 2*PI * 10; ++j) {
                // Anel vertical ao longo do plano XZ
                float x = r * cos(j); // raio do
                float y = r * sin(j);
                float z = 0;

                // Rotaciona o anel vertical ao redor do eixo Y
                float rotatedX = (R + x) * cosTheta;
                float rotatedZ = (R + x) * sinTheta;

                glVertex3f(rotatedX, y, rotatedZ);
            }
        }

        glEnd();
        glPopMatrix();
    }
};

#endif // TORUS_H_INCLUDED

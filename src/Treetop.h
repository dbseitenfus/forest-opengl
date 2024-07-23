#ifndef TREETOP_H_INCLUDED
#define TREETOP_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>


class Treetop {

public:

    int type;
    float size;

    Treetop(int _type, float _size) : type(_type), size(_size)  {

    }

    void calculateNormal(float x1, float y1, float z1,
                         float x2, float y2, float z2,
                         float x3, float y3, float z3,
                         float* normal) {
        float v1[3], v2[3];

        v1[0] = x2 - x1;
        v1[1] = y2 - y1;
        v1[2] = z2 - z1;

        v2[0] = x3 - x1;
        v2[1] = y3 - y1;
        v2[2] = z3 - z1;

        normal[0] = v1[1] * v2[2] - v1[2] * v2[1];
        normal[1] = v1[2] * v2[0] - v1[0] * v2[2];
        normal[2] = v1[0] * v2[1] - v1[1] * v2[0];

        // Normalize the normal
        float length = sqrt(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        if (length != 0) {
            normal[0] /= length;
            normal[1] /= length;
            normal[2] /= length;
        }
    }

    void renderTetraedro() {
        //glPushMatrix();
        //glScalef(2, 2, 2);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glBegin(GL_TRIANGLES);

        float normal[3];

                calculateNormal(1, 0, -1 / sqrt(2), -1, 0, -1 / sqrt(2), 0, 0, 1 / sqrt(2), normal);
                glNormal3fv(normal);

         // Base do tetraedro no plano XY
        glVertex3f(1, 0, -1 / sqrt(2));   // Vértice A
        glVertex3f(-1, 0, -1 / sqrt(2));  // Vértice B
        glVertex3f(0, 0, 1 / sqrt(2));    // Vértice C

        calculateNormal(1, 0, -1 / sqrt(2), -1, 0, -1 / sqrt(2), 0, sqrt(2), 0, normal);
        glNormal3fv(normal);
        // Face lateral 1
        glVertex3f(1, 0, -1 / sqrt(2));   // Vértice A
        glVertex3f(-1, 0, -1 / sqrt(2));  // Vértice B
        glVertex3f(0, sqrt(2), 0);        // Vértice D

        calculateNormal(1, 0, -1 / sqrt(2), 0, 0, 1 / sqrt(2), 0, sqrt(2), 0, normal);
        glNormal3fv(normal);
        // Face lateral 2
        glVertex3f(1, 0, -1 / sqrt(2));   // Vértice A
        glVertex3f(0, 0, 1 / sqrt(2));    // Vértice C
        glVertex3f(0, sqrt(2), 0);        // Vértice D

        calculateNormal(-1, 0, -1 / sqrt(2), 0, 0, 1 / sqrt(2), 0, sqrt(2), 0, normal);
        glNormal3fv(normal);
        // Face lateral 3
        glVertex3f(-1, 0, -1 / sqrt(2));  // Vértice B
        glVertex3f(0, 0, 1 / sqrt(2));    // Vértice C
        glVertex3f(0, sqrt(2), 0);        // Vértice D

        glEnd();
       // glPopMatrix();
    }

    void render() {
        glScalef(size, size, size);
        if(type == 0) {
            glColor3f(0,0.55,0);
            renderTetraedro();
            glTranslatef(0, size/6, 0);
            glColor3f(0,0.5,0);
            renderTetraedro();
            glTranslatef(0, size/6, 0);
            glColor3f(0,0.45,0);
            renderTetraedro();
        }else if(type == 1) {
            glutSolidSphere(0.7, 20, 20);
        }

    }

};

#endif // TREETOP_H_INCLUDED

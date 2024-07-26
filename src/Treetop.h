#ifndef TREETOP_H_INCLUDED
#define TREETOP_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <cmath>
#include "Tetrahedron.h"

class Treetop {
public:
    int type;
    float size;
    Tetrahedron *tetrahedron;

    Treetop(int _type, float _size) : type(_type), size(_size) {
        if(type == 0) {

            tetrahedron = new Tetrahedron({0,0,0});
        }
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
    }

    void normalizeVertex(float* v) {
        float length = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        v[0] /= length;
        v[1] /= length;
        v[2] /= length;
    }

    void midpoint(const float* v1, const float* v2, float* midpoint) {
        midpoint[0] = (v1[0] + v2[0]) / 2.0f;
        midpoint[1] = (v1[1] + v2[1]) / 2.0f;
        midpoint[2] = (v1[2] + v2[2]) / 2.0f;
        normalizeVertex(midpoint);
    }

    void subdivide(const float* v1, const float* v2, const float* v3, int depth) {
        if (depth == 0) {
            float normal[3];
            calculateNormal(v1[0], v1[1], v1[2], v2[0], v2[1], v2[2], v3[0], v3[1], v3[2], normal);
            glNormal3fv(normal);
            glVertex3fv(v1);
            glVertex3fv(v2);
            glVertex3fv(v3);
            return;
        }

        float v12[3], v23[3], v31[3];
        midpoint(v1, v2, v12);
        midpoint(v2, v3, v23);
        midpoint(v3, v1, v31);

        subdivide(v1, v12, v31, depth - 1);
        subdivide(v2, v23, v12, depth - 1);
        subdivide(v3, v31, v23, depth - 1);
        subdivide(v12, v23, v31, depth - 1);
    }

    int recursionLevel = 2;

    void renderIcosaedroRefinado() {
        const float X = 0.525731112119133606;
        const float Z = 0.850650808352039932;
        const float N = 0.0;

        static GLfloat vdata[12][3] = {
            {-X, N, Z}, {X, N, Z}, {-X, N, -Z}, {X, N, -Z},
            {N, Z, X}, {N, Z, -X}, {N, -Z, X}, {N, -Z, -X},
            {Z, X, N}, {-Z, X, N}, {Z, -X, N}, {-Z, -X, N}
        };

        static GLuint tindices[20][3] = {
            {0, 4, 1}, {0, 9, 4}, {9, 5, 4}, {4, 5, 8}, {4, 8, 1},
            {8, 10, 1}, {8, 3, 10}, {5, 3, 8}, {5, 2, 3}, {2, 7, 3},
            {7, 10, 3}, {7, 6, 10}, {7, 11, 6}, {11, 0, 6}, {0, 1, 6},
            {6, 1, 10}, {9, 0, 11}, {9, 11, 2}, {9, 2, 5}, {7, 2, 11}
        };

        glBegin(GL_TRIANGLES);
        for (int i = 0; i < 20; i++) {
            // Invert the order of vertices to correct the normal direction
            subdivide(vdata[tindices[i][2]], vdata[tindices[i][1]], vdata[tindices[i][0]], recursionLevel);
        }
        glEnd();
    }

    void render() {
        glScalef(size, size, size);
        if(type == 0) {
            glColor3f(0,0.44,0);
            tetrahedron->render();
            glTranslatef(0, 0.4, 0);
            glColor3f(0,0.44,0);
            tetrahedron->render();
            glTranslatef(0, 0.4, 0);
            glColor3f(0,0.44,0);
            tetrahedron->render();
        } else if(type == 1) {
            renderIcosaedroRefinado();
        }
    }
};

#endif // TREETOP_H_INCLUDED

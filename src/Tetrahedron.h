#ifndef TETRAHEDRON_H_INCLUDED
#define TETRAHEDRON_H_INCLUDED

#include "Vector3.h"
#include <math.h>

class Tetrahedron {
public:
    Vector3 position;

    Vector3 vertexA;
    Vector3 vertexB;
    Vector3 vertexC;
    Vector3 vertexD;

    int edges[12][3];
    Vector3 vertices[4];


    Tetrahedron(Vector3 _position) : position(_position) {
        vertexA = {1, 0, -1 / sqrt(2)};
        vertexB = {-1, 0, -1 / sqrt(2)};
        vertexC = {0, 0, 1 / sqrt(2)};
        vertexD = {0, sqrt(2), 0};

        vertices[0] = vertexA;
        vertices[1] = vertexB;
        vertices[2] = vertexC;
        vertices[3] = vertexD;

        //Face 0 = Virada para baixo, deitada sob o eixo Z
        edges[0][0] = 1; //A
        edges[0][1] = 0; //B
        edges[0][2] = 2; //C

        //Face 1 = Do lado esquerdo, para cima
        edges[1][0] = 0; //A
        edges[1][1] = 1; //B
        edges[1][2] = 3; //D

        //Face 2 = Do lado direito, para cima
        edges[2][0] = 2; //A
        edges[2][1] = 0; //C
        edges[2][2] = 3; //D

        //Face 3 = De frente, para cima
        edges[3][0] = 1; //B
        edges[3][1] = 2; //C
        edges[3][2] = 3; //D

    }


    void render() {
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);
        glBegin(GL_TRIANGLES);

        for(int i=0; i<4; i++) {
            for(int j=0; j<3; j++) {
                Vector3 vertex = vertices[edges[i][j]]; //Obt�m o v�rtice com base na matriz de arestas
                glVertex3f(vertex.x, vertex.y, vertex.z);
            }
        }
        glEnd();

        glPopMatrix();
    }

};

#endif // TETRAHEDRON_H_INCLUDED

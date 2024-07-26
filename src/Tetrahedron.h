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

    Vector3 normais[4];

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

        //Calcula as normais para que não seja necessário calcular a cada render
        calculateAllNormals();
    }

    void calculateAllNormals() {
         for(int i=0; i<4; i++) {
            Vector3 normal = calculateNormal(vertices[edges[i][0]], vertices[edges[i][1]], vertices[edges[i][2]]); //Passo os três vértices utilizados para criar o triângulo para a função que cria o vetor normal
            glNormal3f(normal.x, normal.y, normal.z);
            normais[i] = normal;
        }
    }

     Vector3 calculateNormal(Vector3 v1, Vector3 v2, Vector3 v3) { // Vertex 1, 2 e 3
        Vector3 vector1, vector2;

        vector1.x = v2.x - v1.x;
        vector1.y = v2.y - v1.y;
        vector1.z = v2.z - v1.z;

        vector2.x = v3.x - v1.x;
        vector2.y = v3.y - v1.y;
        vector2.z = v3.z - v1.z;

        Vector3 normal;

        normal.x = vector1.y * vector2.z - vector1.z * vector2.y;
        normal.y = vector1.z * vector2.x - vector1.x * vector2.z;
        normal.z = vector1.x * vector2.y - vector1.y * vector2.x;

        return normal.normalize();
    }

    void renderNormalVectors() {
        for(int i=0; i<4; i++) {
            Vector3 normal = normais[i];
            glBegin(GL_LINES);
               glColor3f(1,0,0);
                Vector3 midpoint = (vertices[edges[i][0]] + vertices[edges[i][1]] + vertices[edges[i][2]]) / 3.0; //Calcula baricentro do triângulo (vetor1 + vetor2 + vetor3)/3
                glVertex3f(midpoint.x, midpoint.y, midpoint.z);
                glVertex3f(midpoint.x + normal.x, midpoint.y + normal.y, midpoint.z + normal.z);
            glEnd();
        }
    }

    void render() {
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);
        glBegin(GL_TRIANGLES);

        for(int i=0; i<4; i++) {
            for(int j=0; j<3; j++) {
                Vector3 vertex = vertices[edges[i][j]]; //Obtém o vértice com base na matriz de arestas
                glVertex3f(vertex.x, vertex.y, vertex.z);
            }
            Vector3 normal = normais[i];
            glNormal3f(normal.x, normal.y, normal.z);
        }
        glEnd();

        //renderNormalVectors();
        glPopMatrix();
    }

};

#endif // TETRAHEDRON_H_INCLUDED

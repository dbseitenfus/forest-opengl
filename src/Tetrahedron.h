#ifndef TETRAHEDRON_H_INCLUDED
#define TETRAHEDRON_H_INCLUDED

#include "Vector3.h"
#include "Object3d.h"
#include <math.h>
#include <vector>

using namespace std;

class Tetrahedron : public Object3d {
public:
    Vector3 vertexA;
    Vector3 vertexB;
    Vector3 vertexC;
    Vector3 vertexD;

    vector<Vector3> vertices;
    vector<vector<int>> faces;
    vector<Vector3> normais;
    vector<vector<float>> colors;

    Tetrahedron(Vector3 _position) : Object3d(_position) {
        vertexA = {1, 0, -1 / sqrt(2)};
        vertexB = {-1, 0, -1 / sqrt(2)};
        vertexC = {0, 0, 1 / sqrt(2)};
        vertexD = {0, sqrt(2), 0};

        reshape();
    }

    void reshape() {
        vertices.clear();
        faces.clear();
        vertices.push_back(vertexA);
        vertices.push_back(vertexB);
        vertices.push_back(vertexC);
        vertices.push_back(vertexD);

        faces.push_back({0, 1, 2}); // Face 0 = Virada para baixo, deitada sob o eixo Z
        faces.push_back({0, 1, 3}); // Face 1 = Do lado esquerdo, para cima
        faces.push_back({2, 0, 3}); // Face 2 = Do lado direito, para cima
        faces.push_back({1, 2, 3}); // Face 3 = De frente, para cima


        subdivide(getLevelOfRecursion());

        calculateAllNormals();
    }

    int getLevelOfRecursion() {
        if(lodLevel == LOW) {
            return 0;
        }

        if(lodLevel == MEDIUM) {
            return 2;
        }

        if(lodLevel == HIGH) {
            return 4;
        }
    }

    void calculateAllNormals() {
        normais.clear();
        colors.clear();
         for(int i=0; i<faces.size(); i++) {
            Vector3 normal = calculateNormal(vertices[faces[i][0]], vertices[faces[i][1]], vertices[faces[i][2]]); //Passo os três vértices utilizados para criar o triângulo para a função que cria o vetor normal
            //glNormal3f(normal.x, normal.y, normal.z);
            //printf("\n normal (%d): x: %f, y: %f, z: %f", i, normal.x, normal.y, normal.z);
            normais.push_back(normal);
            float r = rand()%266;
            float g = rand()%266;
            float b = rand()%266;
            colors.push_back({r/255,g/255,b/255});
        }
    }

     Vector3 calculateNormal(Vector3 v1, Vector3 v2, Vector3 v3) { // Vertex 1, 2 e 3
        Vector3 vector1, vector2;
        vector1 = v2 - v1;
        vector2 = v3 - v1;

        Vector3 normal;
        normal.x = (vector1.y * vector2.z) - (vector1.z * vector2.y);
        normal.y = (vector1.z * vector2.x) - (vector1.x * vector2.z);
        normal.z = (vector1.x * vector2.y) - (vector1.y * vector2.x);

        return normal.normalize();
    }

    void subdivide(int depth) {
        if (depth == 0) {
            return;
        }

        std::vector<vector<int>> newEdges;
        std::vector<Vector3> newVertices = vertices;

        for (int i = 0; i < faces.size(); i++) {
            Vector3 v1 = vertices[faces[i][0]];
            Vector3 v2 = vertices[faces[i][1]];
            Vector3 v3 = vertices[faces[i][2]];

            Vector3 m1 = (v1 + v2) * 0.5;
            Vector3 m2 = (v2 + v3) * 0.5;
            Vector3 m3 = (v3 + v1) * 0.5;

            int i1 = newVertices.size();
            newVertices.push_back(m1);
            int i2 = newVertices.size();
            newVertices.push_back(m2);
            int i3 = newVertices.size();
            newVertices.push_back(m3);

            newEdges.push_back({faces[i][0], i1, i3}); //TODO: Verificar essa ordem
            newEdges.push_back({i1, faces[i][1], i2});
            newEdges.push_back({i2, faces[i][2], i3});
            newEdges.push_back({i1, i2, i3});
        }

        faces = newEdges;
        vertices = newVertices;
        //calculateAllNormals();

        subdivide(depth - 1);
    }

    void renderNormalVectors() {
        for(int i=0; i<faces.size(); i++) {
            Vector3 normal = normais[i];
            glBegin(GL_LINES);
               //glColor3f(colors[i][0],colors[i][1],colors[i][2]);
               glColor3f(1,0,0);
                Vector3 midpoint = (vertices[faces[i][0]] + vertices[faces[i][1]] + vertices[faces[i][2]]) / 3.0; //Calcula baricentro do triângulo (vetor1 + vetor2 + vetor3)/3
                glVertex3f(midpoint.x, midpoint.y, midpoint.z);
                glVertex3f(midpoint.x + normal.x, midpoint.y + normal.y, midpoint.z + normal.z);
            glEnd();
        }
    }

    void render() {
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);
        glBegin(GL_TRIANGLES);

        for(int i=0; i<faces.size(); i++) {
              //  glColor3f(colors[i][0],colors[i][1],colors[i][2]);
        //printf("\n r: %f, g: %f, b: %f", colors[i][0],colors[i][1],colors[i][2]);
         Vector3 normal = normais[i];
            glNormal3f(normal.x, normal.y, normal.z);
            for(int j=0; j<3; j++) {
                Vector3 vertex = vertices[faces[i][j]]; //Obtém o vértice com base na matriz de arestas
                glVertex3f(vertex.x, vertex.y, vertex.z);
            }

        }
        glEnd();

        if(renderNormals) {
            renderNormalVectors();
        }
        glPopMatrix();
    }

};

#endif // TETRAHEDRON_H_INCLUDED

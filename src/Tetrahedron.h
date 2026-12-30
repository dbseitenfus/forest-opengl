#ifndef TETRAHEDRON_H_INCLUDED
#define TETRAHEDRON_H_INCLUDED

#include <GL/glut.h>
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

    bool normalizeVertex;

    Tetrahedron(Vector3 _position, bool _normalizeVertex) : Object3d(_position), normalizeVertex(_normalizeVertex) {
        vertexA = {1, 0, -1 / sqrt(2)};
        vertexB = {-1, 0, -1 / sqrt(2)};
        vertexC = {0, 0, 1 / sqrt(2)};
        vertexD = {0, sqrt(2), 0};

        if(normalizeVertex) {
            vertexA = vertexA.normalize();
            vertexB = vertexB.normalize();
            vertexC = vertexC.normalize();
            vertexD = vertexD.normalize();
        }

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
        switch (lodLevel) {
            case LOW:    return 0;
            case MEDIUM: return 2;
            case HIGH:   return 4;
            default:     return 0;
        }
    }

    void calculateAllNormals() {
        normais.clear();
        int bottom_face_index = pow(4, getLevelOfRecursion()); // para inverter as normais dos vértices de baixo
         for (size_t i = 0; i < faces.size(); i++) {
            Vector3 normal = calculateNormal(vertices[faces[i][0]], vertices[faces[i][1]], vertices[faces[i][2]]); //Passo os três vértices utilizados para criar o triângulo para a função que cria o vetor normal
            if((int) i < bottom_face_index) {
                normal = normal * -1;
            }
            normais.push_back(normal);
        }
    }

     Vector3 calculateNormal(Vector3 v1, Vector3 v2, Vector3 v3) { // Vertex 1, 2 e 3
        Vector3 vector1, vector2;
        vector1 = v2 - v1;
        vector2 = v3 - v1;

        Vector3 normal = vector1 ^ vector2;
        return normal.normalize();
    }

    void subdivide(int depth) {
        if (depth == 0) {
            return;
        }

        std::vector<vector<int>> newEdges;
        std::vector<Vector3> newVertices = vertices;

        for (size_t i = 0; i < faces.size(); i++) {
            Vector3 v1 = vertices[faces[i][0]];
            Vector3 v2 = vertices[faces[i][1]];
            Vector3 v3 = vertices[faces[i][2]];

            Vector3 m1 = (v1 + v2) * 0.5;
            Vector3 m2 = (v2 + v3) * 0.5;
            Vector3 m3 = (v3 + v1) * 0.5;

            if(normalizeVertex) {
                m1 = m1.normalize();
                m2 = m2.normalize();
                m3 = m3.normalize();
            }

            int i1 = newVertices.size();
            newVertices.push_back(m1);
            int i2 = newVertices.size();
            newVertices.push_back(m2);
            int i3 = newVertices.size();
            newVertices.push_back(m3);

            newEdges.push_back({faces[i][0], i1, i3}); //count clock-wise
            newEdges.push_back({i1, faces[i][1], i2});
            newEdges.push_back({i2, faces[i][2], i3});
            newEdges.push_back({i1, i2, i3});
        }

        faces = newEdges;
        vertices = newVertices;

        subdivide(depth - 1);
    }

    void renderNormalVectors() {
        for (size_t i = 0; i < faces.size(); i++) {
            Vector3 normal = normais[i]*0.2;
            glBegin(GL_LINES);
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

        for (size_t i = 0; i < faces.size(); i++) {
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

#ifndef ICOSAHEDRON_H_INCLUDED
#define ICOSAHEDRON_H_INCLUDED

#include "Object3d.h"
#include <vector>
#include <cmath>

using namespace std;

class Icosahedron : public Object3d {
public:
    vector<Vector3> vertices;
    vector<vector<int>> faces;
    vector<Vector3> normals;
    vector<vector<float>> colors;

    const float X = 0.525731112119133606;
    const float Z = 0.850650808352039932;

    Icosahedron(Vector3 _position) : Object3d(_position) {
        reshape();
    }

    void reshape() {
        vertices.clear();
        faces.clear();
        normals.clear();
        colors.clear();

        vertices = {
            {-X, 0.0, Z}, {X, 0.0, Z}, {-X, 0.0, -Z}, {X, 0.0, -Z},
            {0.0, Z, X}, {0.0, Z, -X}, {0.0, -Z, X}, {0.0, -Z, -X},
            {Z, X, 0.0}, {-Z, X, 0.0}, {Z, -X, 0.0}, {-Z, -X, 0.0}
        };

        faces = {
            {0, 4, 1}, {0, 9, 4}, {9, 5, 4}, {4, 5, 8}, {4, 8, 1},
            {8, 10, 1}, {8, 3, 10}, {5, 3, 8}, {5, 2, 3}, {2, 7, 3},
            {7, 10, 3}, {7, 6, 10}, {7, 11, 6}, {11, 0, 6}, {0, 1, 6},
            {6, 1, 10}, {9, 0, 11}, {9, 11, 2}, {9, 2, 5}, {7, 2, 11}
        };

        subdivide(getLevelOfRecursion());
        calculateAllNormals();
        colors.resize(faces.size());
        for (int i = 0; i < faces.size(); ++i) {
            float r = rand() % 266 / 255.0f;
            float g = rand() % 266 / 255.0f;
            float b = rand() % 266 / 255.0f;
            colors[i] = {r, g, b};
        }
    }

    int getLevelOfRecursion() {
        switch (lodLevel) {
            case LOW:    return 1;
            case MEDIUM: return 2;
            case HIGH:   return 3;
            default:     return 0;
        }
    }

    void calculateAllNormals() {
        normals.resize(faces.size());
        for (int i = 0; i < faces.size(); ++i) {
            Vector3 normal = calculateNormal(vertices[faces[i][0]], vertices[faces[i][1]], vertices[faces[i][2]]);
            normals[i] = normal;
        }
    }

    Vector3 calculateNormal(Vector3 v1, Vector3 v2, Vector3 v3) { // Vertex 1, 2 e 3
        Vector3 vector1, vector2;
        vector1 = v2 - v1;
        vector2 = v3 - v1;

        Vector3 normal = vector1 ^ vector2;

        return normal.normalize() * -1;
    }

    void subdivide(int depth) {
        if (depth == 0) {
            return;
        }

        vector<vector<int>> newFaces;
        vector<Vector3> newVertices = vertices;

        for (const auto& face : faces) {
            Vector3 v1 = vertices[face[0]];
            Vector3 v2 = vertices[face[1]];
            Vector3 v3 = vertices[face[2]];

            Vector3 m1 = (v1 + v2) * 0.5;
            Vector3 m2 = (v2 + v3) * 0.5;
            Vector3 m3 = (v3 + v1) * 0.5;

            m1 = m1.normalize();
            m2 = m2.normalize();
            m3 = m3.normalize();

            int i1 = newVertices.size();
            newVertices.push_back(m1);
            int i2 = newVertices.size();
            newVertices.push_back(m2);
            int i3 = newVertices.size();
            newVertices.push_back(m3);

            newFaces.push_back({face[0], i1, i3});
            newFaces.push_back({i1, face[1], i2});
            newFaces.push_back({i2, face[2], i3});
            newFaces.push_back({i1, i2, i3});
        }

        faces = newFaces;
        vertices = newVertices;
        subdivide(depth - 1);
    }

    void render() {
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);

        // Render faces
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < faces.size(); ++i) {
            Vector3 normal = normals[i];
            glNormal3f(normal.x, normal.y, normal.z);

            for (int j = 0; j < 3; ++j) {
                Vector3 vertex = vertices[faces[i][j]];
                glVertex3f(vertex.x, vertex.y, vertex.z);
            }
        }
        glEnd();

        if(renderNormals) {
            renderNormalVectors();
        }


        glPopMatrix();
    }

    void renderNormalVectors() {
        for(int i=0; i<faces.size(); i++) {
            Vector3 normal = normals[i];
            glBegin(GL_LINES);
               //glColor3f(colors[i][0],colors[i][1],colors[i][2]);
               glColor3f(1,0,0);
                Vector3 midpoint = (vertices[faces[i][0]] + vertices[faces[i][1]] + vertices[faces[i][2]]) / 3.0; //Calcula baricentro do triângulo (vetor1 + vetor2 + vetor3)/3
                glVertex3f(midpoint.x, midpoint.y, midpoint.z);
                glVertex3f(midpoint.x + normal.x, midpoint.y + normal.y, midpoint.z + normal.z);
            glEnd();
        }
    }
};

#endif // ICOSAHEDRON_H_INCLUDED

#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <stdio.h>
#include "Object3d.h"
#include "Icosahedron.h"

#define PI 3.1415926535897932

class Tree : public Object3d {
public:
    float size;
    Treetop *treetop;
    Tetrahedron *tetrahedron;
    Icosahedron *icosahedron;

    Tree(Vector3 _position, float _size, int treetop_type) : Object3d(_position), size(_size)  {
        treetop = new Treetop(treetop_type, size);
        if(treetop_type == 0) {
            tetrahedron = new Tetrahedron({0,0,0});
        }else {
            icosahedron = new Icosahedron({0,0,0});
        }
    }

    void reshape() {
        if(treetop->type == 0) {
            tetrahedron->setLod(lodLevel);
            tetrahedron->reshape();
        }else{
            icosahedron->setLod(lodLevel);
            icosahedron->reshape();
        }
    }

    void renderTetrahedron() {
        glTranslatef(position.x, size, position.z); // Posicionar esfera acima do cilindro
        glScalef(size, size, size);
        glColor3f(0,0.44,0);
        tetrahedron->render();
        glTranslatef(0, 0.4, 0);
        glColor3f(0,0.44,0);
        tetrahedron->render();
        glTranslatef(0, 0.4, 0);
        glColor3f(0,0.44,0);
        tetrahedron->render();
    }

    void render() {
        // Renderizar cilindro
        float radius = 0.9, halfLength = 2;

        int slices = 0;
        if(lodLevel == LOW) {
            slices = 5;
        }else if(lodLevel == MEDIUM) {
            slices = 20;
        }else {
            slices = 50;
        }
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);
        float height = size;
        glColor3f(0.8,0.48,0.3);
        glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= slices; ++i) {
                float theta = 2.0f * PI * float(i) / float(slices); // Angulo
                float x = radius * cosf(theta); // Coordenada x
                float z = radius * sinf(theta); // Coordenada z

                glNormal3f(x, 0.0f, z);

                // Topo do cilindro
                glVertex3f(x, height, z);
                // Base do cilindro
                glVertex3f(x, 0.0f, z);
            }
        glEnd();
        glPopMatrix();

        // Renderizar esfera
        glPushMatrix();
            glColor3f(0,1,0);
            if(treetop->type == 0) {
                tetrahedron->renderNormals = renderNormals;

               renderTetrahedron();
            }else if(treetop->type == 1) {
                glTranslatef(position.x, size+1, position.z);
                glScalef(size-4, size-4, size-4);
                icosahedron->renderNormals = renderNormals;
                icosahedron->render();
            }
           // treetop->render();
        glPopMatrix();
    }



};


#endif // TREE_H_INCLUDED

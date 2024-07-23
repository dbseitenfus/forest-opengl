#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <stdio.h>
#include "Treetop.h"

#define PI 3.1415926535897932

class Tree {
public:
    Vector3 position;
    float size;
    Treetop *treetop;

    Tree(Vector3 _position, float _size, int treetop_type) : position(_position), size(_size)  {
        treetop = new Treetop(treetop_type, size);
    }



    void render() {
        // Renderizar cilindro
        float radius = 0.5, halfLength = 2;
        int slices = 20;
        glPushMatrix();
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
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
               glTranslatef(position.x, size, position.z); // Posicionar esfera acima do cilindro
            }else if(treetop->type == 1) {
                glTranslatef(position.x, size+1, position.z);
            }
            treetop->render();
        glPopMatrix();
    }

};


#endif // TREE_H_INCLUDED

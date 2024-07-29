#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <stdio.h>
#include "Object3d.h"
#include "Icosahedron.h"
#include "Tetrahedron.h"
#include "Cylinder.h"


class Tree : public Object3d {
public:
    float size;
    Cylinder *cylinder;
    Tetrahedron *tetrahedron;
    Icosahedron *icosahedron;
    int treetop_type;

    Tree(Vector3 _position, float _size, int _treetop_type) : Object3d(_position), size(_size), treetop_type(_treetop_type)  {
        cylinder = new Cylinder(position, size);
        if(treetop_type == 0) {
            tetrahedron = new Tetrahedron({0,0,0}, false);
        }else if(treetop_type == 1) {
            icosahedron = new Icosahedron({0,0,0});
        } else if(treetop_type == 2) {
            tetrahedron = new Tetrahedron({0,0,0}, true);
        }
    }

    void reshape() {
        cylinder->lodLevel = lodLevel;
        if(treetop_type == 0 || treetop_type == 2) {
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

        cylinder->render();

        glPushMatrix();
            glColor3f(0,1,0);
            if(treetop_type == 0) {
               tetrahedron->renderNormals = renderNormals;
               renderTetrahedron();
            }else if(treetop_type == 1) {
                glTranslatef(position.x, size+1, position.z);
                glScalef(size-4, size-4, size-4);
                icosahedron->renderNormals = renderNormals;
                icosahedron->render();
            } else if(treetop_type == 2) {
                tetrahedron->renderNormals = renderNormals;
                glTranslatef(position.x, size, position.z); // Posicionar esfera acima do cilindro
                glScalef(size, size, size);
                glColor3f(0.3,0.7,0);
                tetrahedron->render();
            }
        glPopMatrix();
    }

};


#endif // TREE_H_INCLUDED

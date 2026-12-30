#ifndef CYLINDER_H_INCLUDED
#define CYLINDER_H_INCLUDED

#include <GL/glut.h>
#include "Vector3.h"
#include "Object3d.h"

class Cylinder : public Object3d {


public:

    float size;
    float radius = 0.9;

    Cylinder(Vector3 _position, float _size) : Object3d(_position), size(_size) {}

    void reshape() {}

    void render() {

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
                float theta = 2.0f * PI * float(i) / float(slices);
                float x = radius * cosf(theta);
                float z = radius * sinf(theta);

                glNormal3f(x, 0.0f, z);
                glVertex3f(x, height, z); // Topo do cilindro
                glVertex3f(x, 0.0f, z); // Base do cilindro
            }
        glEnd();
        glPopMatrix();
    }

};

#endif // CYLINDER_H_INCLUDED

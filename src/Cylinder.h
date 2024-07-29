#ifndef CYLINDER_H_INCLUDED
#define CYLINDER_H_INCLUDED

#include "Vector3.h"
#include "Object3d.h"

class Cylinder : public Object3d {


public:

    float size;

    Cylinder(Vector3 _position, float _size) : Object3d(_position), size(_size) {


    }

    void reshape() {

    }

    void render() {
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
    }



};

#endif // CYLINDER_H_INCLUDED

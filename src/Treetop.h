#ifndef TREETOP_H_INCLUDED
#define TREETOP_H_INCLUDED

#include "Vector3.h"
#include <GL/glut.h>
#include <cmath>
#include "Tetrahedron.h"

class Treetop {
public:
    int type;
    float size;
    Tetrahedron *tetrahedron;

    Treetop(int _type, float _size) : type(_type), size(_size) {
        if(type == 0) {

            tetrahedron = new Tetrahedron({0,0,0});
        }
    }



    void renderIcosaedroRefinado() {

    }

    void render() {

    if(type == 1) {
            renderIcosaedroRefinado();
        }
    }
};

#endif // TREETOP_H_INCLUDED

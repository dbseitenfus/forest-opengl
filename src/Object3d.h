#ifndef OBJECT3D_H_INCLUDED
#define OBJECT3D_H_INCLUDED

#include "Vector3.h"

enum LodLevel {
    LOW, MEDIUM, HIGH
};

class Object3d {

public:
    Vector3 position;
    LodLevel lodLevel;
    bool renderNormals = false;

    virtual void render() {
    }
    virtual void reshape() {
    }
    void setLod(LodLevel _lodLevel) {
        lodLevel = _lodLevel;
        reshape();
    }

    Object3d(Vector3 _position = {0, 0, 0}, LodLevel _lodLevel = MEDIUM) : position(_position), lodLevel(_lodLevel) {}


};

#endif // OBJECT3D_H_INCLUDED

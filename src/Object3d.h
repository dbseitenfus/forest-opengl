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

    virtual ~Object3d() {}

    virtual void render() {
    }
    virtual void reshape() {
    }
    void setLod(LodLevel _lodLevel) {
        // Só reconstrói a geometria quando o nível de detalhe muda
        if(lodLevel == _lodLevel) {
            return;
        }
        lodLevel = _lodLevel;
        reshape();
    }

    Object3d(Vector3 _position = {0, 0, 0}, LodLevel _lodLevel = MEDIUM) : position(_position), lodLevel(_lodLevel) {}


};

#endif // OBJECT3D_H_INCLUDED

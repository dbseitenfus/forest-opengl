#ifndef CAMERA_H_INCLUDED
#define CAMERA_H_INCLUDED

#include "Vector3.h"

class Camera {

public:

    Vector3 position;
    Vector3 dir;

    Camera(Vector3 _position, Vector3 _dir) : position(_position), dir(_dir) {

    }

    void lookAt() {
        gluLookAt(position.x, position.y, position.y,  // De onde a câmera está posicionada
              0, 0, 0,                   // Para onde a câmera está olhando
              0, 1, 0);                  // Vetor Up
    }

};

#endif // CAMERA_H_INCLUDED

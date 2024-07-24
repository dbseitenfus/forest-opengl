#ifndef CAMERA_H_INCLUDED
#define CAMERA_H_INCLUDED

#include "Vector3.h"

class Camera {

public:

    Vector3 position;
    Vector3 dir;
    float speed;

    Camera(Vector3 _position, Vector3 _dir) : position(_position), dir(_dir) {
        speed = 0.1;
    }

    void lookAt() {
        gluLookAt(position.x, position.y, position.z,  // De onde a câmera está posicionada
              100, 0, 0,                   // Para onde a câmera está olhando
              0, 1, 0);                  // Vetor Up
    }

    void move() {
        position.x += dir.x * speed;
        position.y += dir.y * speed;
        position.z += dir.z * speed;
    }

};

#endif // CAMERA_H_INCLUDED

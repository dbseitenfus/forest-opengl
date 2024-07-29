#ifndef CAMERA_H_INCLUDED
#define CAMERA_H_INCLUDED

#include "Vector3.h"

class Camera {

public:

    Vector3 position;
    Vector3 dir;
    Vector3 up = {0,1,0};
    float speed;
    float sensibility;

    float yaw;

    Camera(Vector3 _position, Vector3 _dir) : position(_position), dir(_dir) {
        speed = 0.3;
        sensibility = 0.3;
    }

    void lookAt() {
        Vector3 center = position + dir;
        gluLookAt(position.x, position.y, position.z,  // De onde a câmera está posicionada
              center.x,center.y, center.z,                   // Para onde a câmera está olhando
              up.x, up.y, up.z);                  // Vetor Up
    }

    float convertGrausToRad(float grau) {
        return (grau*PI)/180;
    }


    void move() {
        dir.x = sin(yaw);
        dir.z = -cos(yaw);
        dir = dir.normalize();

        position = position + dir * speed;
    }

    void updateYaw(float _yaw) {
        yaw += convertGrausToRad(_yaw) * sensibility;
    }

    float angle = 0.2;

    void rotateY(int direction) {
        float a = angle * direction;
        float x = dir.x * cos(a) + dir.z * sin(a);
        float z = - dir.x * sin(a) + dir.z * cos(a);
        dir.x = x;
        dir.z = z;

    }

    void rotateX(int direction) {
        float a = angle * direction;
        float y = dir.y * cos(a) - dir.z * sin(a);
        float z = dir.y * sin(a) + dir.z * cos(a);
        dir.y = y;
        dir.z = z;
        normalizeDir();
    }

    void rotateZ(int direction) {
        float a = angle * direction;
        float x = dir.x * cos(a) - dir.y * sin(a);
        float y = dir.x * sin(a) + dir.y * cos(a);
        dir.x = x;
        dir.y = y;
        normalizeDir();
    }

    void left() {
        dir.x = 0;
        dir.y = 0;
        dir.z += 0.01;
        //normalizeDir();
    }

    void right() {
        dir.z += sensibility;
        normalizeDir();
    }

    void moveUp() {
        dir.y += sensibility;
        normalizeDir();
    }

    void down() {
        dir.y -= sensibility;
        normalizeDir();
    }

    void normalizeDir() {
        dir = dir.normalize();
    }

};

#endif // CAMERA_H_INCLUDED

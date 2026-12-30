#ifndef CAMERA_H_INCLUDED
#define CAMERA_H_INCLUDED

#include <GL/glut.h>
#include <algorithm>
#include "Vector3.h"
#include "Frames.h"

class Camera {

public:

    Vector3 position;
    Vector3 dir;
    Vector3 up = {0,1,0};
    float speed;
    float original_speed;
    float sensibility;
    float yaw = 0;
    float pitch = 0;

    Camera(Vector3 _position, Vector3 _dir) : position(_position), dir(_dir) {
        original_speed = 10;
        speed = original_speed;
        sensibility = 0.3;
    }

    void lookAt() {
        Vector3 center = position + dir;
        gluLookAt(position.x, position.y, position.z,  // De onde a câmera está posicionada
              center.x,center.y, center.z,             // Para onde a câmera está olhando
              up.x, up.y, up.z);                       // Vetor Up
    }

    float convertGrausToRad(float grau) {
        return (grau*PI)/180;
    }

    float getNormalizedVelocity(int velocity) {
        return (1.0/Frames::fps)*velocity;
    }

    void move() {
        dir.x = cos(pitch)*cos(yaw);
        dir.y = sin(pitch);
        dir.z = cos(pitch)*sin(yaw);

        dir = dir.normalize();

        position = position + dir * getNormalizedVelocity(speed);
    }

    void updateYaw(float _yaw) {
        yaw += convertGrausToRad(_yaw) * sensibility;
    }

    void updatePitch(float _pitch){
        // Limita a inclinação para a câmera não virar de cabeça para baixo
        const float limit = convertGrausToRad(89);
        pitch += convertGrausToRad(_pitch) * sensibility;
        pitch = std::max(-limit, std::min(limit, pitch));
    }

    void stopOrMove() {
        if(speed == 0) {
            speed = original_speed;
        }else {
            speed = 0;
        }
    }

};

#endif // CAMERA_H_INCLUDED

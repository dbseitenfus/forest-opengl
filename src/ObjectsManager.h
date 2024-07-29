#ifndef OBJECTSMANAGER_H_INCLUDED
#define OBJECTSMANAGER_H_INCLUDED

#include "Object3d.h"
#include "Vector3.h"
#include <vector>

class ObjectsManager {
public:

    vector<Object3d*> objects;

    ObjectsManager() {

    }

    void addObject(Object3d *object) {
        objects.push_back(object);
    }

    void render(Vector3 cameraPos) {
        for(int i=0; i<objects.size(); i++) {
            Object3d *object = objects[i];
            object->render();
            checkLodLevel(object, cameraPos);
        }

    }

    void checkLodLevel(Object3d *object, Vector3 cameraPos) {
        float distance = cameraPos.distancia(object->position);
        if(distance < 20) {
            object->setLod(HIGH);
            return;
        }

        if(distance < 90) {
            object->setLod(MEDIUM);
            return;
        }

        object->setLod(LOW);
        return;
    }

    void changeNormalVisualization() {
        for(int i=0; i<objects.size(); i++) {
            Object3d *object = objects[i];
            object->renderNormals = !object->renderNormals;
        }

    }
};

#endif // OBJECTSMANAGER_H_INCLUDED

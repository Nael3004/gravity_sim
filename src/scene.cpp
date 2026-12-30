#include "scene.h"

const Body* Scene::body(BodyId id) const {
    int i = 0;
    for (BodyId n: ids_) {
        if (n == id) return i;
        i++;
    }
    return nullptr;
}

BodyStyle*  Scene::style(BodyId id) {
    int i = 0;
    for (BodyId n: ids_) {
        if (n == id) return i;
        i++;
    }
    return nullptr;
}
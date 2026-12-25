#pragma once
#include <glad/glad.h>

struct Trail {
    GLuint vao, vbo;       // one buffer per trail, sized capacity * sizeof(vec3)
    int capacity;
    int head  = -1;        // index of the newest point (-1 = empty)
    int count = 0;         // how many points are valid so far
};
#pragma once
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "body.h"

class Renderer {
public:
    Renderer(int width, int height);
    void draw(const std::vector<Body>& bodies);
private:
    GLuint vao_, vbo_, program_;
    std::vector<float> scratch_;
};
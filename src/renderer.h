#pragma once
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "body.h"
#include <iostream>
#include <string>
#include "shader.h"

class Renderer {
public:
    Renderer(int width, int height, std::string name);
    ~Renderer();

    void draw(const std::vector<Body>& bodies);
    bool shouldClose() const;
private:
    GLuint vao_, vbo_, program_;
    GLFWwindow* window_ = nullptr;
    std::vector<float> scratch_;
};

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
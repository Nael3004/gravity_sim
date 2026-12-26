#pragma once
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "body.h"
#include <iostream>
#include <string>
#include <memory>
#include "shader.h"
#include "camera.h"
#include "trail.h"

class Renderer {
public:
    Renderer(int width, int height, glm::vec3 cam_pos=glm::vec3(0.0f, 0.0f, 3.0f), std::string name="Gravity Simulation");
    ~Renderer();

    double beginFrame();
    void draw(const std::vector<Body>& bodies);

    bool shouldClose() const;
private:
    GLuint vao_, vbo_;
    std::unique_ptr<Shader> program_;
    std::unique_ptr<Camera> camera_;
    GLFWwindow* window_ = nullptr;
    std::vector<float> scratch_;
    bool firstMouse = true;
    size_t buffer_s = 10000;
    float scr_width, scr_height, lastX, lastY;
    double lastFrame_ = 0.0;
    double deltaTime_ = 0.0;;

    void processInput(GLFWwindow *window);

    void pushTrailPoint(Trail& t, const glm::vec3& p);
    void drawTrails() const;

    static void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
    static void scroll_callback(GLFWwindow* window, double, double yoffset);
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};

#include <iostream>
#include <Eigen/Dense>
#include "body.h"
#include "renderer.h"
#include "sim.h"

int main() {
    Body b{Eigen::Vector3d(0, 0, 0), Eigen::Vector3d(1, 2, 3),
           Eigen::Vector3d::Zero(), 5.0, 1.0};
    std::cout << "KE = " << b.k_energy() << "\n";   // expect 35

    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(800, 600, "Gravity", nullptr, nullptr);
    if (!win) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(win);

    while (!glfwWindowShouldClose(win)) {
        glfwPollEvents();
        glfwSwapBuffers(win);
    }
    glfwTerminate();
}
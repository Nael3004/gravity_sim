#include <iostream>
#include <Eigen/Dense>
#include "body.h"
#include "renderer.h"
#include "sim.h"


constexpr double G = 1.0;
constexpr double EPS = 0.0; 
Renderer render(800,600);

double totalEnergy(const std::vector<Body>& bodies) {
    double e = 0.0;
    for (size_t i = 0; i < bodies.size(); ++i) {
        e += 0.5 * bodies[i].mass * bodies[i].vel.squaredNorm();
        for (size_t j = i + 1; j < bodies.size(); ++j) {
            double r = std::sqrt((bodies[j].pos - bodies[i].pos).squaredNorm() + EPS * EPS);
            e -= G * bodies[i].mass * bodies[j].mass / r;
        }
    }
    return e;
}

Eigen::Vector3d totalMomentum(const std::vector<Body>& bodies) {
    Eigen::Vector3d p = Eigen::Vector3d::Zero();
    for (const auto& b : bodies) p += b.mass * b.vel;
    return p;
}

// Two equal masses (m = 1) on a circular orbit, separation d = 2, G = 1:
//   relative speed = sqrt(G (m1 + m2) / d) = 1, so each body moves at 0.5
//   period T = 2π sqrt(d³ / (G (m1 + m2))) = 4π
bool runTest(const char* name, std::unique_ptr<Integrator> integrator, double dt, double maxDrift) {
    Simulation sim(dt, std::make_unique<DirectSummation>(G, EPS), std::move(integrator));

    const Eigen::Vector3d zero = Eigen::Vector3d::Zero();
    sim.add_body(Body{Eigen::Vector3d(-1, 0, 0), Eigen::Vector3d(0, -0.5, 0), zero, 1.0, 0.1});
    sim.add_body(Body{Eigen::Vector3d( 1, 0, 0), Eigen::Vector3d(0,  0.5, 0), zero, 1.0, 0.1});

    const double T = 4.0 * M_PI;
    const int steps = static_cast<int>(10 * T / dt);        // 10 orbits

    const double e0 = totalEnergy(sim.bodies());
    double maxRelDrift = 0.0, maxSepError = 0.0;

    for (int s = 0; s < steps; ++s) {
        if (render.shouldClose()) break;
        sim.step();
        render.draw(sim.bodies());
        double e = totalEnergy(sim.bodies());
        maxRelDrift = std::max(maxRelDrift, std::abs((e - e0) / e0));
        double sep = (sim.bodies()[1].pos - sim.bodies()[0].pos).norm();
        maxSepError = std::max(maxSepError, std::abs(sep - 2.0));   // should stay at 2
    }

    double pDrift = totalMomentum(sim.bodies()).norm();             // started at 0
    bool ok = maxRelDrift < maxDrift && pDrift < 1e-9;

    std::cout << name << "\n"
              << "  max |ΔE/E|        : " << maxRelDrift << "\n"
              << "  max |sep - 2|     : " << maxSepError << "\n"
              << "  |total momentum|  : " << pDrift << "\n"
              << "  " << (ok ? "PASS" : "FAIL") << "\n\n";
    return ok;
}

int main() {
    bool ok = true;
    ok &= runTest("Leapfrog",            std::make_unique<Leapfrog>(),          0.01, 1e-3);
    ok &= runTest("Semi-implicit Euler", std::make_unique<SemiImplicit>(), 0.01, 5e-2);
    return ok ? 0 : 1;
}

/*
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
}*/
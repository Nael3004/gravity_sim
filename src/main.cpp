#include <iostream>
#include <Eigen/Dense>
#include "body.h"
#include "renderer.h"
#include "sim.h"


constexpr double G = 1.0;
constexpr double EPS = 0.0;
constexpr double dt = 0.01; 

int main() {
    Renderer render(800,600);

    Simulation sim(dt, std::make_unique<DirectSummation>(G, EPS), std::make_unique<Leapfrog>());

    const Eigen::Vector3d zero = Eigen::Vector3d::Zero();
    sim.add_body(Body{Eigen::Vector3d(-1, 0, 0), Eigen::Vector3d(0, -0.5, 0), zero, 1.0, 0.1});
    sim.add_body(Body{Eigen::Vector3d( 1, 0, 0), Eigen::Vector3d(0,  0.5, 0), zero, 1.0, 0.1});

    while (!render.shouldClose()) {
        sim.advance(render.beginFrame());
        render.draw(sim.bodies());
    }
    return 0;
}
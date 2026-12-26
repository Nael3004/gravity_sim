#include <iostream>
#include <Eigen/Dense>
#include "body.h"
#include "sim.h"


constexpr double G = 1.0;
constexpr double EPS = 0.0; 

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

    const double e0 = sim.totalEnergy();
    double maxRelDrift = 0.0, maxSepError = 0.0;

    for (int s = 0; s < steps; ++s) {
        //if (render.shouldClose()) break;
        sim.step();
        //render.draw(sim.bodies());
        double e = sim.totalEnergy();
        maxRelDrift = std::max(maxRelDrift, std::abs((e - e0) / e0));
        double sep = (sim.bodies()[1].pos - sim.bodies()[0].pos).norm();
        maxSepError = std::max(maxSepError, std::abs(sep - 2.0));   // should stay at 2
    }

    double pDrift = sim.totalMomentum();             // started at 0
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
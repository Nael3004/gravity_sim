#include "sim.h"

Simulation::Simulation(double dt, std::unique_ptr<ForceCalculator> force, std::unique_ptr<Integrator> integrator) {
    this->dt = dt;
    bodies_ = std::vector<Body>();
    force_ = std::move(force);
    integrator_ = std::move(integrator);
};

void Simulation::step() {
    integrator_->step(bodies_, dt, *force_);
};

void Simulation::add_body(const Body &b) {
    bodies_.push_back(b);
};

double Simulation::totalKinetic() const {
    double ke = 0;
    for (Body b : bodies_) {
        ke += b.k_energy();
    }
    return ke;
};

double Simulation::totalMomentum() const {
    double momentum = 0;
    for (Body b : bodies_) {
        momentum +=  b.momentum();
    }
    return momentum;
};
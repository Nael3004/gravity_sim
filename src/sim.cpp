#include "sim.h"

Simulation::Simulation(double dt, std::unique_ptr<ForceCalculator> force, std::unique_ptr<Integrator> integrator) {
    this->dt = dt;
    bodies_ = std::vector<Body>();
    force_ = std::move(force);
    integrator_ = std::move(integrator);
}

void Simulation::step() {
    integrator_->step(bodies_, dt, *force_);
}

void Simulation::advance(double frameTime) {
    accumulator_ += frameTime * timeScale_;
    int n = 0;
    while (accumulator_ >= dt && n < maxUpdatePerFrame_) {
        step();
        accumulator_ -= dt;
        ++n;
    }
    if (n == maxUpdatePerFrame_) accumulator_ = 0;   // drop the backlog
}

void Simulation::add_body(const Body &b) {
    bodies_.push_back(b);
}

double Simulation::totalKinetic() const {
    double ke = 0;
    for (const Body& b : bodies_) {
        ke += b.k_energy();
    }
    return ke;
}

double Simulation::totalMomentum() const {
    Eigen::Vector3d momentum = Eigen::Vector3d::Zero();
    for (const Body& b : bodies_) {
        momentum +=  b.mass * b.vel;
    }
    return momentum.norm();
}

double Simulation::totalEnergy() const {
    double e = 0.0;
    double G = force_->getG();
    double EPS2 = force_->getEps2();
    for (size_t i = 0; i < bodies_.size(); ++i) {
        e += 0.5 * bodies_[i].mass * bodies_[i].vel.squaredNorm();
        for (size_t j = i + 1; j < bodies_.size(); ++j) {
            double r = std::sqrt((bodies_[j].pos - bodies_[i].pos).squaredNorm() + EPS2);
            e -= G * bodies_[i].mass * bodies_[j].mass / r;
        }
    }
    return e;
}
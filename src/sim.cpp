#include "sim.h"

Simulation::Simulation(double dt, double G = 1.0, double softening = 0.05) {
    this->dt = dt;
    this->G = G;
    this->eps = softening;
    bodies_ = std::vector<Body>();
};

void Simulation::step() {
    
};

void Simulation::direct_sum() {
    double eps2 = eps * eps;
    for (Body b1: bodies_) {
        Eigen::Vector3d acc = Eigen::Vector3d::Zero();
        for (Body b2: bodies_) {
            //if (b1 == b2) continue; //is?
            Eigen::Vector3d r = b2.pos - b1.pos;
            float d2 = r.squaredNorm() + eps2;
            float invD = 1.0f / std::sqrt(d2);
            acc += G * b2.mass * r * (invD * invD * invD);
        }
        b1.acc = acc;
    }
};

void Simulation::semi_implicit(){
    direct_sum(); //replace with f calc pointer
    for (Body b: bodies_) {
        b.vel += + dt * b.acc;
        b.pos += + dt * b.vel;
    }

};

void Simulation::leapfrog() {
    for (Body b: bodies_) {
        b.vel += 0.5f * dt * b.acc;
        b.pos += 0.5f * dt * b.vel;
    }
    direct_sum(); //replace with f calc pointer
    for (Body b: bodies_) {
        b.vel += 0.5f * dt * b.acc;
    }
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
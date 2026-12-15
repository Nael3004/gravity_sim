#include "leapfrog.h"


void Leapfrog::step(std::vector<Body>& bodies, double dt, ForceCalculator& force) {
    if (!init) {force.compute(bodies); init = true;}
    for (Body& b: bodies) {
        b.vel += 0.5 * dt * b.acc;
        b.pos += 1 * dt * b.vel;
    }
    force.compute(bodies);
    for (Body& b: bodies) {
        b.vel += 0.5 * dt * b.acc;
    }
};
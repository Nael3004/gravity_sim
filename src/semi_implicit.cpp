#include "semi_implicit.h"

void SemiImplicit::step(std::vector<Body>& bodies, double dt, ForceCalculator& force){
    force.compute(bodies);
    for (Body& b: bodies) {
        b.vel += dt * b.acc;
        b.pos += dt * b.vel;
    }
};
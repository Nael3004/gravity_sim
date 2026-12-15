#pragma once
#include <vector>
#include "body.h"

class Simulation {
    public:
        Simulation(double dt, double G, double softening);

        void add_body(const Body& b);
        void step();

        void direct_sum();

        void semi_implicit();
        void leapfrog();

        const std::vector<Body>& bodies() const {return bodies_;};
        double totalKinetic() const;
        double totalMomentum() const;
    private:
        std::vector<Body> bodies_;
        double dt, G, eps;
        double t;
};


#pragma once
#include <vector>
#include <memory>
#include <cmath>
#include "body.h"
#include "direct_sum.h"
#include "semi_implicit.h"
#include "leapfrog.h"

class Simulation {
    public:
        Simulation(double dt,
            std::unique_ptr<ForceCalculator> force = std::make_unique<DirectSummation>(), 
            std::unique_ptr<Integrator> integrator = std::make_unique<Leapfrog>());

        void add_body(const Body& b);
        void advance(double frameTime);
        void step();

        const std::vector<Body>& bodies() const {return bodies_;};
        double totalKinetic() const;
        double totalMomentum() const;
        double totalEnergy() const;
    private:
        std::vector<Body> bodies_;
        double dt;
        std::unique_ptr<ForceCalculator> force_;
        std::unique_ptr<Integrator> integrator_;
        bool paused;
        double accumulator_ = 0.0;
        int maxUpdatePerFrame_ = 10;
        double timeScale_ = 1.0;
};


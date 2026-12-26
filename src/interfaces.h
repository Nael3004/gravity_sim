#pragma once
#include <vector>
#include "body.h"

class ForceCalculator {
public:
    virtual ~ForceCalculator() = default;
    virtual void compute(std::vector<Body>& bodies) = 0; 
    virtual double getG() = 0;
    virtual double getEps2() = 0;
};

class Integrator {
public:
    virtual ~Integrator() = default;
    virtual void step(std::vector<Body>& bodies, double dt, ForceCalculator& force) = 0;
};
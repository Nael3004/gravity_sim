#pragma once
#include <vector>
#include "interfaces.h"

class SemiImplicit : public Integrator {
public:
    void step(std::vector<Body>& bodies, double dt, ForceCalculator& force) override;
};
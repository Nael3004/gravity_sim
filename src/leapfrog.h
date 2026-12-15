#pragma once
#include <vector>
#include "interfaces.h"

class Leapfrog : public Integrator {
public:
    void step(std::vector<Body>& bodies, double dt, ForceCalculator& force) override;
private:
    bool init = false;
};
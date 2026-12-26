#pragma once
#include "interfaces.h"

class DirectSummation : public ForceCalculator {
public:
    DirectSummation(double G = 1.0, double softening = 0.05)
        : G_(G), eps2_(softening * softening) {}

    void compute(std::vector<Body>& bodies) override;     // the O(N²) loop
    double getG() override {return G_;};
    double getEps2() override {return eps2_;};

private:
    double G_, eps2_;
};
#include "direct_sum.h"

void DirectSummation::compute(std::vector<Body>& bodies) {
    for (Body& b : bodies) b.acc.setZero();

    int size = bodies.size();

    for (int i = 0;i < size; ++i) {
        const Body& b1 = bodies[i];
        for (int j = i + 1; j < size; ++j) {
            const Body& b2 = bodies[j];
            Eigen::Vector3d r = b2.pos - b1.pos;
            double d2 = r.squaredNorm() + eps2_;
            double invD3 = 1.0 / (d2 * std::sqrt(d2));
            bodies[i].acc += G_ * b2.mass * r * invD3;
            bodies[j].acc -= G_ * b1.mass * r * invD3;

        }
    }
};
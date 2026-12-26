#pragma once
#include <Eigen/Dense>

struct Body {
    Eigen::Vector3d pos;
    Eigen::Vector3d vel;
    Eigen::Vector3d acc = Eigen::Vector3d::Zero();
    double mass;
    double radius;

    double k_energy() const {return (mass * vel.squaredNorm()) / 2;}; 
    double momentumScalar() const {return (mass * vel.norm());};
};
#pragma once
#include <memory>
#include <string>
#include <cstdint>
#include <glm/glm.hpp>
#include "sim.h"
#include "trail.h"
#include "body.h"

using BodyId = std::uint32_t;          // 0 is reserved as "invalid"

struct BodyStyle {
    glm::vec3 color{1.0f};
    float displayRadius = 0.05f;
    std::string name;
    std::unique_ptr<Trail> trail;      // optional
};

class Scene {
    public:
        explicit Scene(Simulation sim) : sim_(std::move(sim)) {}

        BodyId addBody(const Body& b, BodyStyle s) {
            sim_.add_body(b);
            styles_.push_back(std::move(s));
            ids_.push_back(nextId_);
            return nextId_++;              // never reused
        }

        const Body* body(BodyId id) const;     // nullptr if the id is stale
        BodyStyle*  style(BodyId id);

        Simulation& sim() { return sim_; }
        const std::vector<BodyStyle>& styles() const { return styles_; }
    private:
        Simulation sim_;
        std::vector<BodyStyle> styles_;    // same index as sim_.bodies()
        std::vector<BodyId> ids_;          // same index again
        BodyId nextId_ = 1;
};
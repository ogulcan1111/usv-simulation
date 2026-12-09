#pragma once
#include "Config.hpp"
#include "SharedState.hpp"
#include <vector>

struct Scenario {
    GpsData start;
    GpsData goal;
    std::vector<Obstacle> obstacles;
};

class ScenarioGenerator {
public:
    static Scenario generate(const Config& config);
};

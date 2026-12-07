#pragma once
#include "Config.hpp"
#include "Sensor.hpp"
#include <random>

class DistanceSensor : public Sensor {
public:
    DistanceSensor(const Config& config, std::weak_ptr<SharedState> state);
    ~DistanceSensor() override { stop(); }

protected:
    void sample(SharedState& state) override;

private:
    std::mt19937 rng_;
    std::uniform_real_distribution<double> distance_;
};

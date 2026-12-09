#pragma once
#include "Config.hpp"
#include "Sensor.hpp"
#include <random>
#include <vector>

class DistanceSensor : public Sensor {
public:
    DistanceSensor(const Config& config, std::weak_ptr<SharedState> state);
    ~DistanceSensor() override { stop(); }

protected:
    void sample(SharedState& state) override;

private:
    std::vector<double> rayAngles_;
    double maxRange_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> noise_;
};

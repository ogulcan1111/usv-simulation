#pragma once
#include "Config.hpp"
#include "Sensor.hpp"
#include <random>

class GpsSensor : public Sensor {
public:
    GpsSensor(const Config& config, std::weak_ptr<SharedState> state);
    ~GpsSensor() override { stop(); }

protected:
    void sample(SharedState& state) override;

private:
    GpsData position_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> drift_;
};

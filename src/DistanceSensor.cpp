#include "DistanceSensor.hpp"
#include <spdlog/spdlog.h>

DistanceSensor::DistanceSensor(const Config& c, std::weak_ptr<SharedState> state)
    : Sensor("Distance", std::chrono::milliseconds(c.get<int>("distance", "period_ms")), std::move(state)),
      rng_(std::random_device{}()),
      distance_(c.get<double>("distance", "min_m"), c.get<double>("distance", "max_m")) {}

void DistanceSensor::sample(SharedState& state) {
    double d = distance_(rng_);
    state.setDistance(d);
    spdlog::debug("Mesafe: {:.2f} m", d);
}

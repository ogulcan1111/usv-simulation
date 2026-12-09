#include "GpsSensor.hpp"
#include <spdlog/spdlog.h>

GpsSensor::GpsSensor(const Config& c, std::weak_ptr<SharedState> state)
    : Sensor("GPS", c.scaledPeriod("gps", "period_ms"), std::move(state)),
      position_{c.get<double>("gps", "start_lat"), c.get<double>("gps", "start_lon")},
      rng_(std::random_device{}()),
      drift_(-c.get<double>("gps", "drift"), c.get<double>("gps", "drift")) {}

void GpsSensor::sample(SharedState& state) {
    GpsData realPos = state.truePosition();
    position_.latitude  = realPos.latitude  + drift_(rng_);
    position_.longitude = realPos.longitude + drift_(rng_);
    state.setGps(position_);
    spdlog::debug("GPS: {:.6f}, {:.6f}", position_.latitude, position_.longitude);
}
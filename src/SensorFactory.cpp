#include "SensorFactory.hpp"
#include "DistanceSensor.hpp"
#include "GpsSensor.hpp"
#include <stdexcept>

std::unique_ptr<Sensor> SensorFactory::create(const std::string& type, const Config& config,
                                              std::weak_ptr<SharedState> state) {
    if (type == "gps")      return std::make_unique<GpsSensor>(config, state);
    if (type == "distance") return std::make_unique<DistanceSensor>(config, state);
    throw std::runtime_error("Bilinmeyen sensor turu: " + type);
}

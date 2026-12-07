#pragma once
#include "Config.hpp"
#include "Sensor.hpp"
#include <memory>
#include <string>

class SensorFactory {
public:
    static std::unique_ptr<Sensor> create(const std::string& type, const Config& config,
                                          std::weak_ptr<SharedState> state);
};

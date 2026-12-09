#include "Config.hpp"
#include <algorithm>
#include <fstream>
#include <stdexcept>

Config::Config(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Config dosyasi acilamadi: " + path);
    }
    data_ = nlohmann::json::parse(file);
}

std::chrono::milliseconds Config::scaledPeriod(const std::string& section,
                                               const std::string& key) const {
    const double periodMs = get<double>(section, key);
    const double scale = get<double>("simulation", "time_scale");
    const auto minSleep = std::chrono::milliseconds(get<int>("simulation", "min_sleep_ms"));
    const auto scaled = std::chrono::milliseconds(static_cast<long long>(periodMs / scale));
    return std::max(scaled, minSleep);
}

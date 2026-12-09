#pragma once
#include <chrono>
#include <nlohmann/json.hpp>
#include <string>

class Config {
public:
    explicit Config(const std::string& path);

    template <typename T>
    T get(const std::string& section, const std::string& key) const {
        return data_.at(section).at(key).get<T>();
    }

    // Config'teki periyodu simulation.time_scale'e bolup gercek bekleme suresini verir
    std::chrono::milliseconds scaledPeriod(const std::string& section,
                                           const std::string& key) const;

private:
    nlohmann::json data_;
};

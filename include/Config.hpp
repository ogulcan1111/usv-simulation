#pragma once
#include <nlohmann/json.hpp>
#include <string>

class Config {
public:
    explicit Config(const std::string& path);

    template <typename T>
    T get(const std::string& section, const std::string& key) const {
        return data_.at(section).at(key).get<T>();
    }

private:
    nlohmann::json data_;
};

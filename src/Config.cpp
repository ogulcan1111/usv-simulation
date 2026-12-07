#include "Config.hpp"
#include <fstream>
#include <stdexcept>

Config::Config(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Config dosyasi acilamadi: " + path);
    }
    data_ = nlohmann::json::parse(file);
}

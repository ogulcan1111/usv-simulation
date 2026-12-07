#include "StrategyFactory.hpp"
#include "AvoidStrategy.hpp"
#include "StraightStrategy.hpp"
#include <stdexcept>
#include <string>

std::unique_ptr<NavigationStrategy> StrategyFactory::create(const Config& config) {
    const auto name = config.get<std::string>("navigation", "strategy");
    if (name == "avoid")    return std::make_unique<AvoidStrategy>(config);
    if (name == "straight") return std::make_unique<StraightStrategy>(config);
    throw std::runtime_error("Bilinmeyen strateji: " + name);
}

#pragma once
#include "Config.hpp"
#include "NavigationStrategy.hpp"
#include <memory>

class StrategyFactory {
public:
    static std::unique_ptr<NavigationStrategy> create(const Config& config);
};

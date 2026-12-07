#pragma once
#include "Config.hpp"
#include "NavigationStrategy.hpp"

class StraightStrategy : public NavigationStrategy {
public:
    explicit StraightStrategy(const Config& config);
    Command decide(const Snapshot& snapshot) const override;

private:
    double cruiseSpeed_;
};

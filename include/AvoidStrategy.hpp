#pragma once
#include "Config.hpp"
#include "NavigationStrategy.hpp"

class AvoidStrategy : public NavigationStrategy {
public:
    explicit AvoidStrategy(const Config& config);
    Command decide(const Snapshot& snapshot) const override;

private:
    double safeDistance_;
    double cruiseSpeed_;
    double slowSpeed_;
    double turnRate_;
};

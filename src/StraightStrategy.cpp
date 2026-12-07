#include "StraightStrategy.hpp"

StraightStrategy::StraightStrategy(const Config& c)
    : cruiseSpeed_(c.get<double>("navigation", "cruise_speed")) {}

Command StraightStrategy::decide(const Snapshot&) const {
    return Command{cruiseSpeed_, 0.0};
}

#include "AvoidStrategy.hpp"

AvoidStrategy::AvoidStrategy(const Config& c)
    : safeDistance_(c.get<double>("navigation", "safe_distance_m")),
      cruiseSpeed_(c.get<double>("navigation", "cruise_speed")),
      slowSpeed_(c.get<double>("navigation", "slow_speed")),
      turnRate_(c.get<double>("navigation", "turn_rate_deg")) {}

Command AvoidStrategy::decide(const Snapshot& s) const {
    if (s.distance < safeDistance_) return Command{slowSpeed_, turnRate_};
    return Command{cruiseSpeed_, 0.0};
}

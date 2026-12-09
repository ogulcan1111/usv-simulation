#include "AvoidStrategy.hpp"
#include "MathUtils.hpp"
#include <algorithm>
#include <cmath>

AvoidStrategy::AvoidStrategy(const Config& c)
    : safeDistance_(c.get<double>("navigation", "safe_distance_m")),
      cruiseSpeed_(c.get<double>("navigation", "cruise_speed")),
      slowSpeed_(c.get<double>("navigation", "slow_speed")),
      turnRate_(c.get<double>("navigation", "turn_rate_deg")),
      steerGain_(c.get<double>("navigation", "steer_gain")),
      slowRatio_(c.get<double>("navigation", "slow_ratio")),
      hysteresis_(c.get<double>("navigation", "hysteresis")),
      arrivalRadius_(c.get<double>("physics", "arrival_radius_m")),
      metersPerDegLat_(c.get<double>("physics", "meters_per_deg_lat")),
      clearanceRays_(c.get<std::size_t>("navigation", "clearance_rays")),
      rayAngles_(MathUtils::sweepAngles(c.get<std::size_t>("distance", "ray_count"),
                                        c.get<double>("distance", "fov_deg"))),
      rayStep_(rayAngles_.size() > 1 ? rayAngles_[1] - rayAngles_[0] : 0.0) {}

double AvoidStrategy::clampSteer(double angleDeg) const {
    return std::clamp(steerGain_ * angleDeg, -turnRate_, turnRate_);
}

double AvoidStrategy::effectiveRange(const std::vector<double>& ranges,
                                     std::size_t index) const {
    const std::size_t lo = index > clearanceRays_ ? index - clearanceRays_ : 0;
    const std::size_t hi = std::min(index + clearanceRays_, ranges.size() - 1);
    return *std::min_element(ranges.begin() + static_cast<std::ptrdiff_t>(lo),
                             ranges.begin() + static_cast<std::ptrdiff_t>(hi) + 1);
}

Command AvoidStrategy::decide(const Snapshot& s) const {
    const auto toGoal = MathUtils::offsetMeters(s.gps.latitude, s.gps.longitude,
                                                s.goal.latitude, s.goal.longitude,
                                                metersPerDegLat_);
    if (std::hypot(toGoal.north, toGoal.east) < arrivalRadius_) {
        return Command{};
    }

    const double goalBearing = MathUtils::radToDeg(std::atan2(toGoal.east, toGoal.north));
    const double goalRel = MathUtils::wrap180(goalBearing - s.heading_deg);

    if (s.ranges.empty() || s.ranges.size() != rayAngles_.size()) {
        return Command{slowSpeed_, clampSteer(goalRel)};
    }

    // 1. Hedefe ceken birim vektor (tekne koordinat sisteminde: ileri=x, sag=y)
    const double goalRad = MathUtils::degToRad(goalRel);
    double vecForward = std::cos(goalRad) * 1.5;
    double vecRight   = std::sin(goalRad) * 1.5;

    // 2. Her sonar isinindaki engelden itici + tegetsel kacis kuvveti ekle
    double minFrontDist = 100.0;
    for (std::size_t i = 0; i < rayAngles_.size(); ++i) {
        const double d = s.ranges[i];
        if (std::abs(rayAngles_[i]) < 55.0) {
            minFrontDist = std::min(minFrontDist, d);
        }
        if (d >= safeDistance_) continue;

        const double rad = MathUtils::degToRad(rayAngles_[i]);
        const double weight = std::pow((safeDistance_ - d) / safeDistance_, 2.0) * 3.5;

        // Engelden geriye dogru itme
        vecForward -= std::cos(rad) * weight;
        vecRight   -= std::sin(rad) * weight;

        // Engele dik tegetsel yonlendirme (spiral cizmeyi onler)
        const double side = (rayAngles_[i] < 0.0) ? 1.0 : -1.0;
        vecForward += std::abs(std::sin(rad)) * weight * 0.6;
        vecRight   += side * std::cos(rad) * weight * 1.2;
    }

    // 3. Bileske vektorun acisini hesapla ve maksimum +/- 75 derece ile sinirla
    double desiredRel = MathUtils::radToDeg(std::atan2(vecRight, vecForward));
    desiredRel = std::clamp(desiredRel, -75.0, 75.0);

    const double speed = (minFrontDist < safeDistance_ * 0.65) ? slowSpeed_ : cruiseSpeed_;
    return Command{speed, clampSteer(desiredRel)};
}
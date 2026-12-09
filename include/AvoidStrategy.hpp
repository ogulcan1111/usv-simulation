#pragma once
#include "Config.hpp"
#include "NavigationStrategy.hpp"
#include <cstddef>
#include <vector>

// Hedefe en yakin "bos" sonar isinini secip o yone doner.
class AvoidStrategy : public NavigationStrategy {
public:
    explicit AvoidStrategy(const Config& config);
    Command decide(const Snapshot& snapshot) const override;

private:
    double effectiveRange(const std::vector<double>& ranges, std::size_t index) const;
    double clampSteer(double angleDeg) const;

    double safeDistance_;
    double cruiseSpeed_;
    double slowSpeed_;
    double turnRate_;
    double steerGain_;
    double slowRatio_;
    double hysteresis_;
    double arrivalRadius_;
    double metersPerDegLat_;
    std::size_t clearanceRays_;
    std::vector<double> rayAngles_;
    double rayStep_;
    // Sadece kontrolcu thread'i cagirir; titresimi azaltmak icin son secilen aciyi hatirlar
    mutable double lastAngle_{};
};

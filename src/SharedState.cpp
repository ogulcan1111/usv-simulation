#include "SharedState.hpp"
#include "MathUtils.hpp"
#include <algorithm>
#include <cmath>

void SharedState::initEnvironment(const EnvParams& params, const GpsData& startPos,
                                  const GpsData& goalPos, double startHeadingDeg,
                                  std::vector<Obstacle> obstacles) {
    std::lock_guard<std::mutex> lock(mutex_);
    params_ = params;
    truePosition_ = startPos;
    goal_ = goalPos;
    gps_ = startPos;
    headingDeg_ = startHeadingDeg;
    obstacles_ = std::move(obstacles);
}

void SharedState::updateKinematics(double dt_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (outcome_ != Outcome::Running) return;

    simTime_ += dt_seconds;
    headingDeg_ = MathUtils::wrap360(headingDeg_ + command_.heading_change * dt_seconds);

    const double rad = MathUtils::degToRad(headingDeg_);
    const double moved = command_.speed * dt_seconds;
    const auto next = MathUtils::moveByMeters(truePosition_.latitude, truePosition_.longitude,
                                              moved * std::cos(rad), moved * std::sin(rad),
                                              params_.metersPerDegLat);
    truePosition_.latitude = next.latitude;
    truePosition_.longitude = next.longitude;

    for (const auto& obs : obstacles_) {
        const auto o = MathUtils::offsetMeters(truePosition_.latitude, truePosition_.longitude,
                                               obs.latitude, obs.longitude,
                                               params_.metersPerDegLat);
        if (std::hypot(o.north, o.east) < obs.radius_m + params_.vehicleRadiusM) {
            outcome_ = Outcome::Collision;
            return;
        }
    }

    const auto g = MathUtils::offsetMeters(truePosition_.latitude, truePosition_.longitude,
                                           goal_.latitude, goal_.longitude,
                                           params_.metersPerDegLat);
    if (std::hypot(g.north, g.east) < params_.arrivalRadiusM) {
        outcome_ = Outcome::GoalReached;
    }
}

void SharedState::setGps(const GpsData& gps) {
    std::lock_guard<std::mutex> lock(mutex_);
    gps_ = gps;
}

void SharedState::setRanges(std::vector<double> ranges) {
    std::lock_guard<std::mutex> lock(mutex_);
    distance_ = ranges.empty() ? 0.0 : *std::min_element(ranges.begin(), ranges.end());
    ranges_ = std::move(ranges);
}

void SharedState::setCommand(const Command& command) {
    std::lock_guard<std::mutex> lock(mutex_);
    command_ = command;
}

GpsData SharedState::truePosition() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return truePosition_;
}

double SharedState::headingDeg() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return headingDeg_;
}

Outcome SharedState::outcome() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return outcome_;
}

double SharedState::simTime() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return simTime_;
}

const std::vector<Obstacle>& SharedState::obstacles() const { return obstacles_; }
const EnvParams& SharedState::params() const { return params_; }

Snapshot SharedState::snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    Snapshot s;
    s.gps = gps_;
    s.true_position = truePosition_;
    s.goal = goal_;
    s.heading_deg = headingDeg_;
    s.distance = distance_;
    s.ranges = ranges_;
    s.last_command = command_;
    s.sim_time = simTime_;
    return s;
}

Command SharedState::command() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return command_;
}

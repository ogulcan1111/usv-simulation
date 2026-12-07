#include "SharedState.hpp"

void SharedState::setGps(const GpsData& gps) {
    std::lock_guard<std::mutex> lock(mutex_);
    gps_ = gps;
}

void SharedState::setDistance(double distance) {
    std::lock_guard<std::mutex> lock(mutex_);
    distance_ = distance;
}

void SharedState::setCommand(const Command& command) {
    std::lock_guard<std::mutex> lock(mutex_);
    command_ = command;
}

Snapshot SharedState::snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return Snapshot{gps_, distance_};
}

Command SharedState::command() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return command_;
}

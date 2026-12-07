#pragma once
#include <mutex>

struct GpsData  { double latitude{};  double longitude{}; };
struct Command  { double speed{};     double heading_change{}; };
struct Snapshot { GpsData gps;        double distance{}; };

class SharedState {
public:
    void setGps(const GpsData& gps);
    void setDistance(double distance);
    void setCommand(const Command& command);
    Snapshot snapshot() const;
    Command command() const;

private:
    mutable std::mutex mutex_;
    GpsData gps_{};
    double distance_{};
    Command command_{};
};

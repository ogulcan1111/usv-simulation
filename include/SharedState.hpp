#pragma once
#include <mutex>
#include <vector>

struct GpsData  { double latitude{};  double longitude{}; };
struct Command  { double speed{};     double heading_change{}; };
struct Obstacle { double latitude{};  double longitude{}; double radius_m{}; };

struct EnvParams {
    double metersPerDegLat{};
    double arrivalRadiusM{};
    double vehicleRadiusM{};
};

enum class Outcome { Running, GoalReached, Collision };

struct Snapshot {
    GpsData gps;
    GpsData true_position;
    GpsData goal;
    double heading_deg{};
    double distance{};
    std::vector<double> ranges;
    Command last_command;
    double sim_time{};
};

class SharedState {
public:
    void initEnvironment(const EnvParams& params, const GpsData& startPos,
                         const GpsData& goalPos, double startHeadingDeg,
                         std::vector<Obstacle> obstacles);
    void updateKinematics(double dt_seconds);

    void setGps(const GpsData& gps);
    void setRanges(std::vector<double> ranges);
    void setCommand(const Command& command);

    GpsData truePosition() const;
    double headingDeg() const;
    Outcome outcome() const;
    double simTime() const;

    // Bu ikisi initEnvironment'tan sonra degismez, thread'ler baslamadan once kurulur
    const std::vector<Obstacle>& obstacles() const;
    const EnvParams& params() const;

    Snapshot snapshot() const;
    Command command() const;

private:
    mutable std::mutex mutex_;
    EnvParams params_{};
    GpsData truePosition_{};
    GpsData goal_{};
    double headingDeg_{};
    GpsData gps_{};
    double distance_{};
    std::vector<double> ranges_;
    Command command_{};
    std::vector<Obstacle> obstacles_;
    Outcome outcome_{Outcome::Running};
    double simTime_{};
};

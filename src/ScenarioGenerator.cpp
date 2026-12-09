#include "ScenarioGenerator.hpp"
#include "MathUtils.hpp"
#include <nlohmann/json.hpp>
#include <cmath>
#include <fstream>
#include <random>

namespace {
struct LocalObstacle { double north; double east; double radius; };
}

Scenario ScenarioGenerator::generate(const Config& c) {
    const double mLat = c.get<double>("physics", "meters_per_deg_lat");
    const double arrival = c.get<double>("physics", "arrival_radius_m");
    const long long seed = c.get<long long>("scenario", "seed");

    std::mt19937 rng(seed >= 0 ? static_cast<unsigned>(seed) : std::random_device{}());

    Scenario sc;
    sc.start = GpsData{c.get<double>("gps", "start_lat"), c.get<double>("gps", "start_lon")};

    const double goalLateralMax = c.get<double>("scenario", "goal_lateral_max_m");
    std::uniform_real_distribution<double> goalEast(-goalLateralMax, goalLateralMax);
    const double goalNorth = c.get<double>("scenario", "goal_distance_m");
    const double goalEastM = goalEast(rng);
    const auto g = MathUtils::moveByMeters(sc.start.latitude, sc.start.longitude, goalNorth,
                                           goalEastM, mLat);
    sc.goal = GpsData{g.latitude, g.longitude};

    const double eastRange = c.get<double>("scenario", "obstacle_east_range_m");
    std::uniform_real_distribution<double> northDist(c.get<double>("scenario", "obstacle_north_min_m"),
                                                     c.get<double>("scenario", "obstacle_north_max_m"));
    std::uniform_real_distribution<double> eastDist(-eastRange, eastRange);
    std::uniform_real_distribution<double> radDist(c.get<double>("scenario", "radius_min_m"),
                                                   c.get<double>("scenario", "radius_max_m"));
    const double minGap = c.get<double>("scenario", "min_gap_m");
    const double goalClear = c.get<double>("scenario", "goal_clearance_m");
    const std::size_t wanted = c.get<std::size_t>("scenario", "obstacle_count");
    const int maxAttempts = c.get<int>("scenario", "max_attempts");

    std::vector<LocalObstacle> local;
    for (int attempt = 0; attempt < maxAttempts && local.size() < wanted; ++attempt) {
        LocalObstacle cand{northDist(rng),
                           local.empty() ? c.get<double>("scenario", "first_obstacle_east_m")
                                         : eastDist(rng),
                           radDist(rng)};

        // Hedefi kapatmasin
        if (std::hypot(cand.north - goalNorth, cand.east - goalEastM) <
            cand.radius + arrival + goalClear) continue;

        bool tooClose = false;
        for (const auto& e : local) {
            if (std::hypot(cand.north - e.north, cand.east - e.east) < cand.radius + e.radius + minGap) {
                tooClose = true;
                break;
            }
        }
        if (!tooClose) local.push_back(cand);
    }

    nlohmann::json json;
    json["goal"] = {{"lat", sc.goal.latitude}, {"lon", sc.goal.longitude}};
    json["obstacles"] = nlohmann::json::array();
    for (const auto& o : local) {
        const auto p = MathUtils::moveByMeters(sc.start.latitude, sc.start.longitude, o.north,
                                               o.east, mLat);
        sc.obstacles.push_back(Obstacle{p.latitude, p.longitude, o.radius});
        json["obstacles"].push_back({{"lat", p.latitude}, {"lon", p.longitude}, {"radius_m", o.radius}});
    }

    std::ofstream out(c.get<std::string>("scenario", "output_json"));
    out << json.dump(2);
    return sc;
}

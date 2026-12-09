#include "DistanceSensor.hpp"
#include "MathUtils.hpp"
#include <spdlog/spdlog.h>
#include <algorithm>
#include <cmath>

DistanceSensor::DistanceSensor(const Config& c, std::weak_ptr<SharedState> state)
    : Sensor("Distance", c.scaledPeriod("distance", "period_ms"), std::move(state)),
      rayAngles_(MathUtils::sweepAngles(c.get<std::size_t>("distance", "ray_count"),
                                        c.get<double>("distance", "fov_deg"))),
      maxRange_(c.get<double>("distance", "max_range_m")),
      rng_(std::random_device{}()),
      noise_(-c.get<double>("distance", "noise_m"), c.get<double>("distance", "noise_m")) {}

void DistanceSensor::sample(SharedState& state) {
    const GpsData pos = state.truePosition();
    const double heading = state.headingDeg();
    const double metersPerDegLat = state.params().metersPerDegLat;

    std::vector<double> ranges(rayAngles_.size(), maxRange_);

    for (std::size_t i = 0; i < rayAngles_.size(); ++i) {
        const double bearing = MathUtils::degToRad(heading + rayAngles_[i]);
        const double dirNorth = std::cos(bearing);
        const double dirEast = std::sin(bearing);

        for (const auto& obs : state.obstacles()) {
            const auto o = MathUtils::offsetMeters(pos.latitude, pos.longitude, obs.latitude,
                                                   obs.longitude, metersPerDegLat);
            const double centerDistSq = o.north * o.north + o.east * o.east;
            const double radiusSq = obs.radius_m * obs.radius_m;

            if (centerDistSq < radiusSq) {      // engelin icindeyiz
                ranges[i] = 0.0;
                continue;
            }
            const double along = o.north * dirNorth + o.east * dirEast;
            if (along <= 0.0) continue;         // engel isinin arkasinda

            const double perpSq = centerDistSq - along * along;
            if (perpSq >= radiusSq) continue;   // isin engeli ucundan ucuna kaciriyor

            ranges[i] = std::min(ranges[i], along - std::sqrt(radiusSq - perpSq));
        }
        ranges[i] = std::clamp(ranges[i] + noise_(rng_), 0.0, maxRange_);
    }

    state.setRanges(std::move(ranges));
}

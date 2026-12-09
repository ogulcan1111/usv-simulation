#include "MathUtils.hpp"
#include <cmath>
#include <numbers>

namespace {
// Matematiksel tanim: yarim tur = 180 derece (ayarlanabilir bir parametre degil)
constexpr double kHalfTurnDeg = 180.0;
constexpr double kFullTurnDeg = 2.0 * kHalfTurnDeg;
}

namespace MathUtils {

double degToRad(double deg) { return deg * std::numbers::pi / kHalfTurnDeg; }
double radToDeg(double rad) { return rad * kHalfTurnDeg / std::numbers::pi; }

double wrap360(double deg) {
    double r = std::fmod(deg, kFullTurnDeg);
    if (r < 0.0) r += kFullTurnDeg;
    return r;
}

double wrap180(double deg) { return std::remainder(deg, kFullTurnDeg); }

LocalOffset offsetMeters(double fromLat, double fromLon, double toLat, double toLon,
                         double metersPerDegLat) {
    const double metersPerDegLon = metersPerDegLat * std::cos(degToRad(fromLat));
    return LocalOffset{(toLat - fromLat) * metersPerDegLat,
                       (toLon - fromLon) * metersPerDegLon};
}

LatLon moveByMeters(double lat, double lon, double north, double east,
                    double metersPerDegLat) {
    const double metersPerDegLon = metersPerDegLat * std::cos(degToRad(lat));
    return LatLon{lat + north / metersPerDegLat, lon + east / metersPerDegLon};
}

std::vector<double> sweepAngles(std::size_t count, double fovDeg) {
    std::vector<double> angles(count, 0.0);
    if (count < 2) return angles;
    const double step = fovDeg / static_cast<double>(count - 1);
    for (std::size_t i = 0; i < count; ++i) {
        angles[i] = -fovDeg / 2.0 + static_cast<double>(i) * step;
    }
    return angles;
}

}  // namespace MathUtils

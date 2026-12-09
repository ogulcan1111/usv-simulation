#pragma once
#include <cstddef>
#include <vector>

namespace MathUtils {

struct LocalOffset { double north{}; double east{}; };
struct LatLon      { double latitude{}; double longitude{}; };

double degToRad(double deg);
double radToDeg(double rad);
double wrap360(double deg);
double wrap180(double deg);

LocalOffset offsetMeters(double fromLat, double fromLon, double toLat, double toLon,
                         double metersPerDegLat);
LatLon moveByMeters(double lat, double lon, double north, double east,
                    double metersPerDegLat);
std::vector<double> sweepAngles(std::size_t count, double fovDeg);

}  // namespace MathUtils

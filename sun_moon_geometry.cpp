#include "sun_moon_geometry.hpp"

#include "astronomical_constants.hpp"

#include <cmath>

namespace {

constexpr double PI = 3.14159265358979323846;

double radians(double degrees) {
    return degrees * PI / 180.0;
}

}  // namespace

SunMoonDiskGeometry calculateSunMoonDiskGeometry(const SolarPosition& sun,
                                                  const MoonPosition& moon,
                                                  double jdUTC,
                                                  double observerLatitudeDegrees,
                                                  double observerLongitudeDegrees,
                                                  double elevationMeters) {
    using namespace astronomical_constants;

    const double latitude = radians(observerLatitudeDegrees);
    const double longitude = radians(observerLongitudeDegrees);
    const TopocentricEquatorialPosition topocentricSun =
        calculateTopocentricEquatorialPosition(radians(sun.rightAscension),
                                               radians(sun.declination),
                                               sun.distanceAU * ASTRONOMICAL_UNIT_KM,
                                               jdUTC, latitude, longitude, elevationMeters);
    const TopocentricEquatorialPosition topocentricMoon =
        calculateTopocentricEquatorialPosition(radians(moon.rightAscension),
                                               radians(moon.declination),
                                               moon.distanceKm,
                                               jdUTC, latitude, longitude, elevationMeters);
    const double sunRadius = angularRadiusRadians(SUN_RADIUS_KM, topocentricSun.distanceKm);
    const double moonRadius = angularRadiusRadians(MOON_RADIUS_KM, topocentricMoon.distanceKm);
    const double separation = angularSeparationRadians(
        topocentricSun.rightAscensionRadians, topocentricSun.declinationRadians,
        topocentricMoon.rightAscensionRadians, topocentricMoon.declinationRadians);

    return {
        topocentricSun,
        topocentricMoon,
        sunRadius,
        moonRadius,
        separation,
        separation - sunRadius - moonRadius,
        separation - std::abs(moonRadius - sunRadius),
    };
}

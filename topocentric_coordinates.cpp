#include "topocentric_coordinates.hpp"

#include "astronomical_constants.hpp"

#include <algorithm>
#include <cmath>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double TWO_PI = 2.0 * PI;

double normalizeRadians(double angle) {
    angle = std::fmod(angle, TWO_PI);
    return angle < 0.0 ? angle + TWO_PI : angle;
}

struct Vector3 {
    double x;
    double y;
    double z;
};

Vector3 directionVector(double rightAscension, double declination) {
    const double cosDeclination = std::cos(declination);
    return {cosDeclination * std::cos(rightAscension),
            cosDeclination * std::sin(rightAscension),
            std::sin(declination)};
}

}  // namespace

TopocentricEquatorialPosition calculateTopocentricEquatorialPosition(
    double geocentricRightAscensionRadians,
    double geocentricDeclinationRadians,
    double geocentricDistanceKm,
    double jdUTC,
    double observerLatitudeRadians,
    double observerLongitudeRadians,
    double elevationMeters) {
    using namespace astronomical_constants;

    const Vector3 bodyDirection = directionVector(geocentricRightAscensionRadians,
                                                   geocentricDeclinationRadians);
    const Vector3 body = {geocentricDistanceKm * bodyDirection.x,
                          geocentricDistanceKm * bodyDirection.y,
                          geocentricDistanceKm * bodyDirection.z};

    // Preserve the project's existing WGS84-style observer geometry. This is
    // the Cartesian form of the former rho*sin(phi') / rho*cos(phi') lunar
    // parallax correction, now shared by the Sun and Moon and able to retain
    // the observer-to-body distance.
    const double u = std::atan(EARTH_POLAR_TO_EQUATORIAL_RATIO *
                               std::tan(observerLatitudeRadians));
    const double elevationRatio = elevationMeters / (EARTH_EQUATORIAL_RADIUS_KM * 1000.0);
    const double rhoSinPhi = EARTH_POLAR_TO_EQUATORIAL_RATIO * std::sin(u) +
                             elevationRatio * std::sin(observerLatitudeRadians);
    const double rhoCosPhi = std::cos(u) + elevationRatio * std::cos(observerLatitudeRadians);

    const double centuries = (jdUTC - 2451545.0) / 36525.0;
    const double gmstDegrees = 280.46061837 +
        360.98564736629 * (jdUTC - 2451545.0) +
        0.000387933 * centuries * centuries -
        centuries * centuries * centuries / 38710000.0;
    const double localSiderealTime = normalizeRadians(
        gmstDegrees * PI / 180.0 + observerLongitudeRadians);

    const Vector3 observer = {
        EARTH_EQUATORIAL_RADIUS_KM * rhoCosPhi * std::cos(localSiderealTime),
        EARTH_EQUATORIAL_RADIUS_KM * rhoCosPhi * std::sin(localSiderealTime),
        EARTH_EQUATORIAL_RADIUS_KM * rhoSinPhi,
    };
    const Vector3 topocentric = {
        body.x - observer.x,
        body.y - observer.y,
        body.z - observer.z,
    };
    const double equatorialProjection = std::hypot(topocentric.x, topocentric.y);
    const double distance = std::hypot(equatorialProjection, topocentric.z);
    const double rightAscension = normalizeRadians(std::atan2(topocentric.y, topocentric.x));
    const double declination = std::atan2(topocentric.z, equatorialProjection);
    const double hourAngle = localSiderealTime - rightAscension;
    const double altitude = std::asin(std::sin(observerLatitudeRadians) * std::sin(declination) +
        std::cos(observerLatitudeRadians) * std::cos(declination) * std::cos(hourAngle));
    const double azimuth = normalizeRadians(std::atan2(std::sin(hourAngle),
        std::cos(hourAngle) * std::sin(observerLatitudeRadians) -
            std::tan(declination) * std::cos(observerLatitudeRadians)) + PI);

    return {rightAscension, declination, distance, azimuth, altitude};
}

double angularSeparationRadians(double rightAscension1Radians,
                                double declination1Radians,
                                double rightAscension2Radians,
                                double declination2Radians) {
    const Vector3 first = directionVector(rightAscension1Radians, declination1Radians);
    const Vector3 second = directionVector(rightAscension2Radians, declination2Radians);
    const Vector3 cross = {
        first.y * second.z - first.z * second.y,
        first.z * second.x - first.x * second.z,
        first.x * second.y - first.y * second.x,
    };
    const double crossLength = std::hypot(std::hypot(cross.x, cross.y), cross.z);
    const double dot = first.x * second.x + first.y * second.y + first.z * second.z;
    return std::atan2(crossLength, dot);
}

double angularRadiusRadians(double physicalRadiusKm, double topocentricDistanceKm) {
    if (physicalRadiusKm <= 0.0 || topocentricDistanceKm <= 0.0) return 0.0;
    return std::asin(std::clamp(physicalRadiusKm / topocentricDistanceKm, 0.0, 1.0));
}

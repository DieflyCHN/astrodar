#include "astronomical_constants.hpp"
#include "moon_model.hpp"
#include "solar_model.hpp"
#include "sun_moon_geometry.hpp"
#include "time_scales.hpp"
#include "topocentric_coordinates.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double WURMLINGEN_LATITUDE_DEGREES = 48.5069;
constexpr double WURMLINGEN_LONGITUDE_DEGREES = 8.9711;

struct Snapshot {
    SolarPosition sun;
    MoonPosition moon;
    SunMoonDiskGeometry geometry;
};

double radians(double degrees) {
    return degrees * PI / 180.0;
}

double utcJulianDate(int year, int month, int day, int hour, int minute, int second) {
    const int a = (14 - month) / 12;
    const int y = year + 4800 - a;
    const int m = month + 12 * a - 3;
    const long long jdn = day + (153LL * m + 2) / 5 + 365LL * y + y / 4 - y / 100 + y / 400 - 32045;
    return static_cast<double>(jdn) - 0.5 +
           (hour * 3600.0 + minute * 60.0 + second) / 86400.0;
}

Snapshot snapshotAt(int year, int month, int day, int hour, int minute, int second) {
    const double jdUTC = utcJulianDate(year, month, day, hour, minute, second);
    const auto jdTT = utcJulianDateToTT(jdUTC);
    if (!jdTT) {
        std::cerr << "UTC→TT conversion unexpectedly failed\n";
        std::exit(EXIT_FAILURE);
    }
    const SolarPosition sun = calculateSolarPosition(*jdTT);
    const MoonPosition moon = calculateMoonPosition(*jdTT, sun.apparentEclipticLongitude);
    return {sun, moon, calculateSunMoonDiskGeometry(
        sun, moon, jdUTC, WURMLINGEN_LATITUDE_DEGREES, WURMLINGEN_LONGITUDE_DEGREES, 0.0)};
}

void require(bool condition, const std::string& message) {
    if (condition) return;
    std::cerr << "FAIL: " << message << '\n';
    std::exit(EXIT_FAILURE);
}

void testNumericalConsistency() {
    const Snapshot value = snapshotAt(2026, 8, 12, 18, 16, 0);
    const SunMoonDiskGeometry& geometry = value.geometry;
    const double geocentricSunDistanceKm = value.sun.distanceAU *
        astronomical_constants::ASTRONOMICAL_UNIT_KM;

    require(std::abs(geometry.sun.distanceKm - geocentricSunDistanceKm) > 1e-6,
            "solar topocentric distance must not be copied from the geocentric distance");
    require(std::abs(geometry.sun.distanceKm - geocentricSunDistanceKm) < 7000.0,
            "solar distance correction must stay within the observer's Earth-radius displacement");
    require(std::abs(geometry.moon.distanceKm - value.moon.distanceKm) > 1e-6,
            "lunar topocentric distance must differ from its geocentric distance");

    const double sunCorrection = angularSeparationRadians(
        radians(value.sun.rightAscension), radians(value.sun.declination),
        geometry.sun.rightAscensionRadians, geometry.sun.declinationRadians);
    const double moonCorrection = angularSeparationRadians(
        radians(value.moon.rightAscension), radians(value.moon.declination),
        geometry.moon.rightAscensionRadians, geometry.moon.declinationRadians);
    require(sunCorrection > 0.0 && sunCorrection < radians(0.01),
            "solar topocentric direction correction must be small but non-zero");
    require(moonCorrection > sunCorrection * 10.0,
            "lunar topocentric correction must be clearly larger than the solar correction");

    require(geometry.sunAngularRadiusRadians > 0.0, "solar angular radius must be positive");
    require(geometry.moonAngularRadiusRadians > 0.0, "lunar angular radius must be positive");
    require(geometry.centerSeparationRadians >= 0.0 && geometry.centerSeparationRadians <= PI,
            "Sun–Moon topocentric separation must be in [0, pi]");
    require(std::abs(geometry.externalContactMarginRadians -
        (geometry.centerSeparationRadians - geometry.sunAngularRadiusRadians -
         geometry.moonAngularRadiusRadians)) < 1e-15,
        "external contact margin identity");
    require(std::abs(geometry.internalContactMarginRadians -
        (geometry.centerSeparationRadians - std::abs(
            geometry.moonAngularRadiusRadians - geometry.sunAngularRadiusRadians))) < 1e-15,
        "internal contact margin identity");
}

void test2026August12PartialEclipse() {
    // Fixed southwestern-Germany observer: Wurmlingen chapel area. These are
    // sign/order regressions for the current model, not external contact-time
    // claims and not an event search.
    const Snapshot beforeContact = snapshotAt(2026, 8, 12, 17, 10, 0);
    const Snapshot afterContact = snapshotAt(2026, 8, 12, 17, 30, 0);
    const Snapshot nearMaximum = snapshotAt(2026, 8, 12, 18, 16, 0);
    const Snapshot beforeSunset = snapshotAt(2026, 8, 12, 18, 30, 0);

    require(beforeContact.geometry.externalContactMarginRadians > 0.0,
            "2026-08-12 before local first contact must have positive external margin");
    require(afterContact.geometry.externalContactMarginRadians < 0.0,
            "2026-08-12 after local first contact must have negative external margin");
    require(nearMaximum.geometry.centerSeparationRadians <
            afterContact.geometry.centerSeparationRadians * 0.75,
            "separation near maximum must be distinctly smaller than shortly after first contact");
    require(beforeSunset.geometry.sun.trueAltitudeRadians > 0.0,
            "the before-sunset regression sample must keep the solar centre above the geometric horizon");
    require(beforeSunset.geometry.externalContactMarginRadians < 0.0,
            "southwestern Germany must still be in partial-eclipse geometry before sunset");
}

void testOrdinaryDate() {
    const Snapshot ordinary = snapshotAt(2026, 8, 5, 12, 0, 0);
    require(ordinary.geometry.externalContactMarginRadians > radians(10.0),
            "a date away from conjunction must have a clearly positive external margin");
}

}  // namespace

int main() {
    testNumericalConsistency();
    test2026August12PartialEclipse();
    testOrdinaryDate();
    std::cout << "sun_moon_geometry_test: PASS\n";
    return EXIT_SUCCESS;
}

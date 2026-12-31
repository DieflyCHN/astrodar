#pragma once

#include "moon_model.hpp"
#include "solar_model.hpp"
#include "topocentric_coordinates.hpp"

// Instantaneous topocentric disk geometry only. This structure deliberately
// does not classify an eclipse or search for any contact/extremum event.
struct SunMoonDiskGeometry {
    TopocentricEquatorialPosition sun;
    TopocentricEquatorialPosition moon;
    double sunAngularRadiusRadians;
    double moonAngularRadiusRadians;
    double centerSeparationRadians;
    double externalContactMarginRadians;
    double internalContactMarginRadians;
};

SunMoonDiskGeometry calculateSunMoonDiskGeometry(const SolarPosition& sun,
                                                  const MoonPosition& moon,
                                                  double jdUTC,
                                                  double observerLatitudeDegrees,
                                                  double observerLongitudeDegrees,
                                                  double elevationMeters = 0.0);

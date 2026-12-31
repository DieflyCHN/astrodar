#pragma once

// All angular inputs and outputs in this low-level geometry API are radians.
// Distances are kilometres, jdUTC is used as the project's current UTC≈UT1
// Earth-rotation approximation, and elevation is metres.
struct TopocentricEquatorialPosition {
    double rightAscensionRadians;
    double declinationRadians;
    double distanceKm;
    double azimuthRadians;
    double trueAltitudeRadians;
};

TopocentricEquatorialPosition calculateTopocentricEquatorialPosition(
    double geocentricRightAscensionRadians,
    double geocentricDeclinationRadians,
    double geocentricDistanceKm,
    double jdUTC,
    double observerLatitudeRadians,
    double observerLongitudeRadians,
    double elevationMeters = 0.0);

// Stable spherical separation using atan2(|u × v|, u · v).
double angularSeparationRadians(double rightAscension1Radians,
                                double declination1Radians,
                                double rightAscension2Radians,
                                double declination2Radians);

double angularRadiusRadians(double physicalRadiusKm, double topocentricDistanceKm);

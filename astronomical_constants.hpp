#pragma once

namespace astronomical_constants {

// IAU 2012 exact astronomical unit, expressed in kilometres.
inline constexpr double ASTRONOMICAL_UNIT_KM = 149597870.7;

// Nominal/mean spherical radii used for angular semidiameters.
inline constexpr double SUN_RADIUS_KM = 695700.0;
inline constexpr double MOON_RADIUS_KM = 1737.4;

// WGS84 equatorial radius. The existing observer correction uses the
// corresponding polar/equatorial ratio below.
inline constexpr double EARTH_EQUATORIAL_RADIUS_KM = 6378.137;
inline constexpr double EARTH_POLAR_TO_EQUATORIAL_RATIO = 0.99664719;

}  // namespace astronomical_constants

#ifndef HAVOKSTANDARD_H
#define HAVOKSTANDARD_H

// Conversions between Slayer units (inches) and Havok units (meters).
namespace physics
{
const float METERS_PER_INCH = 0.0254f;







inline float ToHavokUnits(float inch) { return inch * METERS_PER_INCH; }
}

#endif

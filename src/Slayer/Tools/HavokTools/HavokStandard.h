#ifndef HAVOKSTANDARD_H
#define HAVOKSTANDARD_H

// Conversions between Slayer units (inches) and Havok units (meters).
namespace physics
{
const float METERS_PER_INCH = 0.0254f;
const float INCHES_PER_METER = 1.0f / METERS_PER_INCH;






inline float ToHavokUnits(float inch) { return inch * METERS_PER_INCH; }







inline float ToSlayerUnits(float meter) { return meter * INCHES_PER_METER; }
}

#endif

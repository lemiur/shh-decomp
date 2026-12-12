#ifndef HAVOKSTANDARD_H
#define HAVOKSTANDARD_H

// Conversions between Slayer units (inches) and Havok units (meters).
namespace physics
{
const float INCH_TO_METER = 0.0254f;
const float METER_TO_INCH = 1.0f / INCH_TO_METER;



inline TVector CastVector(const hkVector4& v) { return TVector(v(0), v(1), v(2)); }
inline hkVector4 CastVector(const TVector& v) { return hkVector4(v.x, v.y, v.z, 0.0f); } // FUNCTION: SHH 0x10f76f40 ?CastVector@physics@@YA?AVhkVector4@@ABUTVector@@@Z

inline float ToHavokUnits(float inch) { return inch * INCH_TO_METER; }







inline float ToSlayerUnits(float meter) { return meter * METER_TO_INCH; }








inline hkVector4 ToHavokVector(const TVector& v) // FUNCTION: SHH 0x10465330 ?ToHavokVector@physics@@YA?AVhkVector4@@ABUTVector@@@Z
{
	hkVector4 newV = CastVector(v);
	newV.mul4(INCH_TO_METER);
	return newV;
}

inline TVector ToSlayerVector(const hkVector4& v)
{
	hkVector4 tempV;
	tempV = v;
	tempV.mul4(METER_TO_INCH);
	return CastVector(tempV);
}
}

#endif

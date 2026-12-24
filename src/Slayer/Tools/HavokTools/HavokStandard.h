#ifndef HAVOKSTANDARD_H
#define HAVOKSTANDARD_H

// Conversions between Slayer units (inches) and Havok units (meters).
namespace physics
{
const float INCH_TO_METER = 0.0254f;
const float METER_TO_INCH = 1.0f / 0.0254f;


// Copies a Havok vector into an engine vector, and the reverse below. Neither converts the units.
inline TVector CastVector(const hkVector4& v) { return TVector((v(0)), v(1), v(2)); }
inline hkVector4 CastVector(const TVector& v) { return hkVector4(v.x, v.y, v.z, 0.0f); } // FUNCTION: SHH 0x10f76f40 ?CastVector@physics@@YA?AVhkVector4@@ABUTVector@@@Z
// Converts inches to meters.
inline float ToHavokUnits(float inch) { return inch * INCH_TO_METER; }






// Converts meters to inches.
inline float ToSlayerUnits(float meter) { return meter * METER_TO_INCH; }







// Converts a position or offset from inches to meters.
inline hkVector4 ToHavokVector(const TVector& v) // FUNCTION: SHH 0x10465330 ?ToHavokVector@physics@@YA?AVhkVector4@@ABUTVector@@@Z
{
	hkVector4 newV = CastVector(v);
	newV.mul4(INCH_TO_METER);
	return newV;
}
// Converts a position or offset from meters to inches.
inline TVector ToSlayerVector(const hkVector4& v)
{
	// Copy-initialised: retail reaches hkVector4::operator= through the copy constructor here.
	hkVector4 tempV = v;
	tempV.mul4(METER_TO_INCH);
	return CastVector(tempV);
}




















































// Returns the rotation of a matrix. Axes that are not of unit length or not at right angles are corrected, but
// a scaled matrix can then give a rotation by a different angle.
inline hkRotation ToHavokRotation(const TMatrix4& tm) // FUNCTION: SHH 0x10618ac0 ?ToHavokRotation@physics@@YA?AVhkRotation@@ABUTMatrix4@@@Z
{
	hkRotation out;
	hkVector4 rx(tm.rx.x, tm.rx.y, tm.rx.z, 0.0f);
	hkVector4 ry(tm.ry.x, tm.ry.y, tm.ry.z, 0.0f);
	hkVector4 rz(tm.rz.x, tm.rz.y, tm.rz.z, 0.0f);





	out.setCols(rx, ry, rz);

















	if (!out.isOrthonormal(1e-4f))
		out.renormalize();
	return out;
}


























// Returns a matrix as a Havok transform in meters. A scale is lost, and it can change the rotation angle.
inline hkTransform ToHavokTransform(const TMatrix4& tm) // FUNCTION: SHH 0x106188f0 ?ToHavokTransform@physics@@YA?AVhkTransform@@ABUTMatrix4@@@Z
{
	hkTransform out;
	out.setRotation(ToHavokRotation(tm));
	out.setTranslation(ToHavokVector(tm.rl));
	return out;
}
}

#endif

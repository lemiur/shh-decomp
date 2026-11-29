#ifndef STDMATHVECTOR_H
#define STDMATHVECTOR_H

#include <math.h>

// Partial. The X360 PDB records the class in standard\stdmathvector.h and its inline members in
// standard\xbox360\stdmathvector_x360.hpp; the name of the PC file that holds them is not recorded (the matrix one
// is ./PC/StdMathMatrix_pc.hpp), so they are kept below the class. The PC layout aligns the class to 16 bytes
// (IObject::m_matrix and m_velocity).
//
// VC8 under /Od /Ob1 expands an inline function only when it has no floating-point arithmetic: the constructors
// and Set are expanded in the game code, and the arithmetic members are called.
__declspec(align(16)) struct TVector {
	float x; /* +0x000 */
	float y; /* +0x004 */
	float z; /* +0x008 */
	float pad; /* +0x00C */
	TVector() {} // emitted out of line at 0x1007b960
	TVector(float _x, float _y, float _z) { x = _x; y = _y; z = _z; } // emitted out of line at 0x1007c4b0
	TVector(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; } // emitted out of line at 0x1007c4e0
	void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; } // emitted out of line at 0x1007b9a0
	TVector operator+(const TVector& pSrc) const; // stdmathvector_x360.hpp:109
	static const TVector UNITY;
	TVector operator-() const;
	TVector operator-(const TVector& pSrc) const; // stdmathvector_x360.hpp:115
	TVector operator*(float pMul) const; // stdmathvector_x360.hpp:57
	TVector& operator-=(const TVector& pSrc); // stdmathvector_x360.hpp:142
	TVector operator%(const TVector& p2) const; // stdmathvector_x360.hpp:178
	TVector Normal() const; // stdmathvector_x360.hpp:220
	float Normalize(); // stdmathvector_x360.hpp:228
	void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } // stdmathvector_x360.hpp:196, emitted out of line at 0x1007b9d0
	float Length() const; // stdmathvector_x360.hpp:249
	float LengthSquared() const; // stdmathvector_x360.hpp:202
}; // sizeof 0x10

inline TVector TVector::operator-() const
{
	return TVector(-x, -y, -z);
}

// Emitted out of line at 0x1007c500 (StdMathInterpolator.obj).
inline TVector TVector::operator*(float pMul) const
{
	return TVector(x * pMul, y * pMul, z * pMul);
}

// Emitted out of line at 0x10489530 (CameraTools.obj).
inline TVector& TVector::operator-=(const TVector& pSrc)
{
	x -= pSrc.x;
	y -= pSrc.y;
	z -= pSrc.z;
	return *this;
}

// Emitted out of line at 0x10133340 (DialogueEngine.obj).
inline TVector TVector::Normal() const
{
	TVector v(*this);
	v.Normalize();
	return v;
}

// Emitted out of line at 0x1007eba0 (StdMathLineSeg.obj).
inline float TVector::LengthSquared() const
{
	return x * x + y * y + z * z;
}

// Emitted out of line at 0x1007f0b0 (StdMathMatrix.obj).
inline float TVector::Length() const
{
	return (float)sqrt(LengthSquared());
}

// Four-component vector used for script camera facing.
__declspec(align(16)) struct TVector4
{
	float x;
	float y;
	float z;
	float w;
};

#endif

#ifndef STDMATHVECTOR_H
#define STDMATHVECTOR_H

#include "IsPOD.h"
#include "StdArchive.h"
#include "StdMathTrig.h"
#include <math.h>

// Partial. The X360 PDB records the class in standard\stdmathvector.h and its inline members in
// standard\xbox360\stdmathvector_x360.hpp; the name of the PC file that holds them is not recorded (the matrix one
// is ./PC/StdMathMatrix_pc.hpp), so they are kept below the class. The PC layout aligns the class to 16 bytes
// (IObject::m_matrix and m_velocity).
//
// VC8 under /Od /Ob1 expands an inline function only when it has no floating-point arithmetic: the constructors
// and Set are expanded in the game code, and the arithmetic members are called.
struct TVectorP;
__declspec(align(16)) struct TVector {
	float x; /* +0x000 */
	float y; /* +0x004 */
	float z; /* +0x008 */
	float pad;
	TVector() {} // emitted out of line at 0x1007b960
	TVector(float _x, float _y, float _z) { Set(_x, _y, _z); } // emitted out of line at 0x1007c4b0
	TVector(const TVector& pSrc) { Set(pSrc); } // emitted out of line at 0x1007c4e0
 /* +0x00C */
	TVector(const TVectorP& pSrc);
	void Set(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; }
	void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; } // emitted out of line at 0x1007b9a0
	float operator[](int index) const { return (&x)[index]; } // FUNCTION: SHH 0x10c91940
	TVector operator+(float pAdd) const;
	TVector operator+(const TVector& pSrc) const; // stdmathvector_x360.hpp:109
 TVector operator-(float pSub) const; // stdmathvector_x360.hpp:45, :51
	TVector operator-(const TVector& pSrc) const; // stdmathvector_x360.hpp:115
	TVector operator-() const;
	TVector operator*(float pMul) const; // stdmathvector_x360.hpp:57
	static const TVector UNITX; static const TVector UNITY; static const TVector UNITZ;
	static const TVector NEG_UNITX; static const TVector NEG_UNITY; static const TVector NEG_UNITZ; static const TVector ZERO;
	TVector operator*(const TVector& pSrc) const; TVector operator/(float pDiv) const;
	TVector& operator+=(const TVector& pSrc);
	TVector& operator-=(float pSub);
	TVector& operator-=(const TVector& pSrc); // stdmathvector_x360.hpp:142
	TVector& operator*=(float pMul); TVector& operator*=(const TVector& pSrc);
	TVector& operator/=(float pDiv);
	float operator^(const TVector& pSrc) const;
	TVector operator%(const TVector& p2) const; // stdmathvector_x360.hpp:178
 TVector operator|(const TVector& v) const; TVector operator&(const TVector& v) const;
	TVector Abs() const;
	TVector Normal() const; // stdmathvector_x360.hpp:220
	float Normalize(); // stdmathvector_x360.hpp:228
	void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } // stdmathvector_x360.hpp:196, emitted out of line at 0x1007b9d0
	float Length() const;
	float LengthSquared() const; float LengthHoriz() const { return sqrtf(x * x + z * z); } // stdmathvector_x360.hpp:249 // FUNCTION: SHH 0x10480880
 float LengthHorizSquared() const { return x * x + z * z; } // stdmathvector_x360.hpp:202, :214
	bool IsZero() const { return x == 0.0 && y == 0.0 && z == 0.0; } bool IsNonZero() const { return !(x == 0.0 && y == 0.0 && z == 0.0); } float GetX() const { return x; } float GetY() const { return y; } float GetZ() const { return z; }
	bool operator==(const TVector& other) const { return x == other.x && y == other.y && z == other.z; }
	bool operator!=(const TVector& other) const { return !(x == other.x && y == other.y && z == other.z); }
	bool Compare(const TVector& v, float fEpsilon) const;
	bool ValidNumbers() const { return MValidFloat(x) && MValidFloat(y) && MValidFloat(z); } // FUNCTION: SHH 0x1021bcb0
	void RotateAroundVector(const TVector& u, float angleInRadians);
}; // sizeof 0x10
inline TVector TVector::operator-() const
{
	return TVector(-x, -y, -z);
}
// Adds the same number to every component.
inline TVector TVector::operator+(float pAdd) const // FUNCTION: SHH 0x10cd8b40
{
	return TVector(x + pAdd, y + pAdd, z + pAdd);
}

// Emitted out of line at 0x1007c500 (StdMathInterpolator.obj).
inline TVector TVector::operator*(float pMul) const
{
	return TVector(x * pMul, y * pMul, z * pMul);
}
// Divides every component by pDiv, which must not be 0.
inline TVector& TVector::operator/=(float pDiv) // stdmathvector_x360.hpp:97 // FUNCTION: SHH 0x102e1320
{
	float inverse = 1.0 / pDiv;
	x *= inverse;
	y *= inverse;
	z *= inverse;
	return *this;
}
// Multiplies component by component; the dot product is operator^.
inline TVector TVector::operator*(const TVector& pSrc) const
{
	return TVector(x * pSrc.x, y * pSrc.y, z * pSrc.z);
}

// Emitted out of line at 0x10489530 (CameraTools.obj).
inline TVector& TVector::operator-=(const TVector& pSrc)
{
	x -= pSrc.x;
	y -= pSrc.y;
	z -= pSrc.z;
	return *this;
}
// Subtracts the same number from every component.
inline TVector& TVector::operator-=(float pSub) // FUNCTION: SHH 0x1110b6e0
{
	x -= pSub;
	y -= pSub;
	z -= pSub;
	return *this;
}

// Emitted out of line at 0x10133340 (DialogueEngine.obj).
inline TVector TVector::Normal() const // FUNCTION: SHH 0x10133340
{
	TVector ret(*this);
	ret.Normalize();
	return ret;
}

// Emitted out of line at 0x1007eba0 (StdMathLineSeg.obj).
inline float TVector::LengthSquared() const // FUNCTION: SHH 0x1007eba0
{
	return x * x + y * y + z * z;
}
// Returns the dot product.
inline float TVector::operator^(const TVector& pSrc) const // FUNCTION: SHH 0x1007ebf0
{
	return pSrc.x * x + pSrc.y * y + pSrc.z * z;
}
inline TVector TVector::operator-(float pSub) const { return TVector(x - pSub, y - pSub, z - pSub); } // FUNCTION: SHH 0x1100a420
inline TVector TVector::operator/(float pDiv) const { float inverse = 1.0 / pDiv; return TVector(x * inverse, y * inverse, z * inverse); } // FUNCTION: SHH 0x10133270
inline TVector TVector::operator-(const TVector& pSrc) const
{
	return TVector(x - pSrc.x, y - pSrc.y, z - pSrc.z);
}

// Integer coordinates, with squared length evaluated in floating point.
struct TVector2Int
{
	int x;
	int y;

	TVector2Int() {}
	TVector2Int(const TVector2Int& source) { x = source.x; y = source.y; }
	TVector2Int(int _x, int _y) { x = _x; y = _y; }
	void Set(int _x, int _y) { x = _x; y = _y; } bool operator!=(const TVector2Int& other) const { return x != other.x || y != other.y; }
	TVector2Int Normal() const;
	float Normalize();
	float Length() const;

	float LengthSquared() const;
};

TVector2Int Normal(const TVector2Int& source);
// Vector of three floats without padding or alignment, for compact storage.
struct TVectorP
{
	TVectorP() {}
	float x;
	float y;
	float z;
	TVectorP(float pX, float pY, float pZ) { x = pX; y = pY; z = pZ; }
	TVectorP(const TVectorP& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; } // FUNCTION: SHH 0x10bf96e0
	TVectorP(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; }
	void Set(const TVectorP& pSrc) { *this = pSrc; }
	void Set(float pX, float pY, float pZ) { x = pX; y = pY; z = pZ; } TVectorP operator+(float pAdd) const;
	TVectorP operator+(const TVectorP& pSrc) const; TVectorP operator-(float pSub) const;
	TVectorP operator-(const TVectorP& pSrc) const;
	TVectorP operator*(float pMul) const;
	TVectorP& operator+=(const TVectorP& pSrc);
	TVectorP& operator-=(const TVectorP& pSrc); TVectorP& operator*=(float pMul);
	TVectorP& operator*=(const TVectorP& pSrc); float operator^(const TVectorP& pSrc) const;
	TVectorP operator%(const TVectorP& pSrc) const;
	TVectorP Normal() const;
	float Normalize();
	void FastNormalize();
	void Zero() { Set(0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x10c8cb80
	float Length() const;
	float LengthSquared() const { return x * x + y * y + z * z; }
	bool IsZero() const { return x == 0.0f && y == 0.0f && z == 0.0f; }
	bool operator==(const TVectorP& other) const { return x == other.x && y == other.y && z == other.z; }
};
inline TVectorP TVectorP::operator+(const TVectorP& pSrc) const // FUNCTION: SHH 0x100929d0
{
	return TVectorP(x + pSrc.x, y + pSrc.y, z + pSrc.z);
}
inline TVectorP TVectorP::operator+(float pAdd) const { return TVectorP(x + pAdd, y + pAdd, z + pAdd); } inline TVectorP TVectorP::operator-(float pSub) const { return TVectorP(x - pSub, y - pSub, z - pSub); }
inline TVectorP TVectorP::operator*(float pMul) const // FUNCTION: SHH 0x10092960
{
	return TVectorP(x * pMul, y * pMul, z * pMul);
}
// Subtracts component by component.
inline TVectorP TVectorP::operator-(const TVectorP& pSrc) const
{
	return TVectorP(x - pSrc.x, y - pSrc.y, z - pSrc.z);
}
// Returns the cross product.
inline TVectorP TVectorP::operator%(const TVectorP& pSrc) const // FUNCTION: SHH 0x10508840
{
	return TVectorP(y * pSrc.z - z * pSrc.y, z * pSrc.x - x * pSrc.z, x * pSrc.y - y * pSrc.x);
}
// Adds component by component.
inline TVectorP& TVectorP::operator+=(const TVectorP& pSrc) // FUNCTION: SHH 0x10331700
{
	x += pSrc.x;
	y += pSrc.y;
	z += pSrc.z;
	return *this;
}
// Subtracts component by component.
inline TVectorP& TVectorP::operator-=(const TVectorP& pSrc) // FUNCTION: SHH 0x10331830
{
	x -= pSrc.x;
	y -= pSrc.y;
	z -= pSrc.z;
	return *this;
}
// Multiplies component by component.
inline TVectorP& TVectorP::operator*=(const TVectorP& pSrc) // FUNCTION: SHH 0x103315d0
{
	x *= pSrc.x;
	y *= pSrc.y;
	z *= pSrc.z;
	return *this;
}
inline TVectorP& TVectorP::operator*=(float pMul) // FUNCTION: SHH 0x11026980
{
	x *= pMul;
	y *= pMul;
	z *= pMul;
	return *this;
}
// Returns the dot product.
inline float TVectorP::operator^(const TVectorP& pSrc) const // FUNCTION: SHH 0x10332790
{
	return pSrc.x * x + pSrc.y * y + pSrc.z * z;
}
// Scales the vector to length 1 and returns its old length. A zero vector is left alone and returns 0.
inline float TVector::Normalize() // FUNCTION: SHH 0x1007b5c0
{
	float length = x * x + y * y + z * z;
	if (length == 0.0f)
		return 0.0f;
	length = sqrtf(length);
	float inverseLength = (1.0f / length);
	x *= inverseLength;
	y *= inverseLength;
	z *= inverseLength;
	return (length);
}
// Adds component by component.
inline TVector& TVector::operator+=(const TVector& pSrc) // FUNCTION: SHH 0x100928a0
{
	x += pSrc.x;
	y += pSrc.y;
	z += pSrc.z;
	return *this;
}
inline float Dot(const TVector& pV1, const TVector& pV2) { return pV1 ^ pV2; } // FUNCTION: SHH 0x1008b9a0
inline TVector Cross(const TVector& p1, const TVector& p2) { return p1 % p2; } // FUNCTION: SHH 0x10c8fcb0
inline TVector Normal(const TVector& source) { return source.Normal(); }
extern const TVector g_vX; extern const TVector g_vY;
extern const TVector g_vZ;
void MVectorLerp(TVector& out, const TVector& from, const TVector& to, float t);

struct TArchive;
TArchive& operator<<(TArchive& aArchive, TVector& aVector);
// Passes the three components through the archive; the padding is left out.
inline TArchive& operator<<(TArchive& aArchive, TVector& aVector) // FUNCTION: SHH 0x100d0c20
{
	aArchive << aVector.x;
	aArchive << aVector.y;
	aArchive << aVector.z;
	return aArchive;
}
// Passes the three components through the archive.
inline TArchive& operator<<(TArchive& archive, TVectorP& vector) // FUNCTION: SHH 0x110fd190
{
	archive << vector.x;
	archive << vector.y;
	archive << vector.z;
	return archive;
}

// Four-component vector used for script camera facing.
__declspec(align(16)) struct TVector4
{
	float x;
	float y;
	float z;
	float w;
	float Normalize();
	TVector4() {} TVector4(float pX, float pY, float pZ, float pW) { Set(pX, pY, pZ, pW); } TVector4(const TVector& pSrc, float pw) { Set(pSrc, pw); } TVector4(const TVector4& pSrc) { Set(pSrc); } void Set(const TVector4& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; w = pSrc.w; }
	TVector4 operator-() const
	{
		return TVector4(-x, -y, -z, -w);
	}
	TVector4 Abs() const
	{
		return TVector4(x < 0.0f ? -x : x, y < 0.0f ? -y : y,
			z < 0.0f ? -z : z, w < 0.0f ? -w : w);
	}

	float& operator[](int index) { return (&x)[index]; }

	void Set(const TVector& pSrc, const float pW) { x = pSrc.x; y = pSrc.y; z = pSrc.z; w = pW; }

	void Set(float pX, float pY, float pZ, float pW)
	{
		x = pX;
		y = pY;
		z = pZ;
		w = pW;
	}
	bool Compare(const TVector4& v, float fEpsilon) const;
	TVector4& operator*=(float pMul);
	TVector4 operator*(float pMul) const; TVector4 operator/(float pDiv) const;
	TVector4 operator+(const TVector4& pSrc) const; void SetZeroed(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; w = 0.0f; } float operator^(const TVector4& pSrc) const; bool IsZero() const;
};
// Multiplies all four components by the same number.
inline TVector4& TVector4::operator*=(float pMul) // FUNCTION: SHH 0x1007b700
{
	x *= pMul;
	y *= pMul;
	z *= pMul;
	w *= pMul;
	return *this;
}
// Returns all four components multiplied by the same number.
inline TVector4 TVector4::operator*(float pMul) const
{
	return TVector4(x * pMul, y * pMul, z * pMul, w * pMul);
}
// Adds component by component.
inline TVector4 TVector4::operator+(const TVector4& pSrc) const
{
	return TVector4(x + pSrc.x, y + pSrc.y, z + pSrc.z, w + pSrc.w);
}
// Divides all four components by pDiv, which must not be 0.
inline TVector4 TVector4::operator/(float pDiv) const // stdmathvector_x360.hpp:335
{
	float reciprocal = 1.0f / pDiv;
	return TVector4(x * reciprocal, y * reciprocal, z * reciprocal, w * reciprocal);
}
// Returns true only if all four components are exactly 0.
inline bool TVector4::IsZero() const // FUNCTION: SHH 0x102e87f0
{
	return x == 0.0 && y == 0.0 && z == 0.0 && w == 0.0;
}
// Returns the dot product over all four components.
inline float TVector4::operator^(const TVector4& pSrc) const // FUNCTION: SHH 0x108cc0c0
{
	return pSrc.x * x + pSrc.y * y + pSrc.z * z + pSrc.w * w;
}
// Converts the packed vector type to the aligned one. The padding is not set.
inline TVector::TVector(const TVectorP& pSrc)
{
	Set(pSrc.x, pSrc.y, pSrc.z);
}
// Vector of two floats.
struct TVector2
{
	float x;
	float y;
	TVector2 Normal() const;
	TVector2() {}
	TVector2(const TVector2& source) { x = source.x; y = source.y; }
	TVector2(float _x, float _y) { x = _x; y = _y; }
	void Set(float _x, float _y) { x = _x; y = _y; }
	TVector2 operator/(float pDiv) const;
	float LengthSquared() const { return x * x + y * y; }
	TVector2 operator+(const TVector2& source) const;
	TVector2 operator-(const TVector2& source) const;
	TVector2 operator*(float pMul) const;
	TVector2& operator*=(float pMul);
	TVector2& operator+=(const TVector2& pSrc) { x += pSrc.x; y += pSrc.y; return *this; } TVector2& operator+=(float pAdd) { x += pAdd; y += pAdd; return *this; }
	TVector2& operator/=(float pDiv) { float inv = 1.0 / pDiv; x *= inv; y *= inv; return *this; }
	float Length() const;
	float Normalize();
};
inline TVector2 TVector2::operator+(const TVector2& source) const
{
	return TVector2(x + source.x, y + source.y);
}
// Subtracts component by component.
inline TVector2 TVector2::operator-(const TVector2& source) const
{
	return TVector2(x - source.x, y - source.y);
}
// Returns both components multiplied by the same number.
inline TVector2 TVector2::operator*(float pMul) const
{
	return TVector2(x * pMul, y * pMul);
}
// Multiplies both components by the same number.
inline TVector2& TVector2::operator*=(float pMul)
{
	x *= pMul;
	y *= pMul;
	return *this;
}

TVector2 Normal(const TVector2& source);

// Divides both components by pDiv, which must not be 0.
inline TVector2 TVector2::operator/(float pDiv) const // FUNCTION: SHH 0x10085750
{
	float reciprocal = 1.0f / pDiv;
	return TVector2(x * reciprocal, y * reciprocal);
}
// Adds component by component.
inline TVector TVector::operator+(const TVector& pSrc) const
{
	return TVector(x + pSrc.x, y + pSrc.y, z + pSrc.z);
}
// Returns the cross product.
inline TVector TVector::operator%(const TVector& p2) const
{
	return TVector(y * p2.z - z * p2.y, z * p2.x - x * p2.z, x * p2.y - y * p2.x);
}

// TVector4P: LF_STRUCTURE 0x9149
// home: c:\slayer\main\slayer\standard\stdmathvector.h (2 line entries in 2 of its procs)
// parameter names: 5 of 39 methods have a body in the PDB
// check alignment: TVector4P is all floats, a multiple of 16 bytes, and on a multiple of 16 wherever this PDB holds one. CodeView records no alignment: declare it __declspec(align(16)) if the PC bytes agree
struct TVector4;
struct TVector;
struct TVector4P {
    float x; /* +0x000 */
    float y; /* +0x004 */
    float z; /* +0x008 */
    float w; /* +0x00C */
    TVector4P() {} // stdmathvector.h:431
    TVector4P(float, float, float, float);
    TVector4P(const TVector4P& pSrc); // stdmathvector.h:433
    TVector4P(const TVector4&);
    void Set(const TVector4P&);
    void Set(float pX, float pY, float pZ, float pW) { x = pX; y = pY; z = pZ; w = pW; }
    void SetZeroed(const TVector&);
    float operator[](int) const;
    float& operator[](int);
    TVector4P operator+(float) const;
    TVector4P operator+(const TVector4P&) const;
    TVector4P operator-(float) const;
    TVector4P operator-(const TVector4P&) const;
    TVector4P operator-() const;
    TVector4P operator*(float) const;
    TVector4P operator*(const TVector4P&) const;
    TVector4P operator/(float) const;
    TVector4P operator/(const TVector4P&) const;
    TVector4P& operator+=(float);
    TVector4P& operator+=(const TVector4P&);
    TVector4P& operator-=(float);
    TVector4P& operator-=(const TVector4P&);
    TVector4P& operator*=(float);
    TVector4P& operator*=(const TVector4P&);
    TVector4P& operator/=(float);
    TVector4P& operator/=(const TVector4P&);
    float operator^(const TVector4P&) const;
    TVector4P operator|(const TVector4P&) const;
    TVector4P operator&(const TVector4P&) const;
    bool IsZero() const;
    TVector4P Abs() const;
    TVector4P Normal() const; // stdmathvector_x360.cpp:88
    float Normalize(); // stdmathvector_x360.cpp:96
    float Length() const; // stdmathvector_x360.cpp:110
    float LengthSquared() const;
    bool operator==(const TVector4P&) const;
    bool operator!=(const TVector4P&) const;
    bool Compare(const TVector4P&, float) const;
    bool ValidNumbers() const;
}; // sizeof 0x10
namespace opt
{
	template <> struct IsPOD<TVector> : public detail::IsPODTrue {};
	template <> struct IsPOD<TVector2> : public detail::IsPODTrue {}; template <> struct IsPOD<TVector4> : public detail::IsPODTrue {};
}
// Passes both components through the archive.
inline TArchive& operator<<(TArchive& aArchive, TVector2& aVector)
{
	aArchive << aVector.x;
	aArchive << aVector.y;
	return aArchive;
}
// Copies the four components.
inline TVector4P::TVector4P(const TVector4P& pSrc)
{
	x = pSrc.x;
	y = pSrc.y;
	z = pSrc.z;
	w = pSrc.w;
}
// Scales all four components to a total length of 1 and returns the old length, or 0 for a zero vector.
inline float TVector4::Normalize() // FUNCTION: SHH 0x107b3a40
{
	float length = (float)sqrt(x * x + y * y + z * z + w * w);
	if (length == 0.0f)
	{
		return 0.0f;
	}
	float inverseLength = 1.0f / length;
	x *= inverseLength;
	y *= inverseLength;
	z *= inverseLength;
	w *= inverseLength;
	return length;
}
inline TVector& TVector::operator*=(const TVector& pSrc) // FUNCTION: SHH 0x105ed410
{
	x *= pSrc.x;
	y *= pSrc.y;
	z *= pSrc.z;
	return *this;
}
extern const TVector g_vZero;
inline TVector TVector::operator|(const TVector& v) const // FUNCTION: SHH 0x1053c220
{
	TVector n = v.Normal();
	return n * (*this ^ n);
}
// Returns the part of this vector that is perpendicular to v; operator| returns the part along v.
inline TVector TVector::operator&(const TVector& v) const // FUNCTION: SHH 0x1053c270
{
	TVector n = v.Normal();
	return *this - n * (*this ^ n);
}

#include "PC/StdMathVector_pc.hpp"

#endif

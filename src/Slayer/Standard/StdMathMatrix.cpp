// StdMathMatrix.cpp -- matrix construction, comparison and transforms.
// flags: /O2 /Ob2
#include "StdMathMatrix.h"
#include "StdMathTrig.h"
#include "StdMathQuat.h"
#include "StdSimple.h"
#include "StdMem_Helper.h"
#include "./PC/StdMathMatrix_pc.hpp"

// GLOBAL: SHH 0x119f35d0
TMatrix4 m4Identity;

struct TInitializer { TInitializer(); };
inline TInitializer::TInitializer() // FUNCTION: SHH 0x1007fca0
{

	m4Identity.Identity();
}
// GLOBAL: SHH 0x119f35a0
const TMatrix3 TMatrix3::IDENTITY(TVector(1.0f, 0.0f, 0.0f), TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 1.0f));
// GLOBAL: SHH 0x118e2050
const TMatrix4 TMatrix4::IDENTITY(true);
static TInitializer hack;
void TMatrix4::WriteToLog(const char* prefix) // FUNCTION: SHH 0x1007fd30
{





	TString str("%s rx=<%.3f %.3f %.3f> ry=<%.3f %.3f %.3f> rz=<%.3f %.3f %.3f> rl=<%.3f %.3f %.3f>", prefix, rx.x, rx.y, rx.z, ry.x, ry.y, ry.z, rz.x, rz.y, rz.z, rl.x, rl.y, rl.z);
	Log(str);
}

// Rotates pCount vectors by the matrix. srcPitch is the byte distance between them; pDst may equal pVector.
void Matrix3TransformList(TVector* pDst, const TMatrix3* pMat, const TVector* pVector, int pCount, int srcPitch) // FUNCTION: SHH 0x100810f0
{
	if (pDst == pVector)
	{
		for (int i = 0; i < pCount; ++i)
		{
			TVector copy(*pVector);
			Matrix3Transform(pDst, pMat, &copy);
			pVector = reinterpret_cast<const TVector*>(reinterpret_cast<const char*>(pVector) + srcPitch);
			++pDst;
		}
	}
	else
	{
		for (int i = 0; i < pCount; ++i)
		{
			Matrix3Transform(pDst, pMat, pVector);
			pVector = reinterpret_cast<const TVector*>(reinterpret_cast<const char*>(pVector) + srcPitch);
			++pDst;
		}
	}
}

// Transforms pCount points by the matrix. srcPitch is the byte distance between them; pDst may equal pVector.
void Matrix4TransformList(TVector* pDst, const TMatrix4* pMat, const TVector* pVector, int pCount, int srcPitch) // FUNCTION: SHH 0x100811a0
{
	if (pDst == pVector)
	{
		for (int i = 0; i < pCount; ++i)
		{
			TVector copy(*pVector);
			Matrix4Transform(pDst, pMat, &copy);
			pVector = reinterpret_cast<const TVector*>(reinterpret_cast<const char*>(pVector) + srcPitch);
			++pDst;
		}
	}
	else
	{
		for (int i = 0; i < pCount; ++i)
		{
			Matrix4Transform(pDst, pMat, pVector);
			pVector = reinterpret_cast<const TVector*>(reinterpret_cast<const char*>(pVector) + srcPitch);
			++pDst;
		}
	}
}

// Copies the three axis vectors.
void Matrix3Copy(TMatrix3* pDst, const TMatrix3* pSrc) // FUNCTION: SHH 0x1007fee0
{
	pDst->rx = pSrc->rx;
	pDst->ry = pSrc->ry;
	pDst->rz = pSrc->rz;


}

// Copies the three axis vectors and the translation.
void Matrix4Copy(TMatrix4* pDst, const TMatrix4* pSrc) // FUNCTION: SHH 0x1007ff40
{
	pDst->rx = pSrc->rx;
	pDst->ry = pSrc->ry;
	pDst->rz = pSrc->rz;
	pDst->rl = pSrc->rl;



}

// Compares the raw bytes, so a difference in the unused fourth float of a row also makes it return false.
bool Matrix3Equals(const TMatrix3& mat1, const TMatrix3& mat2) // FUNCTION: SHH 0x1007ffc0
{
	return MemCmp(&mat1, &mat2, sizeof(TMatrix3)) == 0;
}

// Compares the raw bytes like Matrix3Equals(); use Matrix4Compare() to allow for rounding errors.
bool Matrix4Equals(const TMatrix4& mat1, const TMatrix4& mat2) // FUNCTION: SHH 0x1007fff0
{
	return MemCmp(&mat1, &mat2, sizeof(TMatrix4)) == 0;
}

// Returns true if no element of the two matrices differs by more than fEpsilon.
bool Matrix4Compare(const TMatrix4& mat1, const TMatrix4& mat2, float fEpsilon) // FUNCTION: SHH 0x10080020
{
	if (!mat1.rx.Compare(mat2.rx, fEpsilon))
		return false;
	if (!mat1.ry.Compare(mat2.ry, fEpsilon))
		return false;
	if (!mat1.rz.Compare(mat2.rz, fEpsilon))
		return false;
	if (!mat1.rl.Compare(mat2.rl, fEpsilon))
		return false;
	return true;


}

// Calculates the inverse of any 3x3 matrix, not only of a rotation. Returns false and leaves tmInverse
// unchanged when the determinant is 0 or nearly 0.
bool TMatrix3Methods::BuildInverse(const TMatrix3& in, TMatrix3& tmInverse) // FUNCTION: SHH 0x10081250
{
	struct TInline
	{
		static double Determinant22(double fA1, double fA2, double fB1, double fB2)
		{
			return fA1 * fB2 - fA2 * fB1;
		}

		static double Determinant33(double fA1, double fA2, double fA3, double fB1, double fB2, double fB3, double fC1, double fC2, double fC3)
		{
			double det = fA1 * Determinant22(fB2, fB3, fC2, fC3)
				- fB1 * Determinant22(fA2, fA3, fC2, fC3)
				+ fC1 * Determinant22(fA2, fA3, fB2, fB3);
			if (MAbs(det) < 1.0e-7f)
				det = 0.0;
			return det;
		}

		static bool BuildInverse(const TMatrix3& in, TMatrix3& tmInverse)
		{
			bool bInvertible = false;
			double det = Determinant33(in.rx.x, in.ry.x, in.rz.x, in.rx.y, in.ry.y, in.rz.y, in.rx.z, in.ry.z, in.rz.z);
			if (MAbs(det) > 1.0e-7f)
			{
				const double reciprocal = 1.0 / det;
				tmInverse.rx.x = static_cast<float>(Determinant22(in.ry.y, in.rz.y, in.ry.z, in.rz.z) * reciprocal);
				tmInverse.ry.x = static_cast<float>(-(Determinant22(in.ry.x, in.rz.x, in.ry.z, in.rz.z) * reciprocal));
				tmInverse.rz.x = static_cast<float>(Determinant22(in.ry.x, in.rz.x, in.ry.y, in.rz.y) * reciprocal);
				tmInverse.rx.y = static_cast<float>(-(Determinant22(in.rx.y, in.rz.y, in.rx.z, in.rz.z) * reciprocal));
				tmInverse.ry.y = static_cast<float>(Determinant22(in.rx.x, in.rz.x, in.rx.z, in.rz.z) * reciprocal);
				tmInverse.rz.y = static_cast<float>(-(Determinant22(in.rx.x, in.rz.x, in.rx.y, in.rz.y) * reciprocal));
				tmInverse.rx.z = static_cast<float>(Determinant22(in.rx.y, in.ry.y, in.rx.z, in.ry.z) * reciprocal);
				tmInverse.ry.z = static_cast<float>(-(Determinant22(in.rx.x, in.ry.x, in.rx.z, in.ry.z) * reciprocal));
				tmInverse.rz.z = static_cast<float>(Determinant22(in.rx.x, in.ry.x, in.rx.y, in.ry.y) * reciprocal);
				bInvertible = true;
			}
			return bInvertible;
		}
	};
	return TInline::BuildInverse(in, tmInverse);
}














// Finds the vector that tm1 transforms into v1, and returns that vector transformed by tm2. The result is
// meaningless if tm1 has no inverse, because that case is not checked.
TVector TMatrix3Methods::SolveLinearEquation(const TVector& v1, const TMatrix3& tm1, const TMatrix3& tm2) // FUNCTION: SHH 0x10081260
{
	TMatrix3 inverse;
	BuildInverse(tm1, inverse);
	inverse *= tm2;
	return inverse * v1;


}

// Inverts a rotation with scale. An uneven scale must have been applied after the rotation.
void Matrix3InverseAffineScale(TMatrix3* pDst, const TMatrix3* pSrc) // FUNCTION: SHH 0x100812c0
{
	TVector r1(pSrc->rx.x, pSrc->ry.x, pSrc->rz.x);
	TVector r2(pSrc->rx.y, pSrc->ry.y, pSrc->rz.y);
	TVector r3(pSrc->rx.z, pSrc->ry.z, pSrc->rz.z);
	TVector scaleRcp(1.0f / r1.Length(), 1.0f / r2.Length(), 1.0f / r3.Length());

	TMatrix3 tmp;


	float* pVScl = &scaleRcp.x;
	for (int i = 0; i < 3; ++i)
	{
		const float* pVSrc = &(&pSrc->rx)[i].x;
		float* pVDst = &(&tmp.rx)[i].x;
		for (int j = 0; j < 3; ++j)
			pVDst[j] = pVSrc[j] * pVScl[j];
	}

	Matrix3Inverse(pDst, &tmp);

	pDst->rx *= scaleRcp.x;
	pDst->ry *= scaleRcp.y;
	pDst->rz *= scaleRcp.z;
}

// Inverts a rotation with translation and scale (scale as in the 3x3 version). pDst must not be pSrc.
void Matrix4InverseAffineScale(TMatrix4* pDst, const TMatrix4* pSrc) // FUNCTION: SHH 0x10081600
{
	TVector r1(pSrc->rx.x, pSrc->ry.x, pSrc->rz.x);
	TVector r2(pSrc->rx.y, pSrc->ry.y, pSrc->rz.y);
	TVector r3(pSrc->rx.z, pSrc->ry.z, pSrc->rz.z);
	TVector scaleRcp(1.0f / r1.Length(), 1.0f / r2.Length(), 1.0f / r3.Length());

	TMatrix4 tmp;
	// The basis vectors occupy consecutive rows in the PC matrix layout.
	float* pVScl = &scaleRcp.x;
	for (int i = 0; i < 3; ++i)
	{
		const float* pVSrc = &(&pSrc->rx)[i].x;
		float* pVDst = &(&tmp.rx)[i].x;
		for (int j = 0; j < 3; ++j)
			pVDst[j] = pVSrc[j] * pVScl[j];
	}

	pDst->rx.x = tmp.rx.x;
	pDst->rx.y = tmp.ry.x;
	pDst->rx.z = tmp.rz.x;
	pDst->ry.x = tmp.rx.y;
	pDst->ry.y = tmp.ry.y;
	pDst->ry.z = tmp.rz.y;
	pDst->rz.x = tmp.rx.z;
	pDst->rz.y = tmp.ry.z;
	pDst->rz.z = tmp.rz.z;

	pDst->rx *= scaleRcp.x;
	pDst->ry *= scaleRcp.y;
	pDst->rz *= scaleRcp.z;

	pDst->rl.x = -((pDst->rx.x * pSrc->rl.x) + (pDst->ry.x * pSrc->rl.y) + (pDst->rz.x * pSrc->rl.z));
	pDst->rl.y = -((pDst->rx.y * pSrc->rl.x) + (pDst->ry.y * pSrc->rl.y) + (pDst->rz.y * pSrc->rl.z));
	pDst->rl.z = -((pDst->rx.z * pSrc->rl.x) + (pDst->ry.z * pSrc->rl.y) + (pDst->rz.z * pSrc->rl.z));



}

// Blends two matrices without scale. Returns true only if their rotations match and dst lies near the origin.
bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t) // FUNCTION: SHH 0x10081a90
{
	TVector pos = from.rl * (1.0f - t) + to.rl * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	q2.MakeClosest(q1);
	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;

	bool CloseEnough = dst.rl.LengthSquared() < 0.01f && MAbs(q1.x - q2.x) < 0.01f && MAbs(q1.y - q2.y) < 0.01f
		&& MAbs(q1.z - q2.z) < 0.01f && MAbs(q1.w - q2.w) < 0.01f;
	return CloseEnough;
}


// Blends two matrices including their scale: position and scale move in a straight line, the rotation follows
// the shorter arc. t runs from 0 (_from) to 1 (_to). Returns true only if the two rotations nearly match and
// the blended position is within 0.1 units of the origin.
bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& _from, const TMatrix4& _to, float t) // FUNCTION: SHH 0x10081e80
{
	TMatrix4 to(_to);
	TMatrix4 from(_from);
	TVector scale1, scale2;
	from.ExtractScale(&scale1);
	to.ExtractScale(&scale2);
	TVector scale = scale1 * (1.0f - t) + scale2 * t;

	TVector pos = from.rl * (1.0f - t) + to.rl * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	q2.MakeClosest(q1);
	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;
	dst.rx *= scale.x;
	dst.ry *= scale.y;
	dst.rz *= scale.z;

	bool CloseEnough = dst.rl.LengthSquared() < 0.01f && MAbs(q1.x - q2.x) < 0.01f && MAbs(q1.y - q2.y) < 0.01f
		&& MAbs(q1.z - q2.z) < 0.01f && MAbs(q1.w - q2.w) < 0.01f;
	return CloseEnough;
}


// Places something at vEyeLoc so that its Z axis points at vAtLoc and its Y axis leans towards vUp. If both
// points are the same, the matrix has no rotation. vUp must not be parallel to the view direction, or the X and
// Y axes become zero.
void Matrix4LookAt(TMatrix4& mOut, const TVector& vEyeLoc, const TVector& vAtLoc, const TVector& vUp) // FUNCTION: SHH 0x10082b70
{
	TVector dir, right, up;
	dir = vAtLoc - vEyeLoc;
	dir.Normalize();
	if (dir.LengthSquared() == 0.0f)
	{
		mOut.Identity();
		mOut.rl = vEyeLoc;
		return;
	}
	right = vUp % dir;

	up = dir % right;

	right.Normalize();
	up.Normalize();

	mOut.Set(right, up, dir, vEyeLoc);
}

// Builds a rotation from three angles in radians. It turns about X first, then Y, then Z.
void Matrix3Construct(TMatrix3& dst, const float xRot, const float yRot, const float zRot) // FUNCTION: SHH 0x100807b0
{
	float sx, cx, sy, cy, sz, cz;

	MSinCos(xRot, &sx, &cx);
	MSinCos(yRot, &sy, &cy);
	MSinCos(zRot, &sz, &cz);

	const float sx_sy = sx * sy;
	const float cx_sy = cx * sy;

	dst.rx.x = cy * cz;
	dst.rx.y = cy * sz;
	dst.rx.z = -sy;

	dst.ry.x = sx_sy * cz - cx * sz;
	dst.ry.y = sx_sy * sz + cx * cz;
	dst.ry.z = sx * cy;

	dst.rz.x = cx_sy * cz + sx * sz;
	dst.rz.y = cx_sy * sz - sx * cz;
	dst.rz.z = cx * cy;
}


// Builds a rotation from three angles in radians, about X first, then Y, then Z, and adds a translation.
void Matrix4Construct(TMatrix4& dst, const float xRot, const float yRot, const float zRot, const TVector& translation) // FUNCTION: SHH 0x100809b0
{
	float sx, cx, sy, cy, sz, cz;

	MSinCos(xRot, &sx, &cx);
	MSinCos(yRot, &sy, &cy);
	MSinCos(zRot, &sz, &cz);

	const float sx_sy = sx * sy;
	const float cx_sy = cx * sy;

	dst.rx.x = cy * cz;
	dst.rx.y = cy * sz;
	dst.rx.z = -sy;

	dst.ry.x = sx_sy * cz - cx * sz;
	dst.ry.y = sx_sy * sz + cx * cz;
	dst.ry.z = sx * cy;

	dst.rz.x = cx_sy * cz + sx * sz;
	dst.rz.y = cx_sy * sz - sx * cz;
	dst.rz.z = cx * cy;

	dst.rl = translation;
}











// Returns true if no element of the two matrices differs by more than the threshold.
bool TMatrix4::IsEqualTo(const TMatrix4& other, float threshold) // FUNCTION: SHH 0x10080bd0
{

	if (MathAbs(rx.x - other.rx.x) > threshold) return false;
	if (MathAbs(rx.y - other.rx.y) > threshold) return false;
	if (MathAbs(rx.z - other.rx.z) > threshold) return false;

	if (MathAbs(ry.x - other.ry.x) > threshold) return false;
	if (MathAbs(ry.y - other.ry.y) > threshold) return false;
	if (MathAbs(ry.z - other.ry.z) > threshold) return false;

	if (MathAbs(rz.x - other.rz.x) > threshold) return false;
	if (MathAbs(rz.y - other.rz.y) > threshold) return false;
	if (MathAbs(rz.z - other.rz.z) > threshold) return false;

	if (MathAbs(rl.x - other.rl.x) > threshold) return false;
	if (MathAbs(rl.y - other.rl.y) > threshold) return false;
	if (MathAbs(rl.z - other.rl.z) > threshold) return false;

	return true;
}

// FUNCTION: SHH 0x1007ec60 _sinf

// FUNCTION: SHH 0x1007ec80 _sqrtf

// FUNCTION: SHH 0x1007eca0 ?GetBufPtr@TString@@QBEPBDXZ

// FUNCTION: SHH 0x1007ecb0 ??0TErrorString@@QAE@ABUTString@@@Z

// FUNCTION: SHH 0x1007ecf0 ?GetBuffer@TErrorString@@QBEPBDXZ

// FUNCTION: SHH 0x1007ed00 ??0TCriticalSectionLocker@@QAE@AAVTCriticalSection@@@Z

// FUNCTION: SHH 0x1007ed20 ??1TCriticalSectionLocker@@QAE@XZ

// FUNCTION: SHH 0x1007ed30 ?Log@@YAXABVTErrorString@@@Z

// FUNCTION: SHH 0x1007edc0 ?MAbs@@YAMM@Z

// FUNCTION: SHH 0x1007ee40 ?MSqrt@@YAMM@Z

// FUNCTION: SHH 0x10081080 ??0TMatrix4@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1007ec40 _cosf
// FUNCTION: SHH 0x1007ee00 ?MAbs@@YANN@Z
// FUNCTION: SHH 0x1007ee60 ?MathIsEqual@@YA_NMMM@Z
// FUNCTION: SHH 0x1007eed0 ?MSin@@YAMM@Z
// FUNCTION: SHH 0x1007eef0 ?MCos@@YAMM@Z
// FUNCTION: SHH 0x1007ef10 ?MSinCos@@YAXMPAM0@Z
// FUNCTION: SHH 0x1007ef50 ?Compare@TVector@@QBE_NABU1@M@Z
// FUNCTION: SHH 0x1007f040 ??XTVector@@QAEAAU0@M@Z
// FUNCTION: SHH 0x1007f0b0 ?Length@TVector@@QBEMXZ
// FUNCTION: SHH 0x1007f0f0 ??0TMatrix3@@QAE@XZ
// FUNCTION: SHH 0x1007f100 ??0TMatrix3@@QAE@ABUTVector@@00@Z
// FUNCTION: SHH 0x1007f160 ??0TMatrix3@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1007f1c0 ?Multiply@TMatrix3@@QAEXABU1@0@Z
// FUNCTION: SHH 0x1007f1e0 ?Set@TMatrix4@@QAEXABUTVector@@000@Z
// FUNCTION: SHH 0x1007f260 ??XTMatrix3@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1007f2f0 ?ExtractScale@TMatrix3@@QAEXPAUTVector@@@Z
// FUNCTION: SHH 0x1007f7a0 ?ExtractScale@TMatrix4@@QAEXPAUTVector@@@Z
// FUNCTION: SHH 0x1007fc60 ??$MathAbs@M@@YAMM@Z
// FUNCTION: SHH 0x100802d0 ?Determinant22@TInline@?1??BuildInverse@TMatrix3Methods@@SA_NABUTMatrix3@@AAU4@@Z@SANNNNN@Z
// FUNCTION: SHH 0x100802f0 ?Determinant33@TInline@?1??BuildInverse@TMatrix3Methods@@SA_NABUTMatrix3@@AAU4@@Z@SANNNNNNNNNN@Z
// FUNCTION: SHH 0x100803d0 ?BuildInverse@TInline@?1??0TMatrix3Methods@@SA_NABUTMatrix3@@AAU3@@Z@SA_N01@Z
// FUNCTION: SHH 0x10080f30 ??LTVector@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x10080fe0 ??DTMatrix3@@QBE?AUTVector@@ABU1@@Z
// FUNCTION: SHH 0x10081010 ??0TMatrix4@@QAE@_N@Z




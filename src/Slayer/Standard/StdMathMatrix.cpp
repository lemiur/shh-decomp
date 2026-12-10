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
TInitializer::TInitializer() // FUNCTION: SHH 0x1007fca0
{

	m4Identity.Identity();
}


static TInitializer hack;


void TMatrix4::WriteToLog(const char* prefix) // FUNCTION: SHH 0x1007fd30
{





	TString str("%s rx=<%.3f %.3f %.3f> ry=<%.3f %.3f %.3f> rz=<%.3f %.3f %.3f> rl=<%.3f %.3f %.3f>", prefix, rx.x, rx.y, rx.z, ry.x, ry.y, ry.z, rz.x, rz.y, rz.z, rl.x, rl.y, rl.z);
	Log(str);
}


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


void Matrix3Copy(TMatrix3* pDst, const TMatrix3* pSrc) // FUNCTION: SHH 0x1007fee0
{
	pDst->rx = pSrc->rx;
	pDst->ry = pSrc->ry;
	pDst->rz = pSrc->rz;


}


void Matrix4Copy(TMatrix4* pDst, const TMatrix4* pSrc) // FUNCTION: SHH 0x1007ff40
{
	pDst->rx = pSrc->rx;
	pDst->ry = pSrc->ry;
	pDst->rz = pSrc->rz;
	pDst->rl = pSrc->rl;



}


bool Matrix3Equals(const TMatrix3& mat1, const TMatrix3& mat2) // FUNCTION: SHH 0x1007ffc0
{
	return MemCmp(&mat1, &mat2, sizeof(TMatrix3)) == 0;
}


bool Matrix4Equals(const TMatrix4& mat1, const TMatrix4& mat2) // FUNCTION: SHH 0x1007fff0
{
	return MemCmp(&mat1, &mat2, sizeof(TMatrix4)) == 0;
}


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
















TVector TMatrix3Methods::SolveLinearEquation(const TVector& v1, const TMatrix3& tm1, const TMatrix3& tm2) // FUNCTION: SHH 0x10081260
{
	TMatrix3 inverse;
	BuildInverse(tm1, inverse);
	inverse *= tm2;
	return inverse * v1;


}


void Matrix3InverseAffineScale(TMatrix3* pDst, const TMatrix3* pSrc) // STUB: SHH 0x100812c0 // The column-based inverse still schedules differently and changes emission of TMatrix3::ExtractScale.
{
	TMatrix3 mat(*pSrc);
	TVector scale;
	mat.ExtractScale(&scale);
	Matrix3Inverse(pDst, &mat);
	pDst->rx.Set(pDst->rx.x / scale.x, pDst->rx.y / scale.y, pDst->rx.z / scale.z);
	pDst->ry.Set(pDst->ry.x / scale.x, pDst->ry.y / scale.y, pDst->ry.z / scale.z);
	pDst->rz.Set(pDst->rz.x / scale.x, pDst->rz.y / scale.y, pDst->rz.z / scale.z);















}


void Matrix4InverseAffineScale(TMatrix4* pDst, const TMatrix4* pSrc) // STUB: SHH 0x10081600 // The normalized basis and translation terms agree. Their SSE loads and multiplies still schedule differently.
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

	pDst->rl.x = -(pDst->rx.x * pSrc->rl.x + pDst->ry.x * pSrc->rl.y + pDst->rz.x * pSrc->rl.z);
	pDst->rl.y = -(pDst->rx.y * pSrc->rl.x + pDst->ry.y * pSrc->rl.y + pDst->rz.y * pSrc->rl.z);
	pDst->rl.z = -(pDst->rx.z * pSrc->rl.x + pDst->ry.z * pSrc->rl.y + pDst->rz.z * pSrc->rl.z);



}


bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t) // STUB: SHH 0x10081a90 // Quaternion conversion, sign selection and interpolation are present. The temporary layout and SSE scheduling differ.
{

	TVector pos = from.rl * (1.0f - t) + to.rl * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	if ((q1.x * q2.x + q1.y * q2.y) + q1.z * q2.z + q1.w * q2.w < 0.0f)
	{
		q2.x = -q2.x; q2.y = -q2.y; q2.z = -q2.z; q2.w = -q2.w;
	}

	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;

	return dst.rl.LengthSquared() < 0.01f && MAbs(q1.x - q2.x) < 0.01f && MAbs(q1.y - q2.y) < 0.01f
		&& MAbs(q1.z - q2.z) < 0.01f && MAbs(q1.w - q2.w) < 0.01f;
}

bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& _from, const TMatrix4& _to, float t) // STUB: SHH 0x10081e80 // The normalized basis and interpolated scale use different SSE scheduling and temporary layout.
{
	TVector pos = _from.rl * (1.0f - t) + _to.rl * t;

	TMatrix4 from(_from);
	TVector scale1;
	from.ExtractScale(&scale1);

	TMatrix4 to(_to);
	TVector scale2;
	to.ExtractScale(&scale2);
	TVector scale = scale1 * (1.0f - t) + scale2 * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	if ((q1.x * q2.x + q1.y * q2.y) + q1.z * q2.z + q1.w * q2.w < 0.0f)
	{
		q2.x = -q2.x; q2.y = -q2.y; q2.z = -q2.z; q2.w = -q2.w;
	}
	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;
	dst.rx *= scale.x;
	dst.ry *= scale.y;
	dst.rz *= scale.z;

	return dst.rl.LengthSquared() < 0.01f && MAbs(q1.x - q2.x) < 0.01f && MAbs(q1.y - q2.y) < 0.01f
		&& MAbs(q1.z - q2.z) < 0.01f && MAbs(q1.w - q2.w) < 0.01f;
}

void Matrix4LookAt(TMatrix4& mOut, const TVector& vEyeLoc, const TVector& vAtLoc, const TVector& vUp) // STUB: SHH 0x10082b70 // The degenerate direction and basis normalization branches still differ.
{
	TVector dir = vAtLoc - vEyeLoc;
	if (dir.Normalize() == 0.0f)
	{
		mOut.Identity();

		mOut.rl = vEyeLoc;
		return;
	}
	TVector right = vUp % dir;

	right.Normalize();

	TVector up = dir % right;
	up.Normalize();


	mOut.Set(right, up, dir, vEyeLoc);
}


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

// STUB: SHH 0x1007ee40 ?MSqrt@@YAMM@Z // The current optimized callers do not emit the retail MSqrt COMDAT.

// FUNCTION: SHH 0x10081080 ??0TMatrix4@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1007ec40 _cosf
// FUNCTION: SHH 0x1007ee00 ?MAbs@@YANN@Z
// FUNCTION: SHH 0x1007ee60 ?MathIsEqual@@YA_NMMM@Z
// STUB: SHH 0x1007eed0 ?MSin@@YAMM@Z // The current optimized callers do not emit the retail MSin COMDAT.
// STUB: SHH 0x1007eef0 ?MCos@@YAMM@Z // The current optimized callers do not emit the retail MCos COMDAT.
// FUNCTION: SHH 0x1007ef10 ?MSinCos@@YAXMPAM0@Z
// FUNCTION: SHH 0x1007ef50 ?Compare@TVector@@QBE_NABU1@M@Z
// FUNCTION: SHH 0x1007f040 ??XTVector@@QAEAAU0@M@Z
// FUNCTION: SHH 0x1007f0b0 ?Length@TVector@@QBEMXZ
// FUNCTION: SHH 0x1007f0f0 ??0TMatrix3@@QAE@XZ
// STUB: SHH 0x1007f100 ??0TMatrix3@@QAE@ABUTVector@@00@Z // The current optimized callers do not emit the retail three-vector constructor.
// FUNCTION: SHH 0x1007f160 ??0TMatrix3@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1007f1c0 ?Multiply@TMatrix3@@QAEXABU1@0@Z
// FUNCTION: SHH 0x1007f1e0 ?Set@TMatrix4@@QAEXABUTVector@@000@Z
// FUNCTION: SHH 0x1007f260 ??XTMatrix3@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1007f2f0 ?ExtractScale@TMatrix3@@QAEXPAUTVector@@@Z
// STUB: SHH 0x1007f570 ?Matrix3Transform@@YAXPAUTVector@@PBUTMatrix3@@PBU1@@Z // The runtime SSE branch uses a different load, broadcast and store sequence.
// FUNCTION: SHH 0x1007f7a0 ?ExtractScale@TMatrix4@@QAEXPAUTVector@@@Z
// STUB: SHH 0x1007fa20 ?Matrix4Transform@@YAXPAUTVector@@PBUTMatrix4@@PBU1@@Z // The runtime SSE branch uses a different load, broadcast and store sequence.
// FUNCTION: SHH 0x1007fc60 ??$MathAbs@M@@YAMM@Z
// FUNCTION: SHH 0x100802d0 ?Determinant22@TInline@?1??BuildInverse@TMatrix3Methods@@SA_NABUTMatrix3@@AAU4@@Z@SANNNNN@Z
// FUNCTION: SHH 0x100802f0 ?Determinant33@TInline@?1??BuildInverse@TMatrix3Methods@@SA_NABUTMatrix3@@AAU4@@Z@SANNNNNNNNNN@Z
// FUNCTION: SHH 0x100803d0 ?BuildInverse@TInline@?1??0TMatrix3Methods@@SA_NABUTMatrix3@@AAU3@@Z@SA_N01@Z
// FUNCTION: SHH 0x10080f30 ??LTVector@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x10080fe0 ??DTMatrix3@@QBE?AUTVector@@ABU1@@Z
// STUB: SHH 0x10081010 ??0TMatrix4@@QAE@_N@Z // The current optimized callers do not emit the retail bool constructor.




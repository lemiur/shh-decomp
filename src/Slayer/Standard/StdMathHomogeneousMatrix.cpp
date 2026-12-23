// StdMathHomogeneousMatrix.cpp -- homogeneous transformations and matrix inversion.

#include "StdMathHomogeneousMatrix.h"
#include <exception>
// GLOBAL: SHH 0x119f34d0
const TMatrix4x4 TMatrix4x4::IDENTITY(true);









// Makes this a rotation by `rad` radians around an axis through the origin. The axis may have any length except
// 0.
void TMatrix4x4::SetToRotation(const TVector& _axis, float rad) // FUNCTION: SHH 0x10079be0
{
	TVector axis(_axis);
	float s;
	float c;





	MSinCos(rad, &s, &c);

	float t = 1.0f - c;

	axis.Normalize();

	float x = axis.x;
	float y = axis.y;
	float z = axis.z;

	float xy = x * y;
	float xz = x * z;
	float yz = y * z;

	float txy = t * xy;
	float txz = t * xz;
	float tyz = t * yz;

	float sx = s * x;
	float sy = s * y;
	float sz = s * z;

	rx.Set(t * x * x + c, txy - sz, txz + sy, 0.0f);
	ry.Set(txy + sz, t * y * y + c, tyz - sx, 0.0f);
	rz.Set(txz - sy, tyz + sx, t * z * z + c, 0.0f);

	rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

// Makes this a projection without perspective: the given box becomes -1 to 1 in x and y, and 0 (near) to 1
// (far) in z.
void TMatrix4x4::SetToOrthoProjection(const TVector& leftBottomNear, const TVector& rightTopFar) // FUNCTION: SHH 0x10079f80
{
	rx.Set(2.0f / (rightTopFar.x - leftBottomNear.x), 0.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 2.0f / (rightTopFar.y - leftBottomNear.y), 0.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f / (leftBottomNear.z - rightTopFar.z), 0.0f);
	rz *= -1.0f;
	rl.Set((leftBottomNear.x + rightTopFar.x) / (leftBottomNear.x - rightTopFar.x),
		(leftBottomNear.y + rightTopFar.y) / (leftBottomNear.y - rightTopFar.y),
		leftBottomNear.z / (leftBottomNear.z - rightTopFar.z), 1.0f);
}


// Computes the inverse of a matrix; `in` and tmInverse must be different objects. Returns false and leaves
// tmInverse alone when the matrix has no inverse, which means a determinant of nearly 0.
bool TMatrix4x4Methods::BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse) // FUNCTION: SHH 0x1007a1c0
{
	struct TInline
	{
		static double Determinant22(double fA1, double fA2, double fB1, double fB2) // FUNCTION: SHH 0x1007a1e0
		{
			return fA1 * fB2 - fA2 * fB1;
		}

		static double Determinant33(double fA1, double fA2, double fA3,
			double fB1, double fB2, double fB3,
			double fC1, double fC2, double fC3) // FUNCTION: SHH 0x1007a200
		{
			double determinant = fA1 * Determinant22(fB2, fB3, fC2, fC3);
			determinant -= fB1 * Determinant22(fA2, fA3, fC2, fC3);
			determinant += fC1 * Determinant22(fA2, fA3, fB2, fB3);
			if ((determinant < 0.0 ? -determinant : determinant) < 1.0e-7f)
			{
				determinant = 0.0;
			}
			return determinant;
		}
		// Returns the determinant of a 4x4 matrix; values closer to 0 than 1.0e-7 become exactly 0.
		static double Determinant44(const TMatrix4x4& in) // FUNCTION: SHH 0x1007a300
		{
			double determinant = in.rx.x * Determinant33(in.ry.y, in.rz.y, in.rl.y,
				in.ry.z, in.rz.z, in.rl.z,
				in.ry.w, in.rz.w, in.rl.w);
			determinant -= in.rx.y * Determinant33(in.ry.x, in.rz.x, in.rl.x,
				in.ry.z, in.rz.z, in.rl.z,
				in.ry.w, in.rz.w, in.rl.w);
			determinant += in.rx.z * Determinant33(in.ry.x, in.rz.x, in.rl.x,
				in.ry.y, in.rz.y, in.rl.y,
				in.ry.w, in.rz.w, in.rl.w);
			determinant -= in.rx.w * Determinant33(in.ry.x, in.rz.x, in.rl.x,
				in.ry.y, in.rz.y, in.rl.y,
				in.ry.z, in.rz.z, in.rl.z);
			if ((determinant < 0.0 ? -determinant : determinant) < 1.0e-7f)
			{
				determinant = 0.0;
			}
			return determinant;
		}
		// Builds the inverse from the cofactors and the determinant; returns false when there is none.
		static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse) // FUNCTION: SHH 0x1007a600
		{
			bool success = false;
			double determinant = Determinant44(in);
			if ((determinant < 0.0 ? -determinant : determinant) > 1.0e-7f)
			{
				determinant = 1.0 / determinant;
				tmInverse.rx.x = Determinant33(in.ry.y, in.rz.y, in.rl.y,
					in.ry.z, in.rz.z, in.rl.z,
					in.ry.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.ry.x = -Determinant33(in.ry.x, in.rz.x, in.rl.x,
					in.ry.z, in.rz.z, in.rl.z,
					in.ry.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.rz.x = Determinant33(in.ry.x, in.rz.x, in.rl.x,
					in.ry.y, in.rz.y, in.rl.y,
					in.ry.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.rl.x = -Determinant33(in.ry.x, in.rz.x, in.rl.x,
					in.ry.y, in.rz.y, in.rl.y,
					in.ry.z, in.rz.z, in.rl.z) * determinant;
				tmInverse.rx.y = -Determinant33(in.rx.y, in.rz.y, in.rl.y,
					in.rx.z, in.rz.z, in.rl.z,
					in.rx.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.ry.y = Determinant33(in.rx.x, in.rz.x, in.rl.x,
					in.rx.z, in.rz.z, in.rl.z,
					in.rx.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.rz.y = -Determinant33(in.rx.x, in.rz.x, in.rl.x,
					in.rx.y, in.rz.y, in.rl.y,
					in.rx.w, in.rz.w, in.rl.w) * determinant;
				tmInverse.rl.y = Determinant33(in.rx.x, in.rz.x, in.rl.x,
					in.rx.y, in.rz.y, in.rl.y,
					in.rx.z, in.rz.z, in.rl.z) * determinant;
				tmInverse.rx.z = Determinant33(in.rx.y, in.ry.y, in.rl.y,
					in.rx.z, in.ry.z, in.rl.z,
					in.rx.w, in.ry.w, in.rl.w) * determinant;
				tmInverse.ry.z = -Determinant33(in.rx.x, in.ry.x, in.rl.x,
					in.rx.z, in.ry.z, in.rl.z,
					in.rx.w, in.ry.w, in.rl.w) * determinant;
				tmInverse.rz.z = Determinant33(in.rx.x, in.ry.x, in.rl.x,
					in.rx.y, in.ry.y, in.rl.y,
					in.rx.w, in.ry.w, in.rl.w) * determinant;
				tmInverse.rl.z = -Determinant33(in.rx.x, in.ry.x, in.rl.x,
					in.rx.y, in.ry.y, in.rl.y,
					in.rx.z, in.ry.z, in.rl.z) * determinant;
				tmInverse.rx.w = -Determinant33(in.rx.y, in.ry.y, in.rz.y,
					in.rx.z, in.ry.z, in.rz.z,
					in.rx.w, in.ry.w, in.rz.w) * determinant;
				tmInverse.ry.w = Determinant33(in.rx.x, in.ry.x, in.rz.x,
					in.rx.z, in.ry.z, in.rz.z,
					in.rx.w, in.ry.w, in.rz.w) * determinant;
				tmInverse.rz.w = -Determinant33(in.rx.x, in.ry.x, in.rz.x,
					in.rx.y, in.ry.y, in.rz.y,
					in.rx.w, in.ry.w, in.rz.w) * determinant;
				tmInverse.rl.w = Determinant33(in.rx.x, in.ry.x, in.rz.x,
					in.rx.y, in.ry.y, in.rz.y,
					in.rx.z, in.ry.z, in.rz.z) * determinant;
				success = true;
			}
			return success;
		}
	};
	return TInline::BuildInverse(in, tmInverse);
}

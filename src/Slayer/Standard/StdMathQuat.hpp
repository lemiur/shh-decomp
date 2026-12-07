#ifndef STDMATHQUAT_HPP
#define STDMATHQUAT_HPP

inline bool TQuat::IsIdentity() const // FUNCTION: SHH 0x102e8a00
{
	return MAbs(x) < 0.0001f && MAbs(y) < 0.0001f && MAbs(z) < 0.0001f;
}

inline TQuat TQuat::operator*(float s) const
{
	return TQuat(x * s, y * s, z * s, w * s);
}

inline TQuat TQuat::operator~() const // FUNCTION: SHH 0x102e2050
{
	return TQuat(-x, -y, -z, w);
}

inline TQuat TQuat::operator*(const TVector& v) const
{
	return *this * TQuat(v.x, v.y, v.z, 0.0f);
}

inline TQuat TQuat::operator+(const TQuat& q) const
{
	return TQuat(x + q.x, y + q.y, z + q.z, w + q.w);
}

inline TQuat& TQuat::MakeClosest(const TQuat& qto)
{
	float dot = qto.x * x + qto.y * y + qto.z * z + qto.w * w;
	if (dot < 0.0f)
	{
		x = -x;
		y = -y;
		z = -z;
		w = -w;
	}
	return *this;
}

inline TQuat MQuatMultiply(const TQuat& q, const TVector& v) // FUNCTION: SHH 0x102e2110
{
	TQuat ret;
	ret.w = -(q.x * v.x + q.y * v.y + q.z * v.z);
	ret.x = q.w * v.x + q.y * v.z - q.z * v.y;
	ret.y = q.w * v.y + q.z * v.x - q.x * v.z;
	ret.z = q.w * v.z + q.x * v.y - q.y * v.x;
	return ret;
}

inline TVector MQuatRotate(const TQuat& q, const TVector& v) // FUNCTION: SHH 0x102e1f90
{
	TQuat qv = MQuatMultiply(q, v);
	TQuat res = qv * ~q;
	return TVector(res.x, res.y, res.z);
}

#endif

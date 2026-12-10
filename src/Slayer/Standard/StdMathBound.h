#ifndef STDMATHBOUND_H
#define STDMATHBOUND_H

#include "StdMathVector.h"
#include "StdMathTrig.h"

struct TPlane;
struct TBoundSphere;

struct TBoundBox
{
	TVectorP m_vMin;
	TVectorP m_vMax;
	bool IsValid() const;
	TBoundBox();
	bool operator==(const TBoundBox& other);
	bool operator!=(const TBoundBox& other) { return !(*this == other); }
	TBoundBox(const TBoundBox& bb);
	TBoundBox(const TVector& vMin, const TVector& vMax);
	TBoundBox& operator+=(const TBoundBox& bb);
	TBoundBox& operator+=(const TVector& vOffset);
	TBoundBox& operator-=(const TVector& vOffset);
	void Scale(const TVector& vScale);
	TBoundBox operator+(const TBoundBox& bb);
	bool Contains(const TVector& vPoint, float fExtend) const;
	bool Contains(const TBoundBox& bb, float fExtend) const;
	TVector GetCenter() const;
	float GetRadius() const; float GetMaxRadius() const; float GetXLength() const { return m_vMax.x - m_vMin.x; } float GetYLength() const { return m_vMax.y - m_vMin.y; } float GetZLength() const { return m_vMax.z - m_vMin.z; }
	void ToSphere(TBoundSphere& sphere) const;
	void FromBoxes(TBoundBox* boxes, unsigned int numBoxes);
	void SplitQuad(TBoundBox* box) const;
	bool CollidesWith(const TBoundBox& other, float fExtend) const;
	bool CollidesWith2D_XZ(const TBoundBox& other, float fExtend) const;
	void GeneratePlanes(TPlane* pDst) const;
	void AddPoint(const TVector& vPoint);
	void Add(const TBoundBox& bb);
	void Inflate(const TVector& vInflate);
	bool Contains2D_XZ(const TVector& vPoint, float fExtend) const;
	bool Contains2D_XZ(const TBoundBox& bb, float fExtend) const;
	void SplitOct(TBoundBox* box) const;
	void Reset();
	void SetOrigin(const TVector& vOrigin);
	void GenerateCornerVectors(TVector* pDst) const;
	float ClosestDistanceToPoint(const TVector& vPoint) const;
};
namespace opt
{
	template <> struct IsPOD<TBoundBox> : public detail::IsPODTrue {};
}

inline void TBoundBox::Reset() // FUNCTION: SHH 0x10092ba0
{
	m_vMin.Set(1.0e38f, 1.0e38f, 1.0e38f);
	m_vMax.Set(-1.0e38f, -1.0e38f, -1.0e38f);
}

inline void TBoundBox::SetOrigin(const TVector& vOrigin) // FUNCTION: SHH 0x1103c510
{
	m_vMax += vOrigin;
	m_vMin += vOrigin;
}

inline void TBoundBox::Scale(const TVector& vScale) // STUB: SHH 0x103314c0 // TVector(const TVectorP&) inlined in StdMathVector.h vs out-of-line call in retail
{
	TVector vCenter = (m_vMax + m_vMin) * 0.5f;
	*this -= vCenter;
	m_vMax *= vScale;
	m_vMin *= vScale;
	*this += vCenter;
}

inline TBoundBox& TBoundBox::operator+=(const TVector& vOffset) // FUNCTION: SHH 0x10331660
{
	m_vMin += vOffset;
	m_vMax += vOffset;
	return *this;
}

inline TBoundBox& TBoundBox::operator-=(const TVector& vOffset) // FUNCTION: SHH 0x10331790
{
	m_vMin -= vOffset;
	m_vMax -= vOffset;
	return *this;
}

inline bool TBoundBox::Contains2D_XZ(const TBoundBox& bb, float fExtend) const // FUNCTION: SHH 0x103327e0
{
	return bb.m_vMin.x >= m_vMin.x - fExtend && bb.m_vMin.z >= m_vMin.z - fExtend &&
		bb.m_vMax.x <= m_vMax.x + fExtend && bb.m_vMax.z <= m_vMax.z + fExtend;
}

inline void TBoundBox::GenerateCornerVectors(TVector* pDst) const // FUNCTION: SHH 0x10346be0
{
	pDst[0].Set(m_vMin.x, m_vMin.y, m_vMin.z);
	pDst[1].Set(m_vMin.x, m_vMin.y, m_vMax.z);
	pDst[2].Set(m_vMin.x, m_vMax.y, m_vMin.z);
	pDst[3].Set(m_vMin.x, m_vMax.y, m_vMax.z);
	pDst[4].Set(m_vMax.x, m_vMin.y, m_vMin.z);
	pDst[5].Set(m_vMax.x, m_vMin.y, m_vMax.z);
	pDst[6].Set(m_vMax.x, m_vMax.y, m_vMin.z);
	pDst[7].Set(m_vMax.x, m_vMax.y, m_vMax.z);
}

struct TBoundSphere
{
	TVectorP m_center;
	float m_radius;

	TBoundSphere() : m_center(0.0f, 0.0f, 0.0f), m_radius(0.0f) {} // FUNCTION: SHH 0x10092a50
	TBoundSphere(const TVector& center, float radius) : m_center(center), m_radius(radius) {}
	TBoundSphere(const TBoundSphere& copy) : m_center(copy.m_center), m_radius(copy.m_radius) {}
	TBoundSphere& operator=(const TBoundSphere& copy)
	{
		if (this == &copy)
			return *this;
		m_center = copy.m_center;
		m_radius = copy.m_radius;
		return *this;
	}

	void ToBoundBox(TBoundBox& retVal) const;
	TVector GetCenter() const { return TVector(m_center); }
	float GetRadius() const { return m_radius; }
};

inline TBoundBox::TBoundBox() // FUNCTION: SHH 0x10093320
{
	Reset();
}

inline TBoundBox::TBoundBox(const TBoundBox& bb) // FUNCTION: SHH 0x10092a70
{
	m_vMin = bb.m_vMin;
	m_vMax = bb.m_vMax;
}

inline void TBoundBox::AddPoint(const TVector& vPoint)
{
	m_vMin.x = MathMin(m_vMin.x, vPoint.x);
	m_vMin.y = MathMin(m_vMin.y, vPoint.y);
	m_vMin.z = MathMin(m_vMin.z, vPoint.z);
	m_vMax.x = MathMax(m_vMax.x, vPoint.x);
	m_vMax.y = MathMax(m_vMax.y, vPoint.y);
	m_vMax.z = MathMax(m_vMax.z, vPoint.z);
}

inline TBoundBox::TBoundBox(const TVector& vMin, const TVector& vMax) // FUNCTION: SHH 0x10093360
{
	Reset();
	AddPoint(vMin);
	AddPoint(vMax);
}

inline TBoundBox& TBoundBox::operator+=(const TBoundBox& bb) // FUNCTION: SHH 0x10092ab0
{
	m_vMin.x = MathMin(m_vMin.x, bb.m_vMin.x);
	m_vMin.y = MathMin(m_vMin.y, bb.m_vMin.y);
	m_vMin.z = MathMin(m_vMin.z, bb.m_vMin.z);
	m_vMax.x = MathMax(m_vMax.x, bb.m_vMax.x);
	m_vMax.y = MathMax(m_vMax.y, bb.m_vMax.y);
	m_vMax.z = MathMax(m_vMax.z, bb.m_vMax.z);
	return *this;
}

inline TBoundBox TBoundBox::operator+(const TBoundBox& bb) // FUNCTION: SHH 0x10093570
{
	TBoundBox box(*this);
	box += bb;
	return box;
}

inline bool TBoundBox::Contains(const TVector& vPoint, float fExtend) const // FUNCTION: SHH 0x10092be0
{
	return vPoint.x >= m_vMin.x - fExtend && vPoint.x <= m_vMax.x + fExtend
		&& vPoint.y >= m_vMin.y - fExtend && vPoint.y <= m_vMax.y + fExtend
		&& vPoint.z >= m_vMin.z - fExtend && vPoint.z <= m_vMax.z + fExtend;
}

inline bool TBoundBox::Contains(const TBoundBox& bb, float fExtend) const // FUNCTION: SHH 0x100a1020
{
	return bb.m_vMin.x >= m_vMin.x - fExtend && bb.m_vMin.y >= m_vMin.y - fExtend && bb.m_vMin.z >= m_vMin.z - fExtend
		&& bb.m_vMax.x <= m_vMax.x + fExtend && bb.m_vMax.y <= m_vMax.y + fExtend && bb.m_vMax.z <= m_vMax.z + fExtend;
}

inline TVector TBoundBox::GetCenter() const // FUNCTION: SHH 0x10093680
{
	return TVector((m_vMax + m_vMin) * 0.5f);
}

inline float TBoundBox::GetRadius() const { return (m_vMax - m_vMin).Length() * 0.5; }
inline float TBoundBox::GetMaxRadius() const
{
	float fWidth, fHeight, fDepth;
	fDepth = m_vMax.z - m_vMin.z;
	fHeight = m_vMax.y - m_vMin.y;
	fWidth = m_vMax.x - m_vMin.x;
	return MathMax(MathMax(fWidth, fHeight), fDepth) * 0.5;
}



inline void TBoundBox::ToSphere(TBoundSphere& sphere) const // FUNCTION: SHH 0x10093730
{
	sphere.m_center = GetCenter();
	sphere.m_radius = (m_vMax - m_vMin).Length() * 0.5f;
}

inline void TBoundBox::FromBoxes(TBoundBox* boxes, unsigned int numBoxes) // STUB: SHH 0x10093890 // The bounding-box temporaries have a different copy and accumulation schedule.
{
	TBoundBox box = boxes[0];
	for (unsigned int i = 1; i < numBoxes; ++i)
		box = box + boxes[i];
	*this = box;
}

inline void TBoundBox::SplitQuad(TBoundBox* box) const // STUB: SHH 0x10093a70 // Aligned vector temporaries and their argument staging differ.
{
	TVectorP center = (m_vMin + m_vMax) * 0.5f;
	TVector vMin(m_vMin);
	TVector vMax(m_vMax);
	box[0] = TBoundBox(TVector(center.x, vMin.y, center.z), vMax);
	box[1] = TBoundBox(TVector(vMin.x, vMin.y, center.z), TVector(center.x, vMax.y, vMax.z));
	box[2] = TBoundBox(vMin, TVector(center.x, vMax.y, center.z));
	box[3] = TBoundBox(TVector(center.x, vMin.y, vMin.z), TVector(vMax.x, vMax.y, center.z));
}

inline void TBoundBox::SplitOct(TBoundBox* box) const // FUNCTION: SHH 0x108a0360
{
	TVector cent = GetCenter();
	TVector emax(m_vMax);
	TVector emin(m_vMin);

	box[0] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emax.x, emax.y, emax.z));
	box[1] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emin.x, emax.y, emax.z));
	box[2] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emax.x, emin.y, emax.z));
	box[3] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emin.x, emin.y, emax.z));
	box[4] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emax.x, emax.y, emin.z));
	box[5] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emin.x, emax.y, emin.z));
	box[6] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emax.x, emin.y, emin.z));
	box[7] = TBoundBox(TVector(cent.x, cent.y, cent.z), TVector(emin.x, emin.y, emin.z));
}

inline void TBoundSphere::ToBoundBox(TBoundBox& retVal) const // FUNCTION: SHH 0x100a48b0
{
	TVector radius(m_radius, m_radius, m_radius);
	retVal.m_vMin = m_center - radius;
	retVal.m_vMax = m_center + radius;
}

inline bool TBoundBox::operator==(const TBoundBox& bb) // FUNCTION: SHH 0x10072280
{
	return m_vMin == bb.m_vMin && m_vMax == bb.m_vMax;
}

inline bool TBoundBox::IsValid() const // FUNCTION: SHH 0x106e2f10
{
	return m_vMin.x <= m_vMax.x && m_vMin.y <= m_vMax.y && m_vMin.z <= m_vMax.z;
}

inline bool TBoundBox::CollidesWith2D_XZ(const TBoundBox& other, float fExtend) const // FUNCTION: SHH 0x105e38d0
{
	return other.m_vMax.x + fExtend >= m_vMin.x
		&& other.m_vMax.z + fExtend >= m_vMin.z
		&& other.m_vMin.x - fExtend <= m_vMax.x
		&& other.m_vMin.z - fExtend <= m_vMax.z;
}

inline bool TBoundBox::CollidesWith(const TBoundBox& other, float fExtend) const // FUNCTION: SHH 0x106cda50
{
	return other.m_vMax.x + fExtend >= m_vMin.x
		&& other.m_vMax.y + fExtend >= m_vMin.y
		&& other.m_vMax.z + fExtend >= m_vMin.z
		&& other.m_vMin.x - fExtend <= m_vMax.x
		&& other.m_vMin.y - fExtend <= m_vMax.y
		&& other.m_vMin.z - fExtend <= m_vMax.z;
}

#endif

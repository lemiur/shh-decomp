// flags: /O2 /Ob2
#include "TSplineHermite.h"
#include "StdMem_Track.h"







TSplineHermite::TSplineHermite() // FUNCTION: SHH 0x100f8010
{
	m_bUseSplineTime = false;
	m_bIsLooped = false;
	m_bIsLoopable = false;
	m_fHC1 = 0.0f;
	m_fHC2 = 0.0f;
	m_fHC3 = 0.0f;
	m_fHC4 = 0.0f;


}

TSplineHermite::~TSplineHermite() // FUNCTION: SHH 0x100f8070
{

}

int TSplineHermite::AppendKnot(int ntime, float x, float y, float z, float t, float c, float b, bool bLinear) // FUNCTION: SHH 0x100f8f50
{
	int nKnot = TSplineMaster::AppendKnot(ntime, x, y, z);









	if (nKnot >= 0)
	{
		SetKnotTCB(nKnot, t, c, b);
		SetKnotLinear(nKnot, bLinear);
	}
	return nKnot;
}

void TSplineHermite::PrepareHermite(float fTime) // STUB: SHH 0x100f8080 // Coefficient evaluation still differs in floating-point scheduling and store order.
{
	float fTimeSquared = fTime * fTime;
	float fTimeCubed = fTimeSquared * fTime;
	float fHC2 = 3.0f * fTimeSquared - fTimeCubed - fTimeCubed;
	m_fHC2 = fHC2;
	m_fHC3 = fTimeCubed - fTimeSquared - fTimeSquared + fTime;
	m_fTime = fTime;
	m_fHC1 = 1.0f - fHC2;
	m_fHC4 = fTimeCubed - fTimeSquared;
}

TVector TSplineHermite::Interpolate(int nStartKnot) // STUB: SHH 0x100f8250 // Endpoint timing and linear-knot branches still differ.
{
	int nLast = m_vKnotList.Length() - 1;
	if (nLast < 0)
	{
		return TVector(0.0f, 0.0f, 0.0f);
	}
	if (nLast == 0)
	{
		return TVector(m_vKnotList[0].x, m_vKnotList[0].y, m_vKnotList[0].z);
	}
	if (nLast == 1)
	{
		return TVector(
			m_fTime * m_vKnotList[0].x + (1.0f - m_fTime) * m_vKnotList[1].x,
			m_fTime * m_vKnotList[0].y + (1.0f - m_fTime) * m_vKnotList[1].y,
			m_fTime * m_vKnotList[0].z + (1.0f - m_fTime) * m_vKnotList[1].z);
	}
	const TTCBKnot& k0 = m_vKnotList[nStartKnot];
	const TTCBKnot& k1 = m_vKnotList[nStartKnot + 1];
	const TTCBKnot& prev = m_vKnotList[nStartKnot > 0 ? nStartKnot - 1 : (m_bIsLooped ? nLast - 1 : 0)];
	const TTCBKnot& next = m_vKnotList[nStartKnot + 2 <= nLast ? nStartKnot + 2 : (m_bIsLooped ? 1 : nLast)];
	TVector p0(k0.x, k0.y, k0.z);
	TVector p1(k1.x, k1.y, k1.z);
	if (k0.linear)
	{
		return p0 * (1.0f - m_fTime) + p1 * m_fTime;
	}
	TVector pPrev(prev.x, prev.y, prev.z);
	TVector pNext(next.x, next.y, next.z);
	float adj0 = 0.5f;
	float adj1 = 0.5f;
	if (m_bUseSplineTime)
	{
		adj0 = (float)(k1.time - k0.time) / (k1.time - prev.time);
		adj1 = (float)(k1.time - k0.time) / (next.time - k0.time);
	}
	TVector d0 = (p0 - pPrev) * (adj0 * (1.0f - k0.a) * (1.0f + k0.b) * (1.0f + k0.c))
	           + (p1 - p0) * (adj0 * (1.0f - k0.a) * (1.0f - k0.b) * (1.0f - k0.c));
	TVector d1 = (p1 - p0) * (adj1 * (1.0f - k1.a) * (1.0f - k1.b) * (1.0f + k1.c))
	           + (pNext - p1) * (adj1 * (1.0f - k1.a) * (1.0f + k1.b) * (1.0f - k1.c));
	return p0 * m_fHC1 + p1 * m_fHC2 + d0 * m_fHC3 + d1 * m_fHC4;































































}

TVector TSplineHermite::Interpolate(float fPortion, int nStartKnot) // STUB: SHH 0x100f8d10 // Inlined Hermite preparation still schedules coefficient stores differently.
{
	PrepareHermite(fPortion);
	return Interpolate(nStartKnot);
}

bool TSplineHermite::SetKnotTCB(int nKnot, float t, float c, float b) // FUNCTION: SHH 0x100f8df0
{


	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{

		m_vKnotList[nKnot].a = t;
		m_vKnotList[nKnot].b = c;
		m_vKnotList[nKnot].c = b;

		return true;
	}

	return false;
}

bool TSplineHermite::SetKnotLinear(int nKnot, bool bLinear) // FUNCTION: SHH 0x100f8e60
{


	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{

		m_vKnotList[nKnot].linear = bLinear;

		return true;
	}

	return false;
}

TVector TSplineHermite::GetKnotTCB(int nKnot) // FUNCTION: SHH 0x100f8e90
{
	TVector ret;

	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{

		ret.x = m_vKnotList[nKnot].a;
		ret.y = m_vKnotList[nKnot].b;
		ret.z = m_vKnotList[nKnot].c;
	}



	else
	{
		ret.x = ret.y = ret.z = 0.0f;
	}


	return ret;
}

bool TSplineHermite::IsKnotLinear(int nKnot) // FUNCTION: SHH 0x100f8f20
{


	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{

		return m_vKnotList[nKnot].linear;
	}

	return false;
}


// Header-owned functions in this object:

// FUNCTION: SHH 0x100f8150
// FUNCTION: SHH 0x100f8240

// Compiler-generated in this object:
// FUNCTION: SHH 0x100f8210 ??_GTSplineHermite@@UAEPAXI@Z

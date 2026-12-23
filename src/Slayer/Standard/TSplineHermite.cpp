// flags: /O2 /Ob2
#include "TSplineHermite.h"
#include "StdMem_Track.h"






// Starts as an open curve without knots. The amount of time between the knots does not influence its shape.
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
// Nothing to release beyond the knot list.
TSplineHermite::~TSplineHermite() // FUNCTION: SHH 0x100f8070
{

}
// Adds a knot with tension, continuity and bias. The segment that ends at it is straight if bLinear is set.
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
// Computes the four Hermite blend factors for a portion from 0 to 1 of a segment.
void TSplineHermite::PrepareHermite(float fTime) // FUNCTION: SHH 0x100f8080
{
	m_fTime = fTime;
	float fTimeSquared = fTime * fTime;
	float fTimeCubed = fTime * fTimeSquared;
	float fHC2 = fTimeSquared * 3.0f - fTimeCubed - fTimeCubed;
	m_fHC1 = 1.0f - fHC2;
	m_fHC2 = fHC2;
	m_fHC3 = fTimeCubed - fTimeSquared - fTimeSquared + fTime;
	m_fHC4 = fTimeCubed - fTimeSquared;
}
// Returns the point after a knot for the prepared time. With just two knots the segment runs backwards.
TVector TSplineHermite::Interpolate(int nStartKnot) // FUNCTION: SHH 0x100f8250
{
	TVector ret;
	int nKnots = m_vKnotList.Length();
	int nLast = nKnots - 1;
	// R36: The unused duration still reads both endpoints before the empty-list test.
	int duration = m_vKnotList[nLast].time - m_vKnotList[0].time;
	if (!m_vKnotList.IsEmpty())
	{
		int firstTime = m_vKnotList[0].time;
		int lastTime = m_vKnotList[nLast].time;
		if (nKnots == 1)
		{
			ret.x = m_vKnotList[0].x;
			ret.y = m_vKnotList[0].y;
			ret.z = m_vKnotList[0].z;
			return ret;
		}
		if (nKnots == 2)
		{
			ret.x = m_fTime * m_vKnotList[0].x + (1.0f - m_fTime) * m_vKnotList[1].x;
			ret.y = m_fTime * m_vKnotList[0].y + (1.0f - m_fTime) * m_vKnotList[1].y;
			ret.z = m_fTime * m_vKnotList[0].z + (1.0f - m_fTime) * m_vKnotList[1].z;
		}
		else
		{
			TTCBKnot* k0 = &m_vKnotList[nStartKnot];
			TTCBKnot* k1 = nStartKnot < nLast ? &m_vKnotList[nStartKnot + 1] : 0;
			if (k1)
			{
				float out0 = (1.0f - k0->a) * (1.0f + k0->b) * (1.0f + k0->c);
				float out1 = (1.0f - k0->a) * (1.0f - k0->b) * (1.0f - k0->c);
				float in0 = (1.0f - k1->a) * (1.0f - k1->b) * (1.0f - k1->c);
				float in1 = (1.0f - k1->a) * (1.0f + k1->b) * (1.0f + k1->c);
				TTCBKnot *next, *prev;
				if (m_bIsLoopable || m_bIsLooped)
				{
					next = &m_vKnotList[(nStartKnot + 2) % nKnots];
					prev = nStartKnot - 1 < 0 ? &m_vKnotList[nLast] : &m_vKnotList[nStartKnot - 1];
				}
				else
				{
					if (nStartKnot + 2 >= nKnots) next = &m_vKnotList[nLast];
					else next = &m_vKnotList[nStartKnot + 2];
					prev = nStartKnot - 1 < 0 ? &m_vKnotList[0] : &m_vKnotList[nStartKnot - 1];
				}
				float adj0, adj1; // R36: Spline timing skips the assignments on equal times.
				if (m_bUseSplineTime)
				{
					float interval = (float)(k1->time - k0->time);
					if (k0->time != m_vKnotList[0].time)
						adj0 = interval / (float)(k1->time - prev->time);
					// R36: The second comparison uses the previous knot's time.
					if (k1->time != prev->time)
						adj1 = interval / (float)(next->time - k0->time);
				}
				else
					adj0 = adj1 = 0.5f;
				float delta, d0, d1;
				delta = k1->x - k0->x;
				if (!k1->linear)
				{
					if (k0->time == firstTime && !m_bIsLooped)
						d0 = (out0 + out1) * 0.5f * delta;
					else d0 = (out0 * (k0->x - prev->x) + out1 * delta) * adj0;
					if (k1->time == lastTime && !m_bIsLooped)
						d1 = (in0 + in1) * 0.5f * delta;
					else d1 = (in0 * delta + in1 * (next->x - k1->x)) * adj1;
					ret.x = m_fHC1 * k0->x + m_fHC2 * k1->x + m_fHC3 * d0 + m_fHC4 * d1;
				}
				else ret.x = k0->x + m_fTime * delta;
				delta = k1->y - k0->y;
				if (!k1->linear)
				{
					if (k0->time == firstTime && !m_bIsLooped)
						d0 = (out0 + out1) * 0.5f * delta;
					else d0 = (out0 * (k0->y - prev->y) + out1 * delta) * adj0;
					if (k1->time == lastTime && !m_bIsLooped)
						d1 = (in0 + in1) * 0.5f * delta;
					else d1 = (in0 * delta + in1 * (next->y - k1->y)) * adj1;
					ret.y = m_fHC1 * k0->y + m_fHC2 * k1->y + m_fHC3 * d0 + m_fHC4 * d1;
				}
				else ret.y = k0->y + m_fTime * delta;
				delta = k1->z - k0->z;
				if (!k1->linear)
				{
					if (k0->time == firstTime && !m_bIsLooped)
						d0 = (out0 + out1) * 0.5f * delta;
					else d0 = (out0 * (k0->z - prev->z) + out1 * delta) * adj0;
					if (k1->time == lastTime && !m_bIsLooped)
						d1 = (in0 + in1) * 0.5f * delta;
					else d1 = (in0 * delta + in1 * (next->z - k1->z)) * adj1;
					ret.z = m_fHC1 * k0->z + m_fHC2 * k1->z + m_fHC3 * d0 + m_fHC4 * d1;
				}
				else ret.z = k0->z + m_fTime * delta;
			}
			else
			{
				ret.x = m_vKnotList[nLast].x;
				ret.y = m_vKnotList[nLast].y;
				ret.z = m_vKnotList[nLast].z;
			}
		}
	}
	return ret;
}
// Prepares the blend factors and returns the point at that portion of the segment.
TVector TSplineHermite::Interpolate(float fPortion, int nStartKnot) // FUNCTION: SHH 0x100f8d10
{
	PrepareHermite(fPortion);
	return Interpolate(nStartKnot);
}
// Sets tension, continuity and bias of a knot. Returns false when there is no such knot.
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
// Makes the segment that ends at this knot straight or curved. Returns false when there is no such knot.
bool TSplineHermite::SetKnotLinear(int nKnot, bool bLinear) // FUNCTION: SHH 0x100f8e60
{


	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{

		m_vKnotList[nKnot].linear = bLinear;

		return true;
	}

	return false;
}
// Returns tension, continuity and bias as x, y and z, or zeros when there is no such knot.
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
// Returns true if the segment that ends at this knot is straight; false as well when there is no such knot.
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

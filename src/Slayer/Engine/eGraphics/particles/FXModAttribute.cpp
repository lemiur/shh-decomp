// FXModAttribute.cpp -- modulators for particle attributes

#include "FXModAttribute.h"
#include "StdArchive.h"
#include "StdMathVector.h"
#include "StdColor.h"









// STUB: SHH 0x11020260 // void TFXModMapper::Serialize(TArchive& aArchive) // The modulator table lookup and legacy archive variants are unresolved.























































// STUB: SHH 0x11021ec0 // float ProcessBehavior(float fNormalizedTime, const TFXModBehavior& aBehavior) // The time encoding and phase and curve evaluation are unresolved.














































// STUB: SHH 0x11020580 // float TFXModAttribute::ComputeResult(int nCount) const // The modulator evaluation and blend branches are unresolved.



























































































































































// TFXModAttribute::AddModMapper
int TFXModAttribute::AddModMapper(unsigned char nModIndex, unsigned char nBlendMode, float fScaler) // FUNCTION: SHH 0x11020f00
{
	int nCount = ModMapCount();
	if (nCount < MAX_MOD_MAPPERS)
	{
		m_ModMapper[nCount].m_bModIndex = nModIndex;
		if (nCount == 0)
		{
			++nCount;
			m_ModMapper[0].m_bBlendMode = (nCount << MOD_MAP_COUNT_SHIFT) | nBlendMode;
		}
		else
		{
			m_ModMapper[nCount].m_bBlendMode = nBlendMode;
			++nCount;
			m_ModMapper[0].m_bBlendMode &= MOD_MAP_BLEND_MASK;
			m_ModMapper[0].m_bBlendMode = (nCount << MOD_MAP_COUNT_SHIFT) | m_ModMapper[0].m_bBlendMode;
		}
	}
	return nCount;
}



// TFXModAttribute::GetModMapper
TFXModMapper* TFXModAttribute::GetModMapper(int index) // FUNCTION: SHH 0x11020fa0
{
	int nCount = ModMapCount();
	if (index >= 0 && index < nCount)
	{
		return &m_ModMapper[index];
	}
	else
	{
		return 0;
	}
}

// TFXModAttribute::DeleteModMapper
bool TFXModAttribute::DeleteModMapper(int index) // FUNCTION: SHH 0x11020fe0
{
	bool bResult = false;
	int nCount = ModMapCount();
	if (nCount > 0 && index < nCount)
	{
		for (int i = index; i < nCount - 1; ++i)
			m_ModMapper[i] = m_ModMapper[i + 1];
		m_ModMapper[nCount - 1].m_bModIndex = 0;
		m_ModMapper[nCount - 1].m_bBlendMode = 0;
		m_ModMapper[nCount - 1].m_aBehavior.GetBehavior() = 0;
		--nCount;
		m_ModMapper[0].m_bBlendMode &= MOD_MAP_BLEND_MASK;
		m_ModMapper[0].m_bBlendMode = (nCount << MOD_MAP_COUNT_SHIFT) | m_ModMapper[0].m_bBlendMode;
		bResult = true;
	}
	return bResult;
}








// TFXModAttribute::Serialize
void TFXModAttribute::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x110210e0
{
	aArchive << m_fMinimum;
	aArchive << m_fMaximum;

	unsigned int nModMapCount = MAX_MOD_MAPPERS;
	aArchive << nModMapCount;
	for (unsigned int i = 0; i < nModMapCount; ++i)
		m_ModMapper[i].Serialize(aArchive);
}




TArchive& operator<<(TArchive& aArchive, TFXModAttribute& V) // FUNCTION: SHH 0x11021170
{
	aArchive << V.m_fMinimum;
	aArchive << V.m_fMaximum;
	for (int i = 0; i < TFXModAttribute::MAX_MOD_MAPPERS; ++i)
		V.m_ModMapper[i].Serialize(aArchive);
	return aArchive;
}




// TFXModVectorAttribute::Result
void TFXModVectorAttribute::Result(TVector& vVector) // STUB: SHH 0x110211e0 // The inlined attribute Result uses different temporary slots.
{
	vVector.x = x.Result();
	vVector.y = y.Result();
	vVector.z = z.Result();
}
// TFXModVectorAttribute::Serialize
void TFXModVectorAttribute::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x110212c0
{
	aArchive << x;
	aArchive << y;
	aArchive << z;
}

TArchive& operator<<(TArchive& aArchive, TFXModVectorAttribute& V) // FUNCTION: SHH 0x11021310
{
	aArchive << V.x;
	aArchive << V.y;
	aArchive << V.z;

	return aArchive;
}
// TFXModRGBAttribute::Result
void TFXModRGBAttribute::Result(TRGB& aColor) // STUB: SHH 0x11021350 // The inlined attribute Result uses different temporary slots.
{
	aColor.r = r.Result();
	aColor.g = g.Result();
	aColor.b = b.Result();
}
// TFXModRGBAttribute::Result
void TFXModRGBAttribute::Result(TRGBA& aColor) // STUB: SHH 0x11021430 // The inlined attribute Result uses different temporary slots.
{
	aColor.r = r.Result();
	aColor.g = g.Result();
	aColor.b = b.Result();
}
// TFXModRGBAttribute::Serialize
void TFXModRGBAttribute::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11021520
{
	aArchive << r;
	aArchive << g;
	aArchive << b;
}

TArchive& operator<<(TArchive& aArchive, TFXModRGBAttribute& V) // FUNCTION: SHH 0x11021570
{
	aArchive << V.r;
	aArchive << V.g;
	aArchive << V.b;

	return aArchive;
}
// TFXModRGBAAttribute::AddModulator
void TFXModRGBAAttribute::AddModulator(unsigned char nModIndex, unsigned char nBlendMode) // FUNCTION: SHH 0x110215b0
{
	r.AddModMapper(nModIndex, nBlendMode, 1.0f);
	g.AddModMapper(nModIndex, nBlendMode, 1.0f);
	b.AddModMapper(nModIndex, nBlendMode, 1.0f);
	a.AddModMapper(nModIndex, nBlendMode, 1.0f);
}
// TFXModRGBAAttribute::Result
void TFXModRGBAAttribute::Result(TRGBA& aColor) // STUB: SHH 0x11021620 // The inlined attribute Result uses different temporary slots.
{
	aColor.r = r.Result();
	aColor.g = g.Result();
	aColor.b = b.Result();
	aColor.a = a.Result();
}
// TFXModRGBAAttribute::Serialize
void TFXModRGBAAttribute::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11021750
{
	aArchive << r;
	aArchive << g;
	aArchive << b;
	aArchive << a;
}

TArchive& operator<<(TArchive& aArchive, TFXModRGBAAttribute& V) // FUNCTION: SHH 0x110217b0
{
	aArchive << V.r;
	aArchive << V.g;
	aArchive << V.b;
	aArchive << V.a;
	return aArchive;
}

// TFXModTexUVAttribute::Result
void TFXModTexUVAttribute::Result(TVector2& vVector) // STUB: SHH 0x11021810 // The inlined attribute Result uses different temporary slots.
{
	vVector.x = u.Result();
	vVector.y = v.Result();
}
// TFXModTexUVAttribute::Serialize
void TFXModTexUVAttribute::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x110218b0
{
	aArchive << u;
	aArchive << v;
}

TArchive& operator<<(TArchive& aArchive, TFXModTexUVAttribute& V) // FUNCTION: SHH 0x110218e0
{
	aArchive << V.u;
	aArchive << V.v;

	return aArchive;
}

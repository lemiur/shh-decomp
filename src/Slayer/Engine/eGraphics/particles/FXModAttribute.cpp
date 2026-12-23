// FXModAttribute.cpp -- modulators for particle attributes

#include "FXModAttribute.h"
#include "FXModulatorManager.h"
#include "StdArchive.h"
#include "StdMathVector.h"
#include "StdColor.h"
#include "StdAssert.h"
#include "StdString.h"
#include "TModulator.h"

float TFXModMapper::sm_fAge;
float TFXModMapper::sm_fNormalizedAge = 0.0f;

// Reads or writes the modulator by name, with its blend mode and timing. In files older than 0x90010 the time
// is converted from 1 ms to 10 ms units, which also clears the loop mode.
void TFXModMapper::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11020260
{
	unsigned int nVersion;
	int len;
	if (aArchive.IsReading())
	{
		char szModName[256];
		aArchive << len;
		ASSERTMSG(len < 256, TString("Corrupt FX file %s, 'modname' is %d bytes in length", aArchive.GetName(), len));
		aArchive.Serialize(szModName, len);
		szModName[len] = 0;
		aArchive << m_bBlendMode;
		aArchive << m_aBehavior.GetBehavior();
		m_aBehavior.FixLeftover();
		if (m_bBlendMode & 8)
		{
			aArchive << nVersion;
		}
		else
		{
			nVersion = 0;
		}
		if (nVersion < 0x90010)
		{
			unsigned short nTime = m_aBehavior.GetTimeMS() / 10;
			m_aBehavior.SetTime(nTime);
		}
		if (szModName[0])
		{
			m_bModIndex = static_cast<unsigned char>(TFXModulatorManager::GetModulatorIndex(szModName));
		}
		else
		{
			m_bModIndex = 0;
		}
	}
	else
	{
		m_bBlendMode |= 8;
		nVersion = Version_GetTech();
		TString strName(TFXModulatorManager::GetModulatorName(m_bModIndex));
		aArchive << strName;
		aArchive << m_bBlendMode;
		aArchive << m_aBehavior.GetBehavior();
		aArchive << nVersion;
	}
}





// Turns the effect's age into the 0 to 1 input for a modulator. A modulator with its own duration, in
// hundredths of a second, uses that instead of the effect's lifetime. The input then stops at 1, loops, or runs
// back and forth, depending on the mode.
inline float ProcessBehavior(float fNormalizedTime, const TFXModBehavior& aBehavior) // FUNCTION: SHH 0x11021ec0
{
	int nModTime = aBehavior.GetTimeMS();

	if (nModTime > 0)
	{

		float fModLifetime = static_cast<float>(nModTime) * 0.01f;
		fNormalizedTime = TFXModMapper::GetModAge() / fModLifetime;
	}

	switch (aBehavior.GetEnabled())
	{
	case 0:
		if (fNormalizedTime >= 1.0f)
		{
			fNormalizedTime = 1.0f;
		}

		ASSERTMSG((fNormalizedTime >= 0.0f) && (fNormalizedTime <= 1.0f), TString("ProcessBehavior[Continue] - 0 <= %1.3f <= 1 is untrue!", fNormalizedTime));
		break;

	case 0x2000:
		fNormalizedTime -= static_cast<float>(static_cast<int>(fNormalizedTime));

		ASSERTMSG((fNormalizedTime >= 0.0f) && (fNormalizedTime <= 1.0f), TString("ProcessBehavior[Loop] - 0 <= %1.3f <= 1 is untrue!", fNormalizedTime));
		break;

	case 0x4000:
		{
			int nTrunced = static_cast<int>(fNormalizedTime);
			fNormalizedTime -= static_cast<float>(nTrunced);

			if (nTrunced & 1)
			{
				fNormalizedTime = 1.0f - fNormalizedTime;
			}

			ASSERTMSG((fNormalizedTime >= 0.0f) && (fNormalizedTime <= 1.0f), TString("ProcessBehavior[PingPong] - 0 <= %1.3f <= 1 is untrue!", fNormalizedTime));
		}

	}


	return fNormalizedTime;
}
// Blends the first nCount modulators into 1.0 by add, multiply or subtract, then scales to the min-max range.
float TFXModAttribute::ComputeResult(int nCount) const // FUNCTION: SHH 0x11020580
{
	float fNormalizedTime = TFXModMapper::GetModNormalizedAge();
	float fResult = 1.0f;
	const TFXModMapper* pMap;
	TModulator* pMod;
	float fModResult;



	switch (nCount)
	{
	case 1:
		{

			pMap = &m_ModMapper[0];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}
		}
		break;
	case 2:
		{


			pMap = &m_ModMapper[0];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}


			pMap = &m_ModMapper[1];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}
		}
		break;
	case 3:
		{


			pMap = &m_ModMapper[0];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}


			pMap = &m_ModMapper[1];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}


			pMap = &m_ModMapper[2];
			pMod = TFXModulatorManager::GetModulatorByIndex(pMap->m_bModIndex);

			ASSERTMSG(pMod, TString("TModAttribute::Result Modulator %d does not exist!", pMap->m_bModIndex));

			fModResult = pMod->GetValue(ProcessBehavior(fNormalizedTime, pMap->m_aBehavior));

			switch (pMap->m_bBlendMode & MOD_MAP_BLEND_MASK)
			{
			case 1:
				fResult += fModResult;
				break;
			case 2:
				fResult *= fModResult;
				break;
			case 4:
				fResult -= fModResult;
				break;
			}
		}
		break;
	}


	fResult = m_fMinimum + (m_fMaximum - m_fMinimum) * fResult;

	return fResult;
}











































































































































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



// Reads or writes the range and all three modulator slots. Unlike Serialize, it does not store the slot count.
TArchive& operator<<(TArchive& aArchive, TFXModAttribute& V) // FUNCTION: SHH 0x11021170
{
	aArchive << V.m_fMinimum;
	aArchive << V.m_fMaximum;
	for (int i = 0; i < TFXModAttribute::MAX_MOD_MAPPERS; ++i)
		V.m_ModMapper[i].Serialize(aArchive);
	return aArchive;
}




// TFXModVectorAttribute::Result
void TFXModVectorAttribute::Result(TVector& vVector) // FUNCTION: SHH 0x110211e0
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
// Reads or writes the x, y and z attributes in that order.
TArchive& operator<<(TArchive& aArchive, TFXModVectorAttribute& V) // FUNCTION: SHH 0x11021310
{
	aArchive << V.x;
	aArchive << V.y;
	aArchive << V.z;

	return aArchive;
}
// TFXModRGBAttribute::Result
void TFXModRGBAttribute::Result(TRGB& aColor) // FUNCTION: SHH 0x11021350
{
	aColor.r = r.Result();
	aColor.g = g.Result();
	aColor.b = b.Result();
}
// TFXModRGBAttribute::Result
void TFXModRGBAttribute::Result(TRGBA& aColor) // FUNCTION: SHH 0x11021430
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
// Reads or writes the red, green and blue attributes in that order.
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
void TFXModRGBAAttribute::Result(TRGBA& aColor) // FUNCTION: SHH 0x11021620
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
// Reads or writes the attributes in the order red, green, blue, alpha.
TArchive& operator<<(TArchive& aArchive, TFXModRGBAAttribute& V) // FUNCTION: SHH 0x110217b0
{
	aArchive << V.r;
	aArchive << V.g;
	aArchive << V.b;
	aArchive << V.a;
	return aArchive;
}

// TFXModTexUVAttribute::Result
void TFXModTexUVAttribute::Result(TVector2& vVector) // FUNCTION: SHH 0x11021810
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
// Reads or writes the U and V attributes in that order.
TArchive& operator<<(TArchive& aArchive, TFXModTexUVAttribute& V) // FUNCTION: SHH 0x110218e0
{
	aArchive << V.u;
	aArchive << V.v;

	return aArchive;
}

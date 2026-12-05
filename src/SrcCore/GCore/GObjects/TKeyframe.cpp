#include "TKeyframe.h"
#include "StdDynArray.hpp"

















TKeyframe::TKeyframe() // FUNCTION: SHH 0x103288f0
{
	m_nInterpolationType = typeLinear;
	m_bLoop = false;
	m_fTotalTime = 0.0f;
	m_vPivot.Zero();
	m_timeScale = 1.0f;
	m_isPlaying = true;
	m_refKeyTo = -1;
	m_refKeyFrom = -1;
	m_initialMatrix.Identity();
	m_aPosSpline.Loop(m_bLoop);
	InitKeyframeAnimation();
}



void TKeyframe::InitKeyframeAnimation() // FUNCTION: SHH 0x10328a50
{
	SetKeyframeTime(0.0f);
	m_nLastKeyIndex = -1;
}

void TKeyframe::SetInterpolationType(unsigned int nInterpolationType) // FUNCTION: SHH 0x10328a80 // Verify the key traversal and reset call.
{
	if (m_nInterpolationType != nInterpolationType)
	{
		m_nInterpolationType = nInterpolationType;
		for (int nIndex = 0, nKeyCount = m_aKeyDataList.Length(); nIndex < nKeyCount; ++nIndex)
		{
			m_aKeyDataList[nIndex].m_nData = 0;
		}
		ResetData();
	}
}



void TKeyframe::SetLoop(bool bLoop) // FUNCTION: SHH 0x10328b00
{
	if (m_bLoop != bLoop)
	{
		m_bLoop = bLoop;
		ResetData();
	}
}

void TKeyframe::ResetData() // FUNCTION: SHH 0x10328b40 // Verify spline reset and key traversal.
{
	m_aPosSpline.RemoveAll();
	m_aPosSpline.Loop(m_bLoop);
	if (m_nInterpolationType == typeSpline)
	{
		for (int nIndex = 0, nKeyCount = m_aKeyDataList.Length(); nIndex < nKeyCount; ++nIndex)
		{
			AddToSpline(m_aKeyDataList[nIndex]);
		}
	}
}


void TKeyframe::InsertKey(const TKeyData& aKeyData) // FUNCTION: SHH 0x10328be0
{	int nLength = m_aKeyDataList.Length();

	if (nLength && aKeyData.m_fTime <= m_aKeyDataList[nLength - 1].m_fTime)
	{
		int nIndex = MMax(0, GetCurrentKeyIndex(aKeyData.m_fTime));

		TKeyData& key = m_aKeyDataList[nIndex];

		if (aKeyData.m_fTime == key.m_fTime)
		{
			key = aKeyData;
		}
		else if (aKeyData.m_fTime > key.m_fTime)
		{
			++nIndex;
			m_aKeyDataList.InsertAtIndex(nIndex, aKeyData);
		}
		else
		{
			m_aKeyDataList.InsertAtIndex(nIndex, aKeyData);
		}

		if (m_nInterpolationType == typeSpline)
		{
			AddToSpline(aKeyData);
		}
	}
	else
	{
		m_aKeyDataList.Add(aKeyData);
	}
}


void TKeyframe::AddToSpline(const TKeyData& aKeyData) // FUNCTION: SHH 0x10328d30
{
	TKBParameters aParameters;
	aParameters.tension = aKeyData.GetTension();
	aParameters.continuity = aKeyData.GetContinuity();
	aParameters.bias = aKeyData.GetBias();
	m_aPosSpline.InsertKeyframe(aKeyData.m_fTime, aKeyData.m_vPosition, &aParameters, false, 0);
}



void TKeyframe::RemoveKey(float fTime) // FUNCTION: SHH 0x10328e30 // Verify spline removal and the first equal-time key.
{
	m_aPosSpline.RemoveKeyframe(fTime);

	for (int nIndex = 0, nKeyCount = m_aKeyDataList.Length(); nIndex < nKeyCount; ++nIndex)
	{
		if (m_aKeyDataList[nIndex].m_fTime == fTime)
		{
			m_aKeyDataList.Remove(nIndex);
			break;
		}
	}
}

bool TKeyframe::GetDeltas(int nIndex, TVector& vDeltaPosition, TVector& vDeltaAngle) // FUNCTION: SHH 0x10328ec0 // Verify the key reference locals and delta expression order.
{	bool bResult = false;

	if (nIndex >= 0 && nIndex + 1 < m_aKeyDataList.Length())
	{
		const TKeyData& aCurrent = m_aKeyDataList[nIndex];
		const TKeyData& aNext = m_aKeyDataList[nIndex + 1];
		vDeltaAngle = aNext.m_vAngle - aCurrent.m_vAngle;
		vDeltaPosition = aNext.m_vPosition - aCurrent.m_vPosition;


		bResult = true;
	}

	return bResult;
}


void TKeyframe::GetKeyframeData(TKeyData& aKeyData, float fTime) // FUNCTION: SHH 0x10328fa0
{	int nIndex = GetCurrentKeyIndex(fTime);

	m_refKeyFrom = m_refKeyTo;
	m_refKeyTo = nIndex;

	if (nIndex >= 0)
	{
		aKeyData = m_aKeyDataList[nIndex];
	}
	else
	{
		aKeyData.Init();
	}

	if (aKeyData.m_fTime != m_fTime)
	{
		aKeyData.m_nTriggerID = -1;
	}

	if (aKeyData.m_fTime != fTime)
	{
		int nNextIndex = nIndex + 1;

		if (nNextIndex < m_aKeyDataList.Length())
		{
			TVector vDeltaPosition;
			TVector vDeltaAngle;

			if (GetDeltas(nIndex, vDeltaPosition, vDeltaAngle))
			{
				const TKeyData& aNextKeyData = m_aKeyDataList[nNextIndex];
				float fRatio = (fTime - aKeyData.m_fTime) / (aNextKeyData.m_fTime - aKeyData.m_fTime);

				aKeyData.m_vPosition += vDeltaPosition * fRatio;
				aKeyData.m_vAngle += vDeltaAngle * fRatio;
			}
			if (m_nInterpolationType == typeSpline)
			{
				m_aPosSpline.Interpolate(fTime, aKeyData.m_vPosition, false);
			}
		}

		aKeyData.m_fTime = fTime;
	}
}


void TKeyframe::GetKeyframeAnimation(TMatrix4& aMatrix, float fTimeDelta) // FUNCTION: SHH 0x10329190 // Verify the playback branches and loop-boundary rounding.
{	if (m_isPlaying && fTimeDelta != 0.0f && m_timeScale != 0.0f)
	{
		fTimeDelta *= m_timeScale;
		m_fTime += fTimeDelta;

		if (fTimeDelta > 0.0f)
		{
			if (m_fTime >= m_fTotalTime)
			{
				if (m_bLoop)
				{
					if (m_fTotalTime == 0.0f)
					{
						m_fTime = 0.0f;
					}
					else
					{
						while (m_fTime > m_fTotalTime)
						{
							m_fTime -= m_fTotalTime;
						}
					}
				}
				else
				{
					m_fTime = m_fTotalTime - 0.00025f;
				}
			}
		}
		else if (fTimeDelta < 0.0f && m_fTime < 0.0f)
		{
			if (m_bLoop)
			{
				while (m_fTime < 0.0f) { m_fTime += m_fTotalTime; }
				if (m_fTime == m_fTotalTime) { m_fTime -= 0.00025f; }
			}
			else
			{
				m_fTime = 0.0f;
			}
		}
	}
	TKeyData aKeyData;
	GetKeyframeData(aKeyData, m_fTime); GetKeyframeAnimation(aMatrix, aKeyData);
}


void TKeyframe::GetKeyframeAnimation(TMatrix4& aMatrix, TKeyData& aKeyData) // FUNCTION: SHH 0x10329440
{	ApplyTranslation(aMatrix, -m_vPivot);
	ApplyRotation(aMatrix, aKeyData.m_vAngle);
	ApplyTranslation(aMatrix, m_vPivot + aKeyData.m_vPosition);
}



void TKeyframe::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10329510
{
	aArchive << m_fTotalTime;
	aArchive << m_bLoop;
	if (aArchive.version > 0x2003a)
		aArchive << m_nInterpolationType;
	if (aArchive.version > 0x20029)
		aArchive << m_vPivot;
	aArchive << m_aKeyDataList;

	if (aArchive.IsReading())
		ResetData();
}










void TKeyframe::ApplyTranslation(TMatrix4& aMatrix, const TVector& vPoint) // FUNCTION: SHH 0x103295d0 // Verify the matrix translation and multiplication helper.
{
	TMatrix4 aMatrixTranslation(true);
	aMatrixTranslation.SetTranslation(vPoint);
	aMatrix *= aMatrixTranslation;
}


void TKeyframe::ApplyRotation(TMatrix4& aMatrix, const TVector& vAngle) // FUNCTION: SHH 0x10329650 // Verify the three axis temporaries.
{	ApplyRotation(aMatrix, TVector(1.0f, 0.0f, 0.0f), vAngle.x);
	ApplyRotation(aMatrix, TVector(0.0f, 1.0f, 0.0f), vAngle.y);
	ApplyRotation(aMatrix, TVector(0.0f, 0.0f, 1.0f), vAngle.z);
}


void TKeyframe::ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fDegrees) // FUNCTION: SHH 0x10329740
{	float fRadians = fDegrees * 3.14159265358979323846f / 180.0f;
	float fSin = MSin(fRadians);
	float fCos = MCos(fRadians);

	TMatrix4 aMatrixRotation(true);

	aMatrixRotation.rx.x = vAxis.x * vAxis.x * (1.0 - fCos) + fCos;
	aMatrixRotation.rx.y = vAxis.x * vAxis.y * (1.0 - fCos) - vAxis.z * fSin;
	aMatrixRotation.rx.z = vAxis.x * vAxis.z * (1.0 - fCos) + vAxis.y * fSin;

	aMatrixRotation.ry.x = vAxis.x * vAxis.y * (1.0 - fCos) + vAxis.z * fSin;
	aMatrixRotation.ry.y = vAxis.y * vAxis.y * (1.0 - fCos) + fCos;
	aMatrixRotation.ry.z = vAxis.y * vAxis.z * (1.0 - fCos) - vAxis.x * fSin;

	aMatrixRotation.rz.x = vAxis.x * vAxis.z * (1.0 - fCos) - vAxis.y * fSin;
	aMatrixRotation.rz.y = vAxis.y * vAxis.z * (1.0 - fCos) + vAxis.x * fSin;
	aMatrixRotation.rz.z = vAxis.z * vAxis.z * (1.0 - fCos) + fCos;

	aMatrix *= aMatrixRotation;
}


int TKeyframe::GetNextKeyIndex(float fTime) // FUNCTION: SHH 0x10329aa0 // Verify the end-of-list clamp and time comparison.
{
	int nIndex = -1;
	if (m_aKeyDataList.Length())
	{
		nIndex = GetCurrentKeyIndex(fTime);
		if (nIndex == -1 || m_aKeyDataList[nIndex].m_fTime <= fTime)
		{
			++nIndex;
		}
	}

	return MMin(nIndex, m_aKeyDataList.Length() - 1);
}



int TKeyframe::GetCurrentKeyIndex(float fTime) // FUNCTION: SHH 0x10329b50
{
	if (m_aKeyDataList.Length())
	{
		int nIndex = m_nLastKeyIndex;
		int nKeyCount = m_aKeyDataList.Length();
		if (nIndex >= nKeyCount || (nIndex >= 0 && m_aKeyDataList[nIndex].m_fTime > fTime))
		{
			nIndex = -1;
		}

		for (++nIndex; nIndex < nKeyCount; ++nIndex)
		{
			if (m_aKeyDataList[nIndex].m_fTime > fTime)
			{
				break;
			}
		}

		m_nLastKeyIndex = nIndex - 1;
	}
	else
	{
		m_nLastKeyIndex = -1;
	}
	return m_nLastKeyIndex;
}



int TKeyframe::GetPrevKeyIndex(float fTime) // FUNCTION: SHH 0x10329c40
{
	int nIndex = -1;
	if (m_aKeyDataList.Length())
	{
		nIndex = GetCurrentKeyIndex(fTime);
		if (nIndex != -1 && m_aKeyDataList[nIndex].m_fTime >= fTime)
		{
			--nIndex;
		}
	}

	return nIndex;
}


void TKeyframe::SetTotalTime(float fTime, bool bCrop) // FUNCTION: SHH 0x10329cc0
{
	if (bCrop)
	{
		for (int i = m_aKeyDataList.Length() - 1; i >= 0; --i)
		{
			if (m_aKeyDataList[i].m_fTime > fTime)
			{
				m_aKeyDataList.Remove(i);
			}
		}
		m_fTime = MathMin(m_fTime, fTime);
	}
	else
	{
		float fScale = fTime / m_fTotalTime;
		for (int i = 0, n = m_aKeyDataList.Length(); i < n; ++i)
		{
			m_aKeyDataList[i].m_fTime *= fScale;
		}
		m_fTime *= fScale;
	}
	m_fTotalTime = fTime;
}

void TKeyframe::Normalize() // FUNCTION: SHH 0x10329e40
{
	int nCount = m_aKeyDataList.Length();
	if (nCount)
	{
		float fTotalDist = 0.0f;
		TVector vPrev = m_aKeyDataList[0].m_vPosition;
		for (int i = 1; i < nCount; ++i)
		{
			fTotalDist += (m_aKeyDataList[i].m_vPosition - vPrev).Length();
			vPrev = m_aKeyDataList[i].m_vPosition;
		}

		float fScale = m_fTotalTime / fTotalDist;
		float fDist = 0.0f;
		vPrev = m_aKeyDataList[0].m_vPosition;
		for (int i = 0; i < nCount; ++i)
		{
			fDist += (m_aKeyDataList[i].m_vPosition - vPrev).Length();
			m_aKeyDataList[i].m_fTime = fDist * fScale;
			vPrev = m_aKeyDataList[i].m_vPosition;
		}
	}
	ResetData();
}







bool TKeyframe::IsDonePlaying() // FUNCTION: SHH 0x1032a0b0 // Verify the playback directions and end-time tolerance.
{
	if (!m_isPlaying)
		return true;
	if (m_bLoop)
		return false;
	if (m_timeScale > 0.0f)
		return m_fTime >= m_fTotalTime - 0.0005f ? 1 : 0;
	return m_fTime == 0.0f ? 1 : 0;
}

void TKeyframe::ResetToBeginning() // FUNCTION: SHH 0x1032a160
{
	m_fTime = 0.0f;
	m_refKeyTo = 0;
	m_refKeyFrom = 0;
}

void TKeyframe::AdjustKey(float fTime, float fTimeAdjust, bool bAdjustFollowingKeys) // FUNCTION: SHH 0x1032a1a0
{
	if (bAdjustFollowingKeys)
	{
		for (int i = GetCurrentKeyIndex(fTime), n = GetKeyframeCount(); i < n; ++i)
		{
			m_aKeyDataList[i].m_fTime += fTimeAdjust;
		}
		m_fTotalTime += fTimeAdjust;
	}
	else
	{
		TKeyData aKeyData;
		GetKeyframeData(aKeyData, fTime);
		RemoveKey(fTime);
		aKeyData.m_fTime += fTimeAdjust;
		InsertKey(aKeyData);
	}

	m_fTime = fTime + fTimeAdjust;
	m_nLastKeyIndex = -1;
	ResetData();
}

// FUNCTION: SHH 0x1032aac0 ??_GTSpline@@UAEPAXI@Z
// FUNCTION: SHH 0x1032ac80 ??_GTKBPosSpline@@UAEPAXI@Z
// FUNCTION: SHH 0x1032bab0 ??$?6UTKeyData@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTKeyData@@@@@Z
// FUNCTION: SHH 0x1032c630 ??$WriteArrayHeader@UTKeyData@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTKeyData@@@@@Z

// FUNCTION: SHH 0x1032b120 ??0?$TArray@PAUT_Keyframe@@@@QAE@XZ
// FUNCTION: SHH 0x1032b1a0 ??1?$TArray@PAUT_Keyframe@@@@UAE@XZ
// FUNCTION: SHH 0x1032b290 ?OnHeapSwitch@?$TArray@PAUT_Keyframe@@@@UAEXXZ
// FUNCTION: SHH 0x1032b2d0 ?OnHeapReset@?$TArray@PAUT_Keyframe@@@@UAEXXZ
// FUNCTION: SHH 0x1032bcf0 ??_E?$TArray@PAUT_Keyframe@@@@UAEPAXI@Z

template TArray<T_Keyframe*>::TArray();
template TArray<T_Keyframe*>::~TArray();
template void TArray<T_Keyframe*>::OnHeapSwitch();
template void TArray<T_Keyframe*>::OnHeapReset();

// FUNCTION: SHH 0x1032b390 ??0?$TArray@UTKeyData@@@@QAE@XZ
template TArray<TKeyData>::TArray();
// FUNCTION: SHH 0x1032b410 ??1?$TArray@UTKeyData@@@@UAE@XZ
template TArray<TKeyData>::~TArray();
// FUNCTION: SHH 0x1032b520 ?OnHeapSwitch@?$TArray@UTKeyData@@@@UAEXXZ
template void TArray<TKeyData>::OnHeapSwitch();
// FUNCTION: SHH 0x1032b560 ?OnHeapReset@?$TArray@UTKeyData@@@@UAEXXZ
template void TArray<TKeyData>::OnHeapReset();
// FUNCTION: SHH 0x1032b640 ?Add@?$TArray@UTKeyData@@@@QAEHABUTKeyData@@@Z // Verify the shared template with this element type.
template int TArray<TKeyData>::Add(TKeyData const&);
// FUNCTION: SHH 0x1032b940 ?InsertAtIndex@?$TArray@UTKeyData@@@@QAEXHABUTKeyData@@@Z
template void TArray<TKeyData>::InsertAtIndex(int, TKeyData const&);
// FUNCTION: SHH 0x1032ba40 ?Remove@?$TArray@UTKeyData@@@@QAE_NH@Z
template bool TArray<TKeyData>::Remove(int);
// FUNCTION: SHH 0x1032bd30 ??_E?$TArray@UTKeyData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1032bd70 ?SetLength@?$TArray@UTKeyData@@@@QAEXHABUTKeyData@@@Z // Verify the shared template with this element type.
template void TArray<TKeyData>::SetLength(int, TKeyData const&);
// FUNCTION: SHH 0x1032bf00 ?At@?$TArray@UTKeyData@@@@QAEAAUTKeyData@@H@Z
template TKeyData& TArray<TKeyData>::At(int);
// FUNCTION: SHH 0x1032bff0 ?Insert@?$TArray@UTKeyData@@@@QAEPAUTKeyData@@PAU2@ABU2@@Z
template TKeyData* TArray<TKeyData>::Insert(TKeyData*, const TKeyData&);
// FUNCTION: SHH 0x1032c3c0 ?Erase@?$TArray@UTKeyData@@@@QAEXPAUTKeyData@@0@Z
template void TArray<TKeyData>::Erase(TKeyData*, TKeyData*);
// FUNCTION: SHH 0x1032c4d0 ?Expand@?$TArray@UTKeyData@@@@AAEXH@Z
template void TArray<TKeyData>::Expand(int);
// FUNCTION: SHH 0x1032c570 ?MoveToNewBuffer@?$TArray@UTKeyData@@@@AAEXXZ // Verify the shared template with this element type.
template void TArray<TKeyData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1032c6f0 ?SetAllocLength@?$TArray@UTKeyData@@@@QAEXH@Z // Verify the shared template with this element type.
template void TArray<TKeyData>::SetAllocLength(int);
// FUNCTION: SHH 0x1032c8d0 ?Allocate@?$TArray@UTKeyData@@@@CAPAUTKeyData@@H@Z
template TKeyData* TArray<TKeyData>::Allocate(int);
// FUNCTION: SHH 0x1032c920 ??$MoveBackwards@PAUTKeyData@@PAU1@@opt@@YAXPAUTKeyData@@00@Z
template void opt::MoveBackwards<TKeyData*, TKeyData*>(TKeyData*, TKeyData*, TKeyData*);
// FUNCTION: SHH 0x1032c980 ??$placement_new@UTKeyData@@U1@@@YAPAUTKeyData@@PAXABU0@@Z // Verify how the record's copy constructor expands.
template TKeyData* placement_new<TKeyData, TKeyData>(void*, const TKeyData&);

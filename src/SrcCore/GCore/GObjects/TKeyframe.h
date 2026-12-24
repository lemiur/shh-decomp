#ifndef TKEYFRAME_H
#define TKEYFRAME_H

#include "StdMathMatrix.h"
#include "StdMathSpline.h"
#include "StdString.h"
// One key of a TKeyframe: position, angles in degrees, time, trigger ID and spline shape.
struct TKeyData
{
	TVector m_vPosition;
	TVector m_vAngle;
	float m_fTime;
	int m_nTriggerID;
	union
	{
		unsigned int m_nData;
		struct { unsigned char m_bTension; unsigned char m_bContinuity; unsigned char m_bBias; } data;
	};

	TKeyData()
	{
		Init();
	}

	TKeyData(const TKeyData& aKeyData)
	{
		m_vPosition = aKeyData.m_vPosition;
		m_vAngle = aKeyData.m_vAngle;
		m_fTime = aKeyData.m_fTime;
		m_nTriggerID = aKeyData.m_nTriggerID;
		m_nData = aKeyData.m_nData;

	}
	// Resets the key to time 0 at the origin, without rotation, trigger ID or spline settings.
	void Init() // FUNCTION: SHH 0x1032ad60
	{
		m_vPosition.Zero();
		m_vAngle.Zero();
		m_fTime = 0.0f;
		m_nTriggerID = -1; m_nData = 0;
	}

	// Reads or writes the key. Archives up to version 0x20029 have an extra pivot per key, which is skipped.
	void Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1032bc00
	{ aArchive << m_vPosition;
		aArchive << m_vAngle;
		aArchive << m_fTime;

		if (aArchive.version <= 0x20029 && aArchive.IsReading())
		{
			TVector vPivot;
			aArchive << vPivot;
		}

		if (aArchive.version > 0x20039)
		{
			aArchive << m_nData;
		}







		if (aArchive.version > 0x2003a)
			aArchive << m_nTriggerID;
	}


	void SetTension(float);




	float GetTension() const
	{ return static_cast<float>(data.m_bTension) / 255.0;
	}


	void SetContinuity(float);




	float GetContinuity() const
	{ return static_cast<float>(data.m_bContinuity) / 255.0;
	}


	void SetBias(float);




	float GetBias() const
	{ return static_cast<float>(data.m_bBias) / 255.0;
	}
};


// Reads or writes one key.
inline TArchive& operator<<(TArchive& aArchive, TKeyData& aKeyData)
{
	aKeyData.Serialize(aArchive);
	return aArchive;
}























// A track of position and angle keys that can be played forwards, backwards or in a loop. Positions are
// interpolated linearly or with a spline, angles always linearly.
struct TKeyframe
{
	enum
	{
		typeLinear = 0,
		typeSpline = 1,
		typeCount = 2
	};

	TKeyframe();
	virtual void InitKeyframeAnimation();
	virtual void ResetData();
	virtual void SetInterpolationType(unsigned int nInterpolationType);
	virtual void SetLoop(bool bLoop);
	virtual void InsertKey(const TKeyData& aKeyData);

	// Adds a key at the playback position with the values the track has there.
	virtual void InsertKey() { TKeyData aKeyData; GetKeyframeData(aKeyData); InsertKey(aKeyData); } // FUNCTION: SHH 0x1032ad10 // Verify the inline virtual and its PC member layout.

	virtual void Normalize();
	virtual void AdjustKey(float fTime, float fTimeAdjust, bool bAdjustFollowingKeys);
	// Sets the playback position.
	virtual void SetKeyframeTime(float fTime) { m_fTime = fTime; } // FUNCTION: SHH 0x1032ae20 // Verify the inline virtual and its PC member layout.
	virtual float GetKeyframeTime() { return m_fTime; } // FUNCTION: SHH 0x1032ae50 // Verify the inline virtual and its PC member layout.
	virtual void SetTotalTime(float fTime, bool bCrop);
	// Returns the length of the track.
	virtual float GetTotalTime() { return m_fTotalTime; } // FUNCTION: SHH 0x1032ae70 // Verify the inline virtual and its PC member layout.

	virtual void RemoveKey(float fTime);
	virtual void RemoveKey() { RemoveKey(m_fTime); } // FUNCTION: SHH 0x1032ae90 // Verify the inline virtual and its PC member layout.
	// Returns how many keys the track has.
	virtual int GetKeyframeCount() { return m_aKeyDataList.Length(); } // FUNCTION: SHH 0x1032aec0 // Verify the inline virtual and its PC member layout.
	virtual float GetKeyframeDataTime(int nIndex) { return m_aKeyDataList.Length() ? m_aKeyDataList[MClamp(0, nIndex, m_aKeyDataList.Length() - 1)].m_fTime : 0.0f; } // FUNCTION: SHH 0x1032aef0
	virtual TKeyData* GetRefKeyframeData(int index) { return &m_aKeyDataList[index]; } // FUNCTION: SHH 0x1032afb0 // Verify the inline virtual and its PC member layout.

	virtual void GetKeyframeData(TKeyData& aKeyData, float fTime);
	virtual void GetKeyframeData(TKeyData& aKeyData, int nIndex) { GetKeyframeData(aKeyData, GetKeyframeDataTime(nIndex)); } // FUNCTION: SHH 0x1032afe0 // Verify the inline virtual and its PC member layout.
	virtual void GetKeyframeData(TKeyData& aKeyData) { GetKeyframeData(aKeyData, m_fTime); } // FUNCTION: SHH 0x1032b020 // Verify the inline virtual and its PC member layout.

	virtual void GetKeyframeAnimation(TMatrix4& aMatrix, float fTimeDelta);

	// Applies the pose at the playback position to the matrix without advancing.
	virtual void GetKeyframeAnimation(TMatrix4& aMatrix) { GetKeyframeAnimation(aMatrix, 0.0f); } // FUNCTION: SHH 0x1032b060 // Verify the inline virtual and its PC member layout.
	virtual void GetKeyframeAnimation(TMatrix4& aMatrix, TKeyData& aKeyData);

	virtual int GetNextKeyIndex(float fTime);
	virtual int GetNextKeyIndex() { return GetNextKeyIndex(m_fTime); } // FUNCTION: SHH 0x1032b090 // Verify the inline virtual and its PC member layout.

	virtual int GetCurrentKeyIndex(float fTime);
	virtual int GetCurrentKeyIndex() { return GetCurrentKeyIndex(m_fTime); } // FUNCTION: SHH 0x1032b0c0 // Verify the inline virtual and its PC member layout.

	virtual int GetPrevKeyIndex(float fTime);
	virtual int GetPrevKeyIndex() { return GetPrevKeyIndex(m_fTime); } // FUNCTION: SHH 0x1032b0f0 // Verify the inline virtual and its PC member layout.
	virtual bool IsDonePlaying();
	virtual void ResetToBeginning();
	virtual void Serialize(TArchive& aArchive);

	TString m_strName;
	TVector m_vPivot;
	int m_refKeyFrom;
	int m_refKeyTo;
	float m_timeScale;
	TMatrix4 m_initialMatrix;
	unsigned int m_nInterpolationType;
	bool m_bLoop;
	bool m_isPlaying;
protected:
	void AddToSpline(const TKeyData& aKeyData);
	bool GetDeltas(int nIndex, TVector& vDeltaPosition, TVector& vDeltaAngle);
	void ApplyTranslation(TMatrix4& aMatrix, const TVector& vPoint);
	void ApplyRotation(TMatrix4& aMatrix, const TVector& vAngle);
	void ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fDegrees);

	float m_fTotalTime;
	float m_fTime;
	int m_nLastKeyIndex;
	TArray<TKeyData> m_aKeyDataList;
	TKBPosSpline m_aPosSpline;
};
// An array of pointers to keyframe tracks.
// FUNCTION: SHH 0x10346040
// FUNCTION: SHH 0x10346060
struct TKeyframeList : public TArray<TKeyframe *>
{
};

#endif

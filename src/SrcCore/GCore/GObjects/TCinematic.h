#ifndef TCINEMATIC_H
#define TCINEMATIC_H

#include "TCine_Events.h"
#include "StdList.h"
#include "StdMathSpline.h"
#include <float.h>

struct IObject;
struct TCine_Interp;
struct TCine_Position;

struct TElapseZone
{
	float m_fBeginTime;
	float m_fEndTime;
};

struct TCineElapse
{
	TCineEventData* m_pEventData;
	TElapseZone m_aElapseZone;
	bool m_bJog;
};
struct TCineList : public TDList<TCine_Event *>
{
	typedef TDList<TCine_Event *> TBase;
	typedef TBase::iterator TEventIterator;
	TCineList() { m_iLastAccess = End(); }
	TCineList(const TCineList&);
	virtual ~TCineList();
	virtual void InitInLevel();
	virtual void RemoveAllEvents();
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType);
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType);
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType);
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType);
	virtual void SerializeEvent(TCine_Event* pEvent);
	virtual void AddEvent(TCine_Event* pEvent);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent, bool bDelete);
	virtual void EnableLooping(bool bEnable) {}
	virtual int GetEventCount() { return Length(); }
	float GetFirstEventTime() const;
	float GetLastEventTime() const;
	virtual float GetNextEventTime(float fTime);
	virtual float GetPrevEventTime(float fTime);
	virtual float GetEventTimeFromIndex(unsigned int index);
	virtual bool UpdateEventList(TArray<TCine_Event *>& aEventList, float fTime);
	virtual bool Elapse(TCineElapse& aCineElapse) { return false; }
	virtual void PausedTick() {}
	virtual bool IsValidType(int nType) { return false; }
	virtual const char* GetName() { return ""; }
	virtual TDList<TCine_Event *>::iterator FindEvent(TCine_Event* pEvent);
	virtual TDList<TCine_Event *>::iterator GetFirstEvent(float fTime);
	virtual TDList<TCine_Event *>::iterator GetLastEvent(float fTime);
	virtual TDList<TCine_Event *>::iterator GetFirstEventOfType(float fTime, int nType);
	virtual TDList<TCine_Event *>::iterator GetLastEventOfType(float fTime, int nType);
	TDList<TCine_Event *>::iterator m_iLastAccess;
};

struct TCineInstantEventList : public TCineList
{
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual bool IsValidType(int nType) { return nType >= 20000 && nType <= 20009; }
	virtual const char* GetName() { return "Events"; }
};

struct TCineScrollingTextureDiffusePositionList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30001; }
	virtual const char* GetName() { return "ScrollingTextureDiffusePosition"; }
};

struct TCineScrollingTextureDiffuseRotationList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30002; }
	virtual const char* GetName() { return "ScrollingTextureDiffuseRotation"; }
};

struct TCineScrollingTextureDiffuseScaleList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30003; }
	virtual const char* GetName() { return "ScrollingTextureDiffuseScale"; }
};

struct TCineScrollingTextureSpecularPositionList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30004; }
	virtual const char* GetName() { return "ScrollingTextureSpecularPosition"; }
};

struct TCineScrollingTextureSpecularRotationList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30005; }
	virtual const char* GetName() { return "ScrollingTextureSpecularRotation"; }
};

struct TCineScrollingTextureSpecularScaleList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30006; }
	virtual const char* GetName() { return "ScrollingTextureSpecularScale"; }
};

struct TCineScrollingTextureNormalPositionList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30007; }
	virtual const char* GetName() { return "ScrollingTextureNormalPosition"; }
};

struct TCineScrollingTextureNormalRotationList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30008; }
	virtual const char* GetName() { return "ScrollingTextureNormalRotation"; }
};

struct TCineScrollingTextureNormalScaleList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30009; }
	virtual const char* GetName() { return "ScrollingTextureNormalScale"; }
};

struct TCineScrollingTextureAlphaPositionList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30010; }
	virtual const char* GetName() { return "ScrollingTextureAlphaPosition"; }
};

struct TCineScrollingTextureAlphaRotationList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30011; }
	virtual const char* GetName() { return "ScrollingTextureAlphaRotation"; }
};

struct TCineScrollingTextureAlphaScaleList : public TCineList
{
	virtual bool IsValidType(int nType) { return nType == 30012; }
	virtual const char* GetName() { return "ScrollingTextureAlphaScale"; }
};

struct TCinePhaseEventList : public TCineInstantEventList
{
	virtual bool IsValidType(int nType) { return nType >= 10000 && nType <= 10002; }
};

struct TCineInterpolatedEventList : public TCineList
{
	struct TEventInterp
	{
		TCine_Interp* m_pInterpPrev;
		TCine_Interp* m_pInterpNext;
		float m_fPercentage;
	};
	virtual void AddEvent(TCine_Event* pEvent);
	virtual bool IsValidType(int nType) { return nType >= 1000 && nType <= 1010; }
protected:
	virtual bool GetInterpolation(float fTime, TCineInterpolatedEventList::TEventInterp& aEventInterp);
};

struct TCinePositionList : public TCineInterpolatedEventList
{
	TCinePositionList() : m_canSkip(false), m_bSplineResetEnabled(true) { m_aSpline.Loop(true); }
	virtual void InitInLevel();
	virtual void AddEvent(TCine_Event* pEvent);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent, bool bDelete);
	virtual void Transform(TMatrix4x4& tm);
	bool CanSkip() const { return m_canSkip; }
	static bool IsValidPositionType(int nType) { return nType == 1001; }
	virtual bool IsValidType(int nType) { return IsValidPositionType(nType); }
	virtual const char* GetName() { return "Position"; }
	TVector GetVelocity(float Time);
	TVector GetAcceleration(float Time);
	float GetArcLength(float Time);
	virtual TVector GetPosition(float fTime);
	virtual float GetDistance(float fPrevTime, float fNextTime, int nSteps);
	virtual void GetSurroundingEvents(float fTime, TCine_Position*& pPrev, TCine_Position*& pNext);
	float GetTimeFromClosestPosition(const TVector& pos);
	float GetTimeFromClosestPosition(const TVector& pos, float SearchPasses);
	virtual void EnableLooping(bool bEnable);
	void EnableSplineReset(bool bEnable);
	void ResetSpline();
	const TKBPosSpline& GetSpline() const;
protected:
	virtual void InsertKeyframe(TCine_Position* pPosition, float fTime);
	TKBPosSpline m_aSpline;
	bool m_canSkip;
	bool m_bSplineResetEnabled;
};

struct TCineOrientationList : public TCineInterpolatedEventList
{
	TCineOrientationList() {}
	virtual bool IsValidType(int nType) { return nType == 1002 || nType == 1005; }
	virtual const char* GetName() { return "Rotation"; }
	virtual TVector GetRotation(float fTime);
};

struct TCineLocalRotationList : public TCineInterpolatedEventList
{
	TCineLocalRotationList() {}
	virtual bool IsValidType(int nType) { return nType == 1009; }
	virtual const char* GetName() { return "Local Rotation"; }
	virtual TVector GetRotation(float fTime);
};

struct TCineScaleList : public TCineInterpolatedEventList
{
	TCineScaleList() {}
	virtual bool IsValidType(int nType) { return nType == 1008; }
	virtual const char* GetName() { return "Scale"; }
	virtual TVector GetScale(float fTime);
};

struct TCineFOVList : public TCineInterpolatedEventList
{
	TCineFOVList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual bool IsValidType(int nType) { return nType == 1003; }
	virtual const char* GetName() { return "FOV"; }
	virtual float GetFOV(float fTime);
};

struct TCineTimeScaleList : public TCineInterpolatedEventList
{
	TCineTimeScaleList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual bool IsValidType(int nType) { return nType == 1006; }
	virtual const char* GetName() { return "TimeScale"; }
	virtual float GetTimeScale(float fTime);
};

struct TCineAlphaList : public TCineInterpolatedEventList
{
	TCineAlphaList() {}
	virtual bool IsValidType(int nType) { return nType == 1007; }
	virtual const char* GetName() { return "Alpha"; }
	virtual float GetAlpha(float fTime);
};

struct TCineFadeList : public TCineInterpolatedEventList
{
	TCineFadeList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual void PausedTick();
	virtual bool IsValidType(int nType) { return nType == 1004; }
	virtual const char* GetName() { return "Fade"; }
	virtual TRGBA GetFade(float fTime);
};

struct TCineAnimationTriggerList : public TCinePhaseEventList
{
	TCineAnimationTriggerList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual bool IsValidType(int nType) { return nType == 10001; }
	virtual const char* GetName() { return "AnimationTrigger"; }
};

struct TCinematic : public TRefLinkBase
{
	enum EEventOrder
	{
		eventPrev = 0,
		eventCurrent = 1,
		eventNext = 2,
	};
	struct iterator : public TArray<TCine_Event *>
	{
		TCinematic* pCinematic;
		float fTime;
		iterator();
		iterator(TCinematic* _pCinematic, float _fTime) : pCinematic(_pCinematic), fTime(_fTime) { UpdateEventList(); }
		iterator(const TCinematic::iterator& iIterator)
			: TArray<TCine_Event*>(iIterator), pCinematic(iIterator.pCinematic), fTime(iIterator.fTime)
		{}
		TCinematic::iterator operator++()
		{
			fTime = pCinematic->GetNextEventTime(fTime);
			UpdateEventList();
			return *this;
		}
		TCinematic::iterator operator--();
		void UpdateEventList()
		{
			if (!pCinematic->UpdateEventList(*this, fTime))
				fTime = FLT_MAX;
		}
		int operator==(TCinematic::iterator aIterator) const { return (fTime == aIterator.fTime && pCinematic == aIterator.pCinematic); }
		int operator!=(TCinematic::iterator aIterator) const { return (fTime != aIterator.fTime || pCinematic != aIterator.pCinematic); }
	};
	TCinematic();
	TCinematic(const TCinematic& aCinematic);
	virtual ~TCinematic();
	virtual void InitInLevel();
	virtual TCinematic& operator=(const TCinematic& aCinematic);
	virtual void Copy(const TCinematic& aCinematic);
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType);
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType);
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType);
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType);
	virtual void SetName(const char* pszName) { m_strName = pszName; }
	virtual const char* GetName() { return *m_strName; }
	IObject* GetOwner() { return m_pCineEventData->m_pObject; }
	virtual int GetEventCount();
	virtual int GetSingleEventCount();
	virtual int GetEventLevel(TCine_Event* pEvent);
	virtual TCine_Event* GetSimilarEvent(TCine_Event* pEvent, TCinematic::EEventOrder eOrder);
	void CacheFirstLastEventTimes();
	float GetFirstEventTime() const { return m_firstEventTime; }
	float GetLastEventTime() const;
	virtual float FindFirstEventTime() const;
	virtual float FindLastEventTime() const;
	virtual float GetNextEventTime(float fTime);
	virtual float GetPrevEventTime(float fTime);
	virtual bool UpdateEventList(TArray<TCine_Event *>& aEventList, float fTime);
	virtual bool AddEvent(TCine_Event* pEvent);
	virtual bool AddEvent(TCine_Event* pEvent, bool bMinTick, bool bUpdateLargest);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent);
	virtual void ApplyPosition(TCine_Position& aCinePosition);
	virtual void EnableLooping(bool bEnable);
	bool IsLooping() const { return m_bLoop; }
	void SetLooping(bool loop) { m_bLoop = loop; }
	virtual bool IsTransformationApplicable();
	virtual CINE_UPDATEMODE GetTranslationUpdateMode();
	virtual CINE_UPDATEMODE GetOrientationUpdateMode();
	void SetInvertRotations(bool);
	bool IsInvertRotations() const;
	bool IsPlaying();
	bool IsPlaying(float fTime) { return fTime >= GetFirstEventTime() && fTime <= GetLastEventTime(); }
	virtual bool IsInterruptable(TCinematic* pCinematic, float& fTime);
	virtual bool Elapse(float fTime);
protected:
	bool Elapse(float fTime, bool bJog);
public:
	virtual void PausedTick();
	virtual bool SetTime(float fTime);
	virtual float GetTime() { return m_pCineEventData->m_fTime; }
	bool TriggerEvents(float TimeStart, float TimeEnd);
	virtual float GetEventBeginTime(TCine_Event* pEvent);
	virtual float GetEventEndTime(TCine_Event* pEvent);
	virtual TVector GetPivot() { return m_vPivot; }
	virtual void SetPivot(const TVector& vPivot);
	virtual void Transform(TMatrix4x4& tm);
	virtual TMatrix4 Mtx_GetLocal(float fTime);
	virtual TMatrix4 Mtx_GetKeyframeRelative(float fTime);
	virtual TVector GetAnimationPivot(float fTime);
	bool IsLocalIdentity() const { return m_isLocalIdentity; }
	float GetArcLength(float Time);
	TVector GetVelocity(float Time);
	TVector GetAcceleration(float Time);
	virtual TVector GetPosition(float fTime);
	virtual TVector GetRotation(float fTime);
	virtual TVector GetLocalRotation(float fTime);
	virtual TVector GetScale(float fTime);
	virtual float GetFOV(float fTime);
	virtual float GetTimeScale(float fTime);
	virtual TRGBA GetFade(float fTime);
	virtual float GetAlpha(float fTime);
	float GetTimeFromClosestPosition(const TVector& pos);
	float GetTimeFromClosestPosition(const TVector& pos, float SearchPasses);
	void UpdateLargestSingleEventCount();
	TCinePositionList& GetPositionList();
	TCineOrientationList& GetOrientationList();
	TCineLocalRotationList& GetLocalRotationList();
	TCineScaleList& GetScaleList();
	TCineInstantEventList& GetInstantEventList();
	TCineScrollingTextureDiffusePositionList& GetCineDiffusePositionList();
	TCineScrollingTextureDiffuseRotationList& GetCineDiffuseRotationList();
	TCineScrollingTextureDiffuseScaleList& GetCineDiffuseScaleList();
	TCineScrollingTextureSpecularPositionList& GetCineSpecularPositionList();
	TCineScrollingTextureSpecularRotationList& GetCineSpecularRotationList();
	TCineScrollingTextureSpecularScaleList& GetCineSpecularScaleList();
	TCineScrollingTextureNormalPositionList& GetCineNormalPositionList();
	TCineScrollingTextureNormalRotationList& GetCineNormalRotationList();
	TCineScrollingTextureNormalScaleList& GetCineNormalScaleList();
	TCineScrollingTextureAlphaPositionList& GetCineAlphaPositionList();
	TCineScrollingTextureAlphaRotationList& GetCineAlphaRotationList();
	TCineScrollingTextureAlphaScaleList& GetCineAlphaScaleList();
	virtual TCinematic::iterator begin() { return iterator(this, GetFirstEventTime()); }
	virtual TCinematic::iterator end() { return iterator(this, FLT_MAX); }
	virtual TCinematic::iterator findnext(float fTime) { return iterator(this, GetNextEventTime(fTime)); }
	virtual void OnPropChanged();
	TCineEventData* GetEventData() { return m_pCineEventData; }
protected:
	TMatrix4 GetParentMatrix(float fTime);
	int GetElapseZones(float fPrevTime, float fNextTime, TElapseZone aElapseZoneList[2]);
	float GetElapseTime(float fTime);
	TArray<TCineList *> m_aCineListList;
	TCineEventData* m_pCineEventData;
	int m_nSingleEventCount;
	bool m_bInvertRotations;
	bool m_bLoop;
	TString m_strName;
	TVector m_vPivot;
	TCineInstantEventList m_aCineEventList;
	TCinePositionList m_aCinePositionList;
	TCineOrientationList m_aCineOrientationList;
	TCineLocalRotationList m_aCineLocalRotationList;
	TCineScaleList m_aCineScaleList;
	TCineFOVList m_aCineFOVList;
	TCineTimeScaleList m_aCineTimeScaleList;
	TCineFadeList m_aCineFadeList;
	TCineAlphaList m_aCineAlphaList;
	TCineAnimationTriggerList m_aCineAnimationTriggerList;
	TCineScrollingTextureDiffusePositionList m_aCineDiffusePositionList;
	TCineScrollingTextureDiffuseRotationList m_aCineDiffuseRotationList;
	TCineScrollingTextureDiffuseScaleList m_aCineDiffuseScaleList;
	TCineScrollingTextureSpecularPositionList m_aCineSpecularPositionList;
	TCineScrollingTextureSpecularRotationList m_aCineSpecularRotationList;
	TCineScrollingTextureSpecularScaleList m_aCineSpecularScaleList;
	TCineScrollingTextureNormalPositionList m_aCineNormalPositionList;
	TCineScrollingTextureNormalRotationList m_aCineNormalRotationList;
	TCineScrollingTextureNormalScaleList m_aCineNormalScaleList;
	TCineScrollingTextureAlphaPositionList m_aCineAlphaPositionList;
	TCineScrollingTextureAlphaRotationList m_aCineAlphaRotationList;
	TCineScrollingTextureAlphaScaleList m_aCineAlphaScaleList;
	bool IsStatic(TCineList* pList);
private:
	bool m_isLocalIdentity;
	bool m_noScalePresent;
	float m_firstEventTime;
	float m_lastEventTime;
	friend struct TCinematics;
};
inline float TCinematic::GetLastEventTime() const
{
	return m_lastEventTime;
}
inline TCineScrollingTextureDiffusePositionList& TCinematic::GetCineDiffusePositionList() { return m_aCineDiffusePositionList; }
inline TCineScrollingTextureDiffuseRotationList& TCinematic::GetCineDiffuseRotationList() { return m_aCineDiffuseRotationList; }
inline TCineScrollingTextureDiffuseScaleList& TCinematic::GetCineDiffuseScaleList() { return m_aCineDiffuseScaleList; }
inline TCineScrollingTextureSpecularPositionList& TCinematic::GetCineSpecularPositionList() { return m_aCineSpecularPositionList; }
inline TCineScrollingTextureSpecularRotationList& TCinematic::GetCineSpecularRotationList() { return m_aCineSpecularRotationList; }
inline TCineScrollingTextureSpecularScaleList& TCinematic::GetCineSpecularScaleList() { return m_aCineSpecularScaleList; }
inline TCineScrollingTextureNormalPositionList& TCinematic::GetCineNormalPositionList() { return m_aCineNormalPositionList; }
inline TCineScrollingTextureNormalRotationList& TCinematic::GetCineNormalRotationList() { return m_aCineNormalRotationList; }
inline TCineScrollingTextureNormalScaleList& TCinematic::GetCineNormalScaleList() { return m_aCineNormalScaleList; }
inline TCineScrollingTextureAlphaPositionList& TCinematic::GetCineAlphaPositionList() { return m_aCineAlphaPositionList; }
inline TCineScrollingTextureAlphaRotationList& TCinematic::GetCineAlphaRotationList() { return m_aCineAlphaRotationList; }
inline TCineScrollingTextureAlphaScaleList& TCinematic::GetCineAlphaScaleList() { return m_aCineAlphaScaleList; }
TArchive& operator<<(TArchive& aArchive, TCinematic*& pCinematic);
#endif

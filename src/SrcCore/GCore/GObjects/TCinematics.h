#ifndef TCINEMATICS_H
#define TCINEMATICS_H

#include "TProperty.h"
#include "StdDynArray.hpp"
#include "TCine_EventsDef.h"
#include "AnimPreview.h"

struct IObject;
struct TVector;
struct TSequenceUsageTracker;
struct TKeyframe;
template <class T> struct THash;
struct TArchive;
struct TCinematic;
struct TMatrix4;
struct TMatrix4x4;
struct TCine_Event;
// The cinematics of one object. The list does not delete them itself; TCinematics does.
// FUNCTION: SHH 0x10345fe0
// FUNCTION: SHH 0x10346000
struct TCinematicList : public TArray<TCinematic *>
{
};
// All cinematics of one object, with the state of the current one: its time, speed and starting matrix.
struct TCinematics : public TRefLinkBase
{
	TCinematics() { m_nCurrentCinematic = 0; m_bPositionLocked = false; m_bOrientationLocked = false; } // FUNCTION: SHH 0x10345e60
	TCinematics(const TCinematics&);
	~TCinematics();
	void Init(IObject* pObject);
	void InitInLevel();
	void SetInitialParentPosition(const TVector& vPosition);
	void GatherSequences(TSequenceUsageTracker* pSequences);
	int NewCinematic(const char* pszName);
	int NewCinematic(TKeyframe* pKeyframe);
	void NewIDs();
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType);
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType);
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType);
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType);
	virtual void Serialize(TArchive& aArchive);
	IObject* GetOwner();
	bool IsCurrentCinematicValid() const;
	TCinematic* GetCurrentCinematic();
	const TCinematic* GetCurrentCinematic() const;
	int GetCurrentCinematicIndex() const;
	bool IsCinematicValid(int nIndex) const;
	TCinematic* GetCinematic(int nIndex);
	int Find(const char* pszItem);
	void SetCurrentCinematic(int nIndex);
	TCinematicList& GetCinematicList();
	bool IsLocalIdentity() const;
	void Mtx_SetInitial(const TMatrix4& tmInitial);
	const TMatrix4& Mtx_GetInitial() const;
	TMatrix4 Mtx_GetLocal(float fTime);
	TMatrix4 Mtx_GetKeyframeRelative(float fTime);
	void Mtx_GetPosition(float Time, TVector& Position);
	void Mtx_GetRelativePosition(float Time, TVector& Position);
	TVector GetPivot();
	void Transform(TMatrix4x4& tm);
	void EnableLooping(bool bEnable);
	bool IsLooping();
	bool IsTransformationApplicable();
	void SetTimeScale(float fTimeScale);
	float GetTimeScale() const;
	bool Elapse(float fTime);
	void PausedTick();
	bool SetTime(float fTime);
	float GetTime() const;
	bool IsDone();
	int GetSingleEventCount();
	TAnimPreviewData& GetAnimPreviewData();
	void Dump();
	void GetEvents(float fTimeBegin, float fTimeEnd, TArray<TCine_Event *>& aEventPtrList, int nType);
	bool SerializeSaveGame(TArchive& aArchive);
	bool SerializePersistentData(TArchive& aArchive);
	float m_cinematicSpeed; /* +0x004 */
	bool m_bPositionLocked; /* +0x008 */
	bool m_bOrientationLocked; /* +0x009 */
private:
	TCineEventData m_aCineEventData; /* +0x010 */
	int m_nCurrentCinematic; /* +0x0A0 */
	TCinematicList m_aCinematicList; /* +0x0A4 */
	TAnimPreviewData m_aAnimPreviewData; /* +0x0C4 */
};
TArchive& operator<<(TArchive& aArchive, TCinematics*& pCinematics);

#endif

#ifndef AITARGET_H
#define AITARGET_H

#include "StdMathVector.h"
#include "AIEnumValues.h"

template <class T> struct TArray;
struct TString;
struct TAI;
struct TAIWorldState;
enum EAITargetTrackFlags
{
	TGTTRACK_None = 0,
	TGTTRACK_Normal = 1,
	TGTTRACK_Squad = 2,
};

struct TAITarget
{
	TAITarget(); // aitarget.cpp:55
	~TAITarget(); // aitarget.cpp:65
	void Save(); // aitarget.cpp:83
	void Load(); // aitarget.cpp:88
	void ClearTarget(); // aitarget.cpp:136
	void UpdateTarget(); // aitarget.cpp:203
	void UpdateVisibility(bool bNoOptimize); // aitarget.cpp:546
	const TVector& GetVisiblePosition() const { return m_vVisiblePosition; }
	float GetTargetDistanceSq() const { return m_fTargetDistSq; }
	void DebugText(TArray<TString>& text, TAI* pAI) const; // aitarget.cpp:910
protected: friend struct TAI;
	void InitializeTarget(TAI* pAI); // aitarget.cpp:101
	TAI* GetAI() { return m_pAI; }
	EAIActionType SelectTargetSelectionAction(); // aitarget.cpp:358
	void DeselectTargetSelectionAction(); // aitarget.cpp:425
	void TrackTargetPosition(); // aitarget.cpp:469
	void RemoveInvalidCharacterFacts(); // aitarget.cpp:161
	void HandleTargetNotVisible(); // aitarget.cpp:857
	void SetupTargetObject(unsigned int hObject); // aitarget.cpp:892
private:
	TAI* m_pAI; /* +0x000 */
	unsigned int m_hVisionBlocker; /* +0x004 */
	EAIActionType m_eTargetSelectionAction; /* +0x008 */
	float m_fCurMoveAccuracyPct; /* +0x00C */
	unsigned int m_dwLastTargetTrackingFlags; /* +0x010 */
	float m_fNextVisUpdateTime; /* +0x014 */
	TVector m_vVisiblePosition; /* +0x020 */
	float m_fTargetDistSq; /* +0x030 */
	bool m_bPrevWalkableResult; /* +0x034 */
	float m_fNextWalkableCheckTime; /* +0x038 */
	static TAIWorldState* s_pDummyWorldState;
	static int s_nDummyWorldStateRefCount;
}; // sizeof 0x40

#endif

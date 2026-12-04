#ifndef TCHARACTERHEADTRACKER_H
#define TCHARACTERHEADTRACKER_H

#include "TTargetSelector.h"
#include "TTargetConditionBase.h"
#include "StdMathVector.h"

struct ICharacter;

struct TCharacterHeadTracker {
	TCharacterHeadTracker(); // tcharacterheadtracker.cpp:18
	void Update(ICharacter* pChar, float elapsed); // tcharacterheadtracker.cpp:33
	TVector HeadPosition() const { return m_headPosition; } // tcharacterheadtracker.h:55
	short HeadBoneIndex() const { return m_headBoneIndex; } // tcharacterheadtracker.h:56
	void HeadBoneIndex(short val) { m_headBoneIndex = val; } // tcharacterheadtracker.h:57
	void RenderSetup(); // tcharacterheadtracker.cpp:119
	void RenderDebug(); // tcharacterheadtracker.cpp:124
	TTargetSelector& GetTargetSelector() { return m_selector; } // tcharacterheadtracker.h:62
	TTC_BlockAllTargeting& GetController_BlockAllTargeting() { return m_BlockAllTargeting; } // tcharacterheadtracker.h:64
private:
	TTargetSelector m_selector;
	TTC_BlockAllTargeting m_BlockAllTargeting;
	TTC_CheckPlayerHealth m_CheckPlayerHealth;
	TTC_AnimStateDisabler m_BlockOnAnimState;
	TTC_DialogTalkerListener m_DialogConditions;
	TTC_DialogDirectorControl m_DialogDirector;
	TTC_NothingToLookAt m_NothingToLookAt;
	short m_headBoneIndex;
	TVector m_headPosition;
	TVector m_offsetToEyes;
	TVector m_currentLookAtLocation;
	void UpdateHeadPosition(ICharacter* pChar); // tcharacterheadtracker.cpp:107
	static int nDebugLine;
};
extern bool g_bHackStickyHeadTracking;
#endif

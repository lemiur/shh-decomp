#ifndef TTARGETCONDITIONBASE_H
#define TTARGETCONDITIONBASE_H

#include "StdRTTI.h"

struct ICharacter;
struct IObject;

// The root of the target-condition family: its IsTypeOf compares only its own type, and it has no parent type.
#define RTTI_DECLARE_ROOT_NO_ID(Class) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim(#Class, sizeof(#Class), 0); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo; } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return TTypeInfoPrim(); } \
	static const char* GetRTTIName() { return #Class; } \
	virtual const char* GetTypeName() { return GetRTTIName(); } \
	static const Class* CheckRTTI();

struct TTargetConditionBase : public TRTTI {
	RTTI_DECLARE_ROOT_NO_ID(TTargetConditionBase)
	enum EUPDATE_WHEN {
		UPDATE_WHEN_TESTED = 0,
		UPDATE_ALWAYS = 1,
	};
	TTargetConditionBase(TTargetConditionBase::EUPDATE_WHEN eUpdate); // ttargetconditionbase.h:23
	virtual void Reset() = 0; // vtbl slot 5
	virtual void UpdateCondition(ICharacter*, float) = 0; // vtbl slot 6
	virtual bool IsConditionGood() = 0; // vtbl slot 7
	virtual IObject* GetTarget(ICharacter* pChar); // vtbl slot 8, ttargetconditionbase.h:28
	virtual void ActiveConditionChanged(TTargetConditionBase* pCondition); // vtbl slot 9, ttargetconditionbase.h:29
	virtual void RenderDebug(int nDebugLine); // vtbl slot 10, ttargetconditionbase.cpp:17
private:
	TTargetConditionBase::EUPDATE_WHEN m_eUpdate;
};

struct TTC_BlockAllTargeting : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_BlockAllTargeting, TTargetConditionBase)
	TTC_BlockAllTargeting(); // ttargetconditionbase.h:58
	virtual void Reset(); // override, ttargetconditionbase.h:60
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.h:61
	virtual bool IsConditionGood(); // override, ttargetconditionbase.h:62
	void Block() { m_bIsBlocked = true; } // ttargetconditionbase.h:64
	void Unblock() { m_bIsBlocked = false; } // ttargetconditionbase.h:65
	void SetBlocking(bool);
private:
	bool m_bIsBlocked;
};

struct TTC_CheckPlayerHealth : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_CheckPlayerHealth, TTargetConditionBase)
	TTC_CheckPlayerHealth(); // ttargetconditionbase.h:80
	virtual void Reset(); // override, ttargetconditionbase.h:82
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.cpp:42
	virtual bool IsConditionGood(); // override, ttargetconditionbase.h:84
private:
	bool bNotHealthy;
};

struct TTC_AnimStateDisabler : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_AnimStateDisabler, TTargetConditionBase)
	TTC_AnimStateDisabler(); // ttargetconditionbase.h:116
	virtual void Reset(); // override, ttargetconditionbase.cpp:78
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.cpp:83
	virtual bool IsConditionGood(); // override, ttargetconditionbase.cpp:98
private:
	bool m_bAnimStateIsBlockingTargeting;
};

struct TTC_DialogDirectorControl : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_DialogDirectorControl, TTargetConditionBase)
	TTC_DialogDirectorControl(); // ttargetconditionbase.h:137
	virtual void Reset(); // override, ttargetconditionbase.cpp:110
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.cpp:115
	virtual bool IsConditionGood(); // override, ttargetconditionbase.cpp:134
	virtual IObject* GetTarget(ICharacter* pChar); // override, ttargetconditionbase.cpp:142
	virtual void ActiveConditionChanged(TTargetConditionBase* pCondition); // override, ttargetconditionbase.cpp:150
	virtual void RenderDebug(int nDebugLine); // override, ttargetconditionbase.cpp:155
	void TurnOn(IObject* pTarget); // ttargetconditionbase.cpp:158
	void TurnOff(); // ttargetconditionbase.cpp:163
	void DisableForExpressiveHeadMovement(bool bState, float fTimer); // ttargetconditionbase.cpp:171
	void SetDialogueTreeMode(bool bMode) { m_bDialogTree = bMode; } // ttargetconditionbase.h:153
private:
	IObject* m_pTarget;
	bool m_bBlocked;
	float m_fBlockedTimer;
	bool m_bDialogTree;
	bool TargetInTrackingRange(IObject* pPlayer, IObject* pTarget); // ttargetconditionbase.cpp:178
	bool TargetInFOV(IObject* pPlayer, IObject* pTarget); // ttargetconditionbase.cpp:194
};

struct TTC_DialogTalkerListener : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_DialogTalkerListener, TTargetConditionBase)
	TTC_DialogTalkerListener(); // ttargetconditionbase.h:174
	virtual void Reset(); // override, ttargetconditionbase.cpp:237
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.cpp:248
	virtual bool IsConditionGood(); // override, ttargetconditionbase.cpp:341
	virtual IObject* GetTarget(ICharacter* pChar); // override, ttargetconditionbase.cpp:375
	virtual void ActiveConditionChanged(TTargetConditionBase* pCondition); // override, ttargetconditionbase.cpp:427
	virtual void RenderDebug(int nDebugLine); // override, ttargetconditionbase.cpp:308
	struct TTalkerState {
		IObject* m_pTalker;
		IObject* m_pListener;
		bool m_bCharIsTalker;
		bool m_bCharIsListener;
		bool m_bInvolvedInConversation;
		bool m_bInFOV;
		bool m_bConversationIsAnimated;
		TTalkerState(); // ttargetconditionbase.h:203
		void Reset(); // ttargetconditionbase.h:205
		IObject* GetChar() { if (m_bCharIsListener) return m_pListener; else return m_pTalker; } // ttargetconditionbase.h:215
		IObject* GetOther() { if (m_bCharIsListener) return m_pTalker; else return m_pListener; } // ttargetconditionbase.h:216
	};
private:
	TTC_DialogTalkerListener::TTalkerState m_state;
	TTC_DialogTalkerListener::TTalkerState m_lastState;
	IObject* m_pCurHeadTarget;
	bool m_bCurHeadTargetIsTalker;
	float m_SwitchTargetTimer;
	float m_DelayReleaseTarget;
	IObject* RandomSwitchBetweenTalkerAndListener(ICharacter* pChar, float fMaxRange, float fMaxFOV); // ttargetconditionbase.cpp:433
	void SetNewTarget(IObject* pTarget); // ttargetconditionbase.cpp:464
	void ClearTarget(); // ttargetconditionbase.cpp:470
	bool TargetInFOV(IObject* pChar, IObject* pTarget); // ttargetconditionbase.cpp:476
};

struct TTC_NothingToLookAt : public TTargetConditionBase {
	RTTI_DECLARE_NO_ID(TTC_NothingToLookAt, TTargetConditionBase)
	TTC_NothingToLookAt(); // ttargetconditionbase.h:242
	virtual void Reset(); // override, ttargetconditionbase.h:244
	virtual void UpdateCondition(ICharacter* pChar, float elapsed); // override, ttargetconditionbase.h:245
	virtual bool IsConditionGood(); // override, ttargetconditionbase.h:246
};

inline TTargetConditionBase::TTargetConditionBase(EUPDATE_WHEN eUpdate) : m_eUpdate(eUpdate)
{
}

inline IObject* TTargetConditionBase::GetTarget(ICharacter* pChar)
{
	return 0;
}

inline void TTargetConditionBase::ActiveConditionChanged(TTargetConditionBase* pCondition)
{
}

inline TTC_BlockAllTargeting::TTC_BlockAllTargeting()
	: TTargetConditionBase(UPDATE_WHEN_TESTED), m_bIsBlocked(false)
{
}

inline void TTC_BlockAllTargeting::Reset()
{
	m_bIsBlocked = false;
}

inline void TTC_BlockAllTargeting::UpdateCondition(ICharacter* pChar, float elapsed)
{
}

inline bool TTC_BlockAllTargeting::IsConditionGood()
{
	return m_bIsBlocked;
}

inline TTC_CheckPlayerHealth::TTC_CheckPlayerHealth()
	: TTargetConditionBase(UPDATE_WHEN_TESTED), bNotHealthy(false)
{
}

inline void TTC_CheckPlayerHealth::Reset()
{
	bNotHealthy = false;
}

inline bool TTC_CheckPlayerHealth::IsConditionGood()
{
	return bNotHealthy;
}

inline TTC_AnimStateDisabler::TTC_AnimStateDisabler()
	: TTargetConditionBase(UPDATE_WHEN_TESTED), m_bAnimStateIsBlockingTargeting(false)
{
}

inline TTC_DialogDirectorControl::TTC_DialogDirectorControl()
	: TTargetConditionBase(UPDATE_WHEN_TESTED), m_pTarget(0), m_bBlocked(false),
		m_fBlockedTimer(1.0e38f), m_bDialogTree(false)
{
}

inline TTC_DialogTalkerListener::TTC_DialogTalkerListener()
	: TTargetConditionBase(UPDATE_WHEN_TESTED)
{
	m_state.m_bInvolvedInConversation = false;
	m_lastState.m_bInvolvedInConversation = false;
}

inline TTC_DialogTalkerListener::TTalkerState::TTalkerState()
	: m_pTalker(0), m_pListener(0), m_bCharIsTalker(false), m_bCharIsListener(false),
		m_bInvolvedInConversation(false), m_bInFOV(false), m_bConversationIsAnimated(false)
{
}

inline void TTC_DialogTalkerListener::TTalkerState::Reset()
{
	m_pTalker = 0;
	m_pListener = 0;
	m_bCharIsTalker = false;
	m_bCharIsListener = false;
	m_bInvolvedInConversation = false;
	m_bInFOV = false;
	m_bConversationIsAnimated = false;
}

inline TTC_NothingToLookAt::TTC_NothingToLookAt() : TTargetConditionBase(UPDATE_WHEN_TESTED)
{
}

inline void TTC_NothingToLookAt::Reset()
{
}

inline void TTC_NothingToLookAt::UpdateCondition(ICharacter* pChar, float elapsed)
{
}

inline bool TTC_NothingToLookAt::IsConditionGood()
{
	return true;
}

struct TTargetListBase;

struct TTargetConditionTargetListBase : public TTargetConditionBase
{
	RTTI_DECLARE_NO_ID(TTargetConditionTargetListBase, TTargetConditionBase)
	TTargetConditionTargetListBase(TTargetListBase* pTargetList);

private:
	TTargetListBase* m_pTargetList;
};

struct TTC_CinematicSelector : public TTargetConditionTargetListBase
{
	RTTI_DECLARE_NO_ID(TTC_CinematicSelector, TTargetConditionBase)
	TTC_CinematicSelector(TTargetListBase* pTargetList);
	virtual void Reset();
	virtual void UpdateCondition(ICharacter* pChar, float elapsed);
	virtual bool IsConditionGood();

private:
	bool m_bInCinematic;
};

#endif

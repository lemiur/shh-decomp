#include "TTargetConditionBase.h"
#include "ICharacter.h"
#include "IStreamedCinematicManager.h"
#include "GO.h"

#include "StdMathTransform.h"









void TTargetConditionBase::RenderDebug(int nDebugLine) // STUB: SHH 0x106f0610 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{















}







void TTC_CheckPlayerHealth::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f0730
{
	bNotHealthy = pChar->Health_Get() <= 0.0f;
}










void TTC_CinematicSelector::Reset() // FUNCTION: SHH 0x106f0770
{
	m_bInCinematic = false;
}

void TTC_CinematicSelector::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f0790
{
	m_bInCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0;
}

bool TTC_CinematicSelector::IsConditionGood() // FUNCTION: SHH 0x106f07b0
{
	return m_bInCinematic;
}








void TTC_AnimStateDisabler::Reset() // FUNCTION: SHH 0x106f07d0
{
	m_bAnimStateIsBlockingTargeting = false;
}

void TTC_AnimStateDisabler::UpdateCondition(ICharacter* pChar, float elapsed) // STUB: SHH 0x106f07f0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{











}

bool TTC_AnimStateDisabler::IsConditionGood() // FUNCTION: SHH 0x106f08a0
{
	return m_bAnimStateIsBlockingTargeting;
}








void TTC_DialogDirectorControl::Reset() // FUNCTION: SHH 0x106f08c0
{
	TurnOff();
}

void TTC_DialogDirectorControl::UpdateCondition(ICharacter* pChar, float elapsed) // STUB: SHH 0x106f08e0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{















}

bool TTC_DialogDirectorControl::IsConditionGood() // STUB: SHH 0x106f09a0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{
	return m_pTarget != 0;



}

IObject* TTC_DialogDirectorControl::GetTarget(ICharacter* pChar) // STUB: SHH 0x106f09c0 // Needs the tracking range and dialog-tree checks.
{
	// Needs the tracking range and dialog-tree checks.
	return 0;


}

void TTC_DialogDirectorControl::ActiveConditionChanged(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f0a30
{
	if (pCondition != this)
		Reset();

}

void TTC_DialogDirectorControl::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f0a60
{ }

void TTC_DialogDirectorControl::TurnOn(IObject* pTarget) // FUNCTION: SHH 0x106f0a70
{
	m_pTarget = pTarget;
}

void TTC_DialogDirectorControl::TurnOff() // STUB: SHH 0x106f0a90 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{
	m_bBlocked = false;
	m_fBlockedTimer = 0.0f;
	m_pTarget = 0;
	m_bDialogTree = false;
}

void TTC_DialogDirectorControl::DisableForExpressiveHeadMovement(bool bState, float fTimer) // FUNCTION: SHH 0x106f0ad0
{
	m_bBlocked = bState;
	m_fBlockedTimer = fTimer;

}

bool TTC_DialogDirectorControl::TargetInTrackingRange(IObject* pPlayer, IObject* pTarget) // STUB: SHH 0x106f0b00 // Needs the dialog tracking distance checks.
{
	// Needs the dialog tracking distance checks.
	return false;










}

bool TTC_DialogDirectorControl::TargetInFOV(IObject* pPlayer, IObject* pTarget) // STUB: SHH 0x106f0c00 // Needs the dialog facing and pitch checks.
{
	// Needs the dialog facing and pitch checks.
	return false;




















}


















void TTC_DialogTalkerListener::Reset() // STUB: SHH 0x106f0de0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{







}

void TTC_DialogTalkerListener::UpdateCondition(ICharacter* pChar, float elapsed) // STUB: SHH 0x106f0e30 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{
























































}

void TTC_DialogTalkerListener::RenderDebug(int nDebugLine) // STUB: SHH 0x106f10d0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{





























}

bool TTC_DialogTalkerListener::IsConditionGood() // STUB: SHH 0x106f13b0 // Needs the current conversation and visibility checks.
{
	// Needs the current conversation and visibility checks.
	return false;




























}

IObject* TTC_DialogTalkerListener::GetTarget(ICharacter* pChar) // STUB: SHH 0x106f1480 // Needs the talker and listener selection rules.
{
	// Needs the talker and listener selection rules.
	return 0;














































}

void TTC_DialogTalkerListener::ActiveConditionChanged(TTargetConditionBase* pCondition) // STUB: SHH 0x106f15d0 // Needs the dialog targeting lifecycle, visibility, or debug helpers.
{

}


IObject* TTC_DialogTalkerListener::RandomSwitchBetweenTalkerAndListener(ICharacter* pChar, float fMaxRange, float fMaxFOV) // STUB: SHH 0x106f15f0 // Needs the talker/listener hold-time and position checks.
{
	// Needs the talker/listener hold-time and position checks.
	return 0;

























}

void TTC_DialogTalkerListener::SetNewTarget(IObject* pTarget) // FUNCTION: SHH 0x106f1740
{
	float fDelay = TGO::Rand(0.1f) + 0.2f;
	m_SwitchTargetTimer = TGO::GetTotalElapsedGameTime() + fDelay + 0.05f;
}

void TTC_DialogTalkerListener::ClearTarget() // FUNCTION: SHH 0x106f1780
{
	float fDelay = TGO::Rand(0.1f) + 0.2f;
	m_SwitchTargetTimer = TGO::GetTotalElapsedGameTime() + fDelay + 0.05f;
}

bool TTC_DialogTalkerListener::TargetInFOV(IObject* pChar, IObject* pTarget) // STUB: SHH 0x106f17c0 // Needs the talker-facing and camera alignment checks.
{
	// Needs the talker-facing and camera alignment checks.
	return false;


















}
// STUB: SHH 0x106f1fb0 ?Reset@TTalkerState@TTC_DialogTalkerListener@@QAEXXZ // Needs the dialog targeting lifecycle, visibility, or debug helpers.

// STUB: SHH 0x106f1e70 ?Set@TRotator@@QAEXPBUTVector@@@Z // Needs the dialog targeting lifecycle, visibility, or debug helpers.
// STUB: SHH 0x106f1f10 ??0TUtilityMatrix@@QAE@XZ // Needs the dialog targeting lifecycle, visibility, or debug helpers.
// STUB: SHH 0x106f1fa0 ??1TUtilityMatrix@@QAE@XZ // Needs the dialog targeting lifecycle, visibility, or debug helpers.

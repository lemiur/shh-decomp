#include "TTargetConditionBase.h"
#include "ICharacter.h"
#include "IStreamedCinematicManager.h"
#include "GO.h"
#include "DialogueEngine.h"
#include "StdMathTransform.h"
#include "GameCharState.h"
#include "../TUtilityMatrix.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../GMesh/GMAnimMesh.h"
#include "VariableOperationNames.h"






// Draws the name of the condition in green at the top left of the screen while the condition is true.
// nDebugLine picks the text line.
void TTargetConditionBase::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f0610
{
	if (IsConditionGood())
	{
		TRGBA color = g_colorGreen;
		const char* szText = GetTypeName();
		float fY = TRndFont::GetHeight(0, 1.0f);
		fY *= static_cast<float>(nDebugLine);
		float fPosX = TRndFont::GetASCIIStringWidth(0, szText, 1.0f);
		fPosX *= 0.5;
		TColor c;
		c.Set(color);
		TRndFont::DrawASCIIString(fPosX + 15.0, fY + 15.0, szText, c, 1.0f, 1.0f, -1, -1);
	}
}






// Makes the condition true once the character has no health left, which leaves it without a target.
void TTC_CheckPlayerHealth::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f0730
{
	bNotHealthy = pChar->Health_Get() <= 0.0f;
}









// Assumes that no cinematic is playing until the next update.
void TTC_CinematicSelector::Reset() // FUNCTION: SHH 0x106f0770
{
	m_bInCinematic = false;
}
// Checks whether a streamed cinematic is playing.
void TTC_CinematicSelector::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f0790
{
	m_bInCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0;
}
// Returns true if a streamed cinematic was playing at the last update.
bool TTC_CinematicSelector::IsConditionGood() // FUNCTION: SHH 0x106f07b0
{
	return m_bInCinematic;
}







// Stops blocking until the next update.
void TTC_AnimStateDisabler::Reset() // FUNCTION: SHH 0x106f07d0
{
	m_bAnimStateIsBlockingTargeting = false;
}
// Blocks targeting during fully committed animations, unless they are idles or idle transitions.
void TTC_AnimStateDisabler::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f07f0
{
	Reset();
	if (!pChar)
		return;

	bool bBlocked = pChar->pState->IsCurCategory(1);
	bool bAllow = pChar->pState->IsCurCategory(12, 23);
	if (bBlocked && !bAllow)
	{
		m_bAnimStateIsBlockingTargeting = true;
	}
}
// Returns true while the current animation blocks targeting.
bool TTC_AnimStateDisabler::IsConditionGood() // FUNCTION: SHH 0x106f08a0
{
	return m_bAnimStateIsBlockingTargeting;
}







// Drops the target and ends any block.
void TTC_DialogDirectorControl::Reset() // FUNCTION: SHH 0x106f08c0
{
	TurnOff();
}
// Drops the target when it is ghosted or the dialogue ends (not in a dialogue tree); counts down a block.
void TTC_DialogDirectorControl::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f08e0
{
	if (!m_bDialogTree && m_pTarget)
	{
		if (m_pTarget->Ghosted() || !TGO::Interface_DialogueEngine()->IsDialoguePlaying())
		{
			Reset();
		}
	}

	if (m_fBlockedTimer < 1.0e38f)
	{
		m_fBlockedTimer -= elapsed;
		if (m_fBlockedTimer < 0.0f)
		{
			m_bBlocked = false;
			m_fBlockedTimer = 1.0e38f;
		}
	}
}
// Returns true while a target is set, even if GetTarget() won't return it.
bool TTC_DialogDirectorControl::IsConditionGood() // FUNCTION: SHH 0x106f09a0
{
	if (m_pTarget)
		return true;

	return false;
}
// Returns the dialogue target, or 0 while blocked, or if it is out of range, out of view or pChar itself.
IObject* TTC_DialogDirectorControl::GetTarget(ICharacter* pChar) // FUNCTION: SHH 0x106f09c0
{
	if (m_bBlocked || m_pTarget == pChar || !TargetInTrackingRange(pChar, m_pTarget) || !TargetInFOV(pChar, m_pTarget))
		return 0;

	return m_pTarget;

}
// Drops the target when another condition takes over.
void TTC_DialogDirectorControl::ActiveConditionChanged(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f0a30
{
	if (pCondition != this)
		Reset();

}
// Draws nothing.
void TTC_DialogDirectorControl::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f0a60
{ }
// Sets the object to look at during the dialogue; 0 turns the condition off.
void TTC_DialogDirectorControl::TurnOn(IObject* pTarget) // FUNCTION: SHH 0x106f0a70
{
	m_pTarget = pTarget;
}
// Drops the target, ends any block and leaves dialogue tree mode.
void TTC_DialogDirectorControl::TurnOff() // FUNCTION: SHH 0x106f0a90
{
	m_bBlocked = false;
	m_fBlockedTimer = 1.0e38f;
	m_pTarget = 0;
	m_bDialogTree = false;
}
// Blocks or allows looking at the target. A block ends after fTimer seconds, or not at all at 1e38.
void TTC_DialogDirectorControl::DisableForExpressiveHeadMovement(bool bState, float fTimer) // FUNCTION: SHH 0x106f0ad0
{
	m_bBlocked = bState;
	m_fBlockedTimer = fTimer;

}
// Returns true if the target is within 120 units horizontally and from 20 below to 144 above the player.
bool TTC_DialogDirectorControl::TargetInTrackingRange(IObject* pPlayer, IObject* pTarget) // FUNCTION: SHH 0x106f0b00
{
	if (!pPlayer || !pTarget)
		return false;

	TMatrix4 playerMtx = pPlayer->Mtx_GetWorld();
	TVector vTargetPos = pTarget->Mtx_GetPosition();
	TVector vDelta = vTargetPos - playerMtx.rl;
	float fDistSq = vDelta.LengthHorizSquared();
	if (fDistSq <= 14400.0 && vDelta.y > -20.0 && vDelta.y < 144.0)
		return true;

	return false;
}
// Returns true if the target is less than 45 degrees left or right of where the player faces.
bool TTC_DialogDirectorControl::TargetInFOV(IObject* pPlayer, IObject* pTarget) // FUNCTION: SHH 0x106f0c00
{
	if (!pPlayer || !pTarget)
		return false;

	TMatrix4 playerMtx = pPlayer->Mtx_GetWorld();
	TUtilityMatrix TargetLocal;
	TMatrix4 targetMtx = pTarget->Mtx_GetWorld();
	TargetLocal.StoreAsWorldRelative(targetMtx);
	TargetLocal.ConvertToObjectRelative(pPlayer);
	TVector vLocalDir = TargetLocal.GetCurrentRelMtx().rl;
	vLocalDir.y = 0.0f;
	TRotator rot;
	rot.Set(&vLocalDir);
	float fAngle = rot.m_yaw * 57.29578f;
	if (MAbs(fAngle) < MAbs(45.0f))
		return true;

	return false;
}

















// Forgets who is talking and listening, now and before, and sets the release delay back to 2 seconds.
void TTC_DialogTalkerListener::Reset() // FUNCTION: SHH 0x106f0de0
{
	m_state.Reset();
	m_lastState.Reset();
	m_bCurHeadTargetIsTalker = false;
	m_pCurHeadTarget = 0;
	m_DelayReleaseTarget = 2.0f;


}
// Works out if the character is talker or listener of the current line, and if it has the other one in view.
void TTC_DialogTalkerListener::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f0e30
{
	Reset();
	if (!pChar)
		return;

	TDialogueEngine* pDialog = TGO::Interface_DialogueEngine();
	int nLine = pDialog->CurrentLineIndex;
	if (nLine != -1)
	{
		m_state.m_pTalker = rtti_cast<ICharacter>(TGO::GetObject(pDialog->m_talker, false));
		m_state.m_pListener = rtti_cast<ICharacter>(TGO::GetObject(pDialog->m_listener, false));
	}

	m_pCurHeadTarget = pChar->m_headtrackmgr.GetTargetSelector().GetTarget();
	m_state.m_bCharIsTalker = m_state.m_pTalker && pChar == m_state.m_pTalker;
	m_state.m_bCharIsListener = m_state.m_pListener && pChar == m_state.m_pListener;
	m_bCurHeadTargetIsTalker = m_state.m_pTalker && m_pCurHeadTarget == m_state.m_pTalker;
	m_state.m_bInFOV = TargetInFOV(pChar, m_state.GetOther());
	m_state.m_bConversationIsAnimated = m_state.m_bInvolvedInConversation = (m_state.m_bCharIsTalker || m_bCurHeadTargetIsTalker || m_state.m_bCharIsListener) && m_state.GetOther() && m_state.m_bInFOV;

	if (!m_state.m_bInFOV)
	{
		g_bHackStickyHeadTracking = false;
		g_bHackForceProceduralFacial = false;
	}

	if (!m_state.m_bInvolvedInConversation)
	{
		m_DelayReleaseTarget -= elapsed;
	}
	else if (m_DelayReleaseTarget <= 2.0f)
	{
		m_DelayReleaseTarget = 2.0f;
		if (m_state.m_bInvolvedInConversation)
		{
			m_lastState.m_pTalker = m_state.m_pTalker;
			m_lastState.m_pListener = m_state.m_pListener;
			m_lastState.m_bCharIsTalker = m_state.m_bCharIsTalker;
			m_lastState.m_bCharIsListener = m_state.m_bCharIsListener;
			m_lastState.m_bInFOV = m_state.m_bInFOV;
			m_lastState.m_bInvolvedInConversation = m_state.m_bInvolvedInConversation;
		}
	}
}
// Draws the condition's name and the character's type during a conversation; the type is green for the talker.
void TTC_DialogTalkerListener::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f10d0
{
	bool bDelayed = m_DelayReleaseTarget > 0.0f && m_lastState.m_bInvolvedInConversation;
	bool bActive = m_state.m_bInvolvedInConversation || bDelayed;
	if (bActive)
	{
		TRGBA color;
		if (m_state.m_bInvolvedInConversation)
			color.Set(g_colorGreen);
		else
			color.Set(g_colorMagenta);

		const char* szText = GetTypeName();
		float fY = TRndFont::GetHeight(0, 1.0f);
		fY *= static_cast<float>(nDebugLine);
		float fPosX = TRndFont::GetASCIIStringWidth(0, szText, 1.0f);
		fPosX *= 0.5;
		TRndFont::DrawASCIIString(fPosX + 15.0, fY + 15.0, szText, TColor(color), 1.0f, 1.0f, -1, -1);

		if (m_state.m_bCharIsTalker)
			color.Set(g_colorGreen);
		else
			color.Set(g_colorYellow);

		const char* pszChar = m_state.GetChar()->GetTypeName();
		fPosX = TRndFont::GetASCIIStringWidth(0, pszChar, 1.0f);
		TRndFont::DrawASCIIString(fPosX + 15.0, fY + 15.0, pszChar, TColor(color), 1.0f, 1.0f, -1, -1);
	}
}
// Returns true if the character takes part in the talk and sees the other one. The 2 second hold never applies.
bool TTC_DialogTalkerListener::IsConditionGood() // FUNCTION: SHH 0x106f13b0
{
	bool bUseLast = m_DelayReleaseTarget > 0.0f && m_lastState.m_bInvolvedInConversation;
	bool bGood = m_state.m_bInvolvedInConversation || bUseLast;
	// Original debug breakpoint traps in each branch.
	if (bUseLast)
	{
		int nDelayed = 1;
	}
	if (!m_state.m_bInvolvedInConversation)
	{
		int nNotInvolved = 1;
	}
	else
	{
		int nInvolved = 1;
	}
	if (!bGood)
	{
		int nNotGood = 1;
		if (m_state.m_pTalker)
			Reset();
	}
	else
	{
		int nGood = 1;
	}
	return bGood;
}
// Returns the other speaker. A new one must be in sight unless sticky tracking is on; the current one is kept.
IObject* TTC_DialogTalkerListener::GetTarget(ICharacter* pChar) // FUNCTION: SHH 0x106f1480
{
	TTalkerState* pState = &m_state;
	if (!m_state.m_bInvolvedInConversation && m_lastState.m_bInvolvedInConversation)
		pState = &m_lastState;

	IObject* pBestTarget = 0;
	float fMaxDist = 800.0f;
	float fMaxFov = 120.0f;
	float fSee = 0.0f;
	if (pState->GetOther())
	{
		pBestTarget = pState->GetOther();
		fMaxFov = 160.0f;
	}
	else
	{
		fMaxDist = 180.0f;
		if (pState->m_bCharIsListener)
			pBestTarget = pState->m_pTalker;
	}

	if (pBestTarget && pBestTarget != m_pCurHeadTarget)
	{
		fSee = pChar->HowWellCanISeeObject(pBestTarget, fMaxDist, fMaxFov, false);
		if (fSee == 0.0f && !g_bHackStickyHeadTracking)
		{
			pBestTarget = 0;
		}
	}

	if (pBestTarget && pBestTarget != m_pCurHeadTarget)
	{
		SetNewTarget(pBestTarget);
	}

	return pBestTarget;
}
// Restarts the switch timer when another condition takes over.
void TTC_DialogTalkerListener::ActiveConditionChanged(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f15d0
{
	if (pCondition != this)
		ClearTarget();
}

// Picks the talker or, less often, the listener at random. Returns 0 if it is too early to switch.
IObject* TTC_DialogTalkerListener::RandomSwitchBetweenTalkerAndListener(ICharacter* pChar, float fMaxRange, float fMaxFOV) // FUNCTION: SHH 0x106f15f0
{
	float fTalker = pChar->HowWellCanISeeObject(m_state.m_pTalker, fMaxRange, fMaxFOV, false);
	float fVisListener = pChar->HowWellCanISeeObject(m_state.m_pListener, fMaxRange, fMaxFOV, false);
	float fDelta = fTalker - fVisListener;
	float fTime = TGO::GetTotalElapsedGameTime();
	IObject* pTargetPtr = 0;
	if (m_pCurHeadTarget != m_state.m_pTalker && m_pCurHeadTarget != m_state.m_pListener)
	{
		pTargetPtr = (TGO::Rand(1.0f) > 0.2f - fDelta) ? m_state.m_pTalker : m_state.m_pListener;
	}
	else if (fTime >= m_SwitchTargetTimer)
	{
		pTargetPtr = m_pCurHeadTarget;
		if (m_pCurHeadTarget == m_state.m_pTalker)
		{
			if (TGO::Rand(1.0f) > fDelta + 0.8f)
				pTargetPtr = m_state.m_pListener;
		}
		else
		{
			if (TGO::Rand(1.0f) > 0.3f - fDelta)
				pTargetPtr = m_state.m_pTalker;
		}
	}
	return pTargetPtr;
}
// Holds off the next random switch for 0.25 to 0.35 seconds. pTarget is not used.
void TTC_DialogTalkerListener::SetNewTarget(IObject* pTarget) // FUNCTION: SHH 0x106f1740
{
	float fDelay = TGO::Rand(0.1f) + 0.2f;
	m_SwitchTargetTimer = TGO::GetTotalElapsedGameTime() + fDelay + 0.05f;
}
// Holds off the next random switch for 0.25 to 0.35 seconds; it doesn't clear any target.
void TTC_DialogTalkerListener::ClearTarget() // FUNCTION: SHH 0x106f1780
{
	float fDelay = TGO::Rand(0.1f) + 0.2f;
	m_SwitchTargetTimer = TGO::GetTotalElapsedGameTime() + fDelay + 0.05f;
}
// Returns true if the target is less than 88 degrees left or right of where the character faces.
bool TTC_DialogTalkerListener::TargetInFOV(IObject* pChar, IObject* pTarget) // FUNCTION: SHH 0x106f17c0
{
	if (!pChar || !pTarget)
		return false;

	TMatrix4 charMtx = pChar->Mtx_GetWorld();
	TUtilityMatrix TargetLocal;
	TargetLocal.StoreAsWorldRelative(pTarget->Mtx_GetWorld());
	TargetLocal.ConvertToObjectRelative(pChar);
	TVector vLocalDir = TargetLocal.GetCurrentRelMtx().rl;
	vLocalDir.y = 0.0f;
	TRotator rot;
	rot.Set(&vLocalDir);
	float fAngle = rot.m_yaw * 57.29578f;
	if (MAbs(fAngle) < MAbs(88.0f))
		return true;

	return false;
}
// FUNCTION: SHH 0x106f1fb0 ?Reset@TTalkerState@TTC_DialogTalkerListener@@QAEXXZ

// FUNCTION: SHH 0x106f1e70 ?Set@TRotator@@QAEXPBUTVector@@@Z // Frame 0x1c vs 0x20: TVector::LengthHoriz has no inline body in StdMathVector.h.
// FUNCTION: SHH 0x106f1f10 ??0TUtilityMatrix@@QAE@XZ
// FUNCTION: SHH 0x106f1fa0 ??1TUtilityMatrix@@QAE@XZ

#include "RenderAPI.h"
#include "TCharacterHeadTracker.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "../TGameFacialAnimation.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "VariableOperationNames.h"

bool g_bHackStickyHeadTracking = false;
int TCharacterHeadTracker::nDebugLine = 0; // GLOBAL: SHH 0x11a9f884

// Lists the conditions that choose what to look at, in order of priority. The head bone is not known yet.
TCharacterHeadTracker::TCharacterHeadTracker() : m_headBoneIndex(-1) // FUNCTION: SHH 0x106ef280
{
	m_selector.Reset();


	m_selector.AddCondition(&m_BlockAllTargeting);
	m_selector.AddCondition(&m_CheckPlayerHealth);
	m_selector.AddCondition(&m_BlockOnAnimState);

	m_selector.AddCondition(&m_DialogDirector);
	m_selector.AddCondition(&m_NothingToLookAt);
}

// Turns the head towards the target that the conditions choose: another character's head, or the position of
// any other object. Turns head tracking off if there is no target or no head bone.
void TCharacterHeadTracker::Update(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106ef480
{
	UpdateHeadPosition(pChar);

	bool bWasWithoutTarget = !m_selector.GetTarget() || m_selector.IsCurrentCondition(&m_NothingToLookAt);

	m_selector.RunConditions(pChar, elapsed);

	IObject* pTarget = m_selector.GetTarget();













	// The original checks both the missing-bone sentinel and the index range.
	if (pTarget && m_headBoneIndex != -1 && m_headBoneIndex >= 0)
	{


		TVector m_intendedLookAtLocation(0.0f, 0.0f, 0.0f);
		ICharacter* pTargetChar = rtti_cast<ICharacter>(pTarget);
		if (pTargetChar)
			m_intendedLookAtLocation = pTargetChar->m_headtrackmgr.HeadPosition();
		else
			m_intendedLookAtLocation = pTarget->Mtx_GetPosition();


		if (!pChar->GetFA().GetHeadTrackOn())
			pChar->GetFA().HeadTrackOn();

		if (m_currentLookAtLocation != m_intendedLookAtLocation || bWasWithoutTarget)
		{

			if (bWasWithoutTarget)
				pChar->GetFA().NoMoreTargets();

			m_currentLookAtLocation = m_intendedLookAtLocation;

			pChar->GetFA().UpdateHeadTrackLookAtLocation(m_currentLookAtLocation);
		}


		if (IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->conRenderOptions.bones)

			TRnd3DPrim::Line(m_headPosition, m_currentLookAtLocation, 0.1f, g_colorGreen, false, -1);

	}






	else if (pChar->GetFA().GetHeadTrackOn())
	{
		if (!pTarget)

			pChar->GetFA().NoMoreTargets();

		pChar->GetFA().HeadTrackOff();
	}

}

// Stores the world position of the character's head bone. If the bone cannot be found, it stores a point just
// above the top of the character's body instead.
void TCharacterHeadTracker::UpdateHeadPosition(ICharacter* pChar) // FUNCTION: SHH 0x106ef7a0
{

	TMatrix4 hm(true);
	if (!pChar->GetHeadBoneWorldMatrix(hm))
		m_headPosition = TGO::GetEyeLocation(pChar);
	else
		m_headPosition = hm.rl;

}

// Starts the debug text at the top line again. All head trackers share this line counter.
void TCharacterHeadTracker::RenderSetup() // FUNCTION: SHH 0x106ef840
{
	nDebugLine = 0;
}
// Prints the condition that now decides this character's target, on its own line of the debug text.
void TCharacterHeadTracker::RenderDebug() // FUNCTION: SHH 0x106ef860
{
	m_selector.RenderDebug(nDebugLine);

	++nDebugLine;
}


// FUNCTION: SHH 0x106efa10 ?GetTypeInfo@TTargetConditionBase@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efa40 ?IsTypeOf@TTargetConditionBase@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106efa80 ?GetParentTypeInfo@TTargetConditionBase@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efaa0 ?GetTypeName@TTargetConditionBase@@UAEPBDXZ
// FUNCTION: SHH 0x106efac0 ?GetTarget@TTargetConditionBase@@UAEPAUIObject@@PAUICharacter@@@Z
// FUNCTION: SHH 0x106efae0 ?ActiveConditionChanged@TTargetConditionBase@@UAEXPAU1@@Z
// FUNCTION: SHH 0x106efaf0 ??_GTTargetConditionBase@@UAEPAXI@Z
// FUNCTION: SHH 0x106efb30 ?GetTypeInfo@TTC_BlockAllTargeting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efb60 ?IsTypeOf@TTC_BlockAllTargeting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106efc00 ?GetParentTypeInfo@TTC_BlockAllTargeting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efc30 ?GetTypeName@TTC_BlockAllTargeting@@UAEPBDXZ
// FUNCTION: SHH 0x106efc50 ?Reset@TTC_BlockAllTargeting@@UAEXXZ
// FUNCTION: SHH 0x106efc70 ?UpdateCondition@TTC_BlockAllTargeting@@UAEXPAUICharacter@@M@Z
// FUNCTION: SHH 0x106efc80 ?IsConditionGood@TTC_BlockAllTargeting@@UAE_NXZ
// FUNCTION: SHH 0x106efca0 ??_ETTC_BlockAllTargeting@@UAEPAXI@Z
// FUNCTION: SHH 0x106efce0 ??1TTC_BlockAllTargeting@@UAE@XZ
// FUNCTION: SHH 0x106efd00 ?GetTypeInfo@TTC_CheckPlayerHealth@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efd30 ?IsTypeOf@TTC_CheckPlayerHealth@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106efdd0 ?GetParentTypeInfo@TTC_CheckPlayerHealth@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efe00 ?GetTypeName@TTC_CheckPlayerHealth@@UAEPBDXZ
// FUNCTION: SHH 0x106efe20 ?Reset@TTC_CheckPlayerHealth@@UAEXXZ
// FUNCTION: SHH 0x106efe40 ?IsConditionGood@TTC_CheckPlayerHealth@@UAE_NXZ
// FUNCTION: SHH 0x106efe60 ??_ETTC_CheckPlayerHealth@@UAEPAXI@Z
// FUNCTION: SHH 0x106efea0 ??1TTC_CheckPlayerHealth@@UAE@XZ
// FUNCTION: SHH 0x106efec0 ?GetTypeInfo@TTC_AnimStateDisabler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106efef0 ?IsTypeOf@TTC_AnimStateDisabler@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106eff90 ?GetParentTypeInfo@TTC_AnimStateDisabler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106effc0 ?GetTypeName@TTC_AnimStateDisabler@@UAEPBDXZ
// FUNCTION: SHH 0x106effe0 ??_GTTC_AnimStateDisabler@@UAEPAXI@Z
// FUNCTION: SHH 0x106f0020 ??1TTC_AnimStateDisabler@@UAE@XZ
// FUNCTION: SHH 0x106f0040 ?GetTypeInfo@TTC_DialogDirectorControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f0070 ?IsTypeOf@TTC_DialogDirectorControl@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106f0110 ?GetParentTypeInfo@TTC_DialogDirectorControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f0140 ?GetTypeName@TTC_DialogDirectorControl@@UAEPBDXZ
// FUNCTION: SHH 0x106f0160 ??_ETTC_DialogDirectorControl@@UAEPAXI@Z
// FUNCTION: SHH 0x106f01a0 ??1TTC_DialogDirectorControl@@UAE@XZ
// FUNCTION: SHH 0x106f01c0 ??0TTC_DialogTalkerListener@@QAE@XZ
// FUNCTION: SHH 0x106f02c0 ?GetTypeInfo@TTC_DialogTalkerListener@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f02f0 ?IsTypeOf@TTC_DialogTalkerListener@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106f0390 ?GetParentTypeInfo@TTC_DialogTalkerListener@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f03c0 ?GetTypeName@TTC_DialogTalkerListener@@UAEPBDXZ
// FUNCTION: SHH 0x106f03e0 ??_GTTC_DialogTalkerListener@@UAEPAXI@Z
// FUNCTION: SHH 0x106f0420 ??1TTC_DialogTalkerListener@@UAE@XZ
// FUNCTION: SHH 0x106f0440 ?GetTypeInfo@TTC_NothingToLookAt@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f0470 ?IsTypeOf@TTC_NothingToLookAt@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106f0510 ?GetParentTypeInfo@TTC_NothingToLookAt@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106f0540 ?GetTypeName@TTC_NothingToLookAt@@UAEPBDXZ
// FUNCTION: SHH 0x106f0560 ?Reset@TTC_NothingToLookAt@@UAEXXZ
// FUNCTION: SHH 0x106f0570 ?UpdateCondition@TTC_NothingToLookAt@@UAEXPAUICharacter@@M@Z
// FUNCTION: SHH 0x106f0580 ?IsConditionGood@TTC_NothingToLookAt@@UAE_NXZ
// FUNCTION: SHH 0x106f0590 ??_ETTC_NothingToLookAt@@UAEPAXI@Z
// FUNCTION: SHH 0x106f05d0 ??1TTC_NothingToLookAt@@UAE@XZ
// FUNCTION: SHH 0x106f05f0 ??1TTargetSelector@@QAE@XZ

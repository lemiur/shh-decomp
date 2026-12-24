// include: c:\slayer\PC
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_CamComAlignedMelee.h"
#include "SHV_CamComInterpPosOverride.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#undef GetObject
#include "GO.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "StdColor.h"
#include "StdAssert.h"
#include "StdRtti.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include <limits.h>











// Starts without a locked target or a script offset, for distances from 10 to 50 units. The far distance is
// replaced by the target's inner attack zone radius as soon as there is a target.
TCamComAlignedMelee::TCamComAlignedMelee() : m_horzOffsetDeg(0.0f), m_vertOffsetDeg(0.0f), m_horzRotSpeedDegPerSec(45.0f), m_vertRotSpeedDegPerSec(45.0f), m_farDist(50.0f), m_nearDist(10.0f), m_curDist(0.0f), m_scriptedOffset(0.0f, 0.0f, 0.0f), m_scriptedOffsetInterpSecs(0.0f), m_scriptedOffsetCurTime(0.0f), m_lockedTargetID(0) // FUNCTION: SHH 0x10cf8780
{
}



// Has nothing to release beyond the base component.
TCamComAlignedMelee::~TCamComAlignedMelee() // FUNCTION: SHH 0x10cf8880
{
}




// Exposes no settings: the base component has none either.
void TCamComAlignedMelee::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cf88a0
{
	Parent::Prop_Serialize(pScriptDef);
}



// Reads the camera and focus offsets for near and far enemies, the exit offset and the near distance. The stick
// range and the rotation speeds are read as well, but nothing uses them.
void TCamComAlignedMelee::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10cf88c0
{
	formatter.XML_Element("OffsetNear", m_relativeOffsetNear, 0, "id");
	formatter.XML_Element("OffsetFar", m_relativeOffsetFar, 0, "id");
	formatter.XML_Element("TargetOffsetNear", m_targetOffsetNear, 0, "id");
	formatter.XML_Element("TargetOffsetFar", m_targetOffsetFar, 0, "id");
	formatter.XML_Element("StickAdjRange", m_stickOffset, 0, "id");
	formatter.XML_Element("OutOffset", m_outOffset, 0, "id");

	formatter.XML_Attr("NearDist", m_nearDist);




	formatter.XML_Attr("HorzRotSpeedDegPerSec", m_horzRotSpeedDegPerSec);
	formatter.XML_Attr("VertRotSpeedDegPerSec", m_vertRotSpeedDegPerSec);

	TCameraControlComponentBase::XML_Serialize(formatter);
}



// Blends the camera and focus offsets between their near and far values by the player's distance to the target,
// and adds the offset set by a script. Without a target, uses the last one; if that is gone, the offsets stay
// as they are.
void TCamComAlignedMelee::InterpRelOffsets() // FUNCTION: SHH 0x10cf89c0
{

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	IObject* pTargetObject = TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pTarget = rtti_cast<ICharacter>(pTargetObject);
	static int lastTargetID = 0;


	if (pTarget)
	{
		lastTargetID = pTarget->GetID();
	}
	else
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(lastTargetID, false));
	}


	if (!pTarget)
	{
		return;
	}
	m_farDist = pTarget->GetAI()->GetAttributes()->Get_InnerAttackZoneRadius();
	TVector v = pPlayer->Mtx_GetWorld().rl - pTarget->Mtx_GetWorld().rl;
	m_curDist = v.Length();
	m_curDistAlpha = (m_curDist - m_nearDist) / (m_farDist - m_nearDist);
	if (m_curDistAlpha < 0.0f) m_curDistAlpha = 0.0f;
	if (m_curDistAlpha > 1.0f) m_curDistAlpha = 1.0f;
	m_thisRelativeOffset = m_relativeOffsetNear * (1.0f - m_curDistAlpha) + m_relativeOffsetFar * m_curDistAlpha;
	m_thisTargetOffset = m_targetOffsetNear * (1.0f - m_curDistAlpha) + m_targetOffsetFar * m_curDistAlpha;
	if (m_scriptedOffsetInterpSecs != 0.0f)
	{
		float a = m_scriptedOffsetCurTime / m_scriptedOffsetInterpSecs;
		m_thisScriptedOffset = m_lastScriptedOffset * (1.0f - a) + m_scriptedOffset * a;
	}
	else
	{
		m_thisScriptedOffset = m_lastScriptedOffset;
	}
	m_thisRelativeOffset += m_thisScriptedOffset;
}

// Places the camera relative to the player, facing the locked target or else the present one, if it is alive.
void TCamComAlignedMelee::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10cf8e00 // MATCH-PENDING: R17, one code-free statement (line 139) at X360 _d lines 139-142 (no code there; owner ruling 2026-12-11)
{
	if (m_pOwner && !m_pOwner->m_bTriggered)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		InterpRelOffsets();
		if (0) {}
		IObject* pTargetObject = 0;
		if (m_lockedTargetID && (pTargetObject = TGO::GetObject(m_lockedTargetID, false)) != 0)
		{
			if (pTargetObject->m_health.current <= 0.0 || pTargetObject->m_health.isDead)
			{
				pTargetObject = 0;
			}
		}




		if (!pTargetObject)
		{
			pTargetObject = TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetTarget(), false);
		}

		ICharacter* pTarget = rtti_cast<ICharacter>(pTargetObject);

		if (pTarget)
		{
			m_playerToEnemy = pPlayer->Mtx_GetWorld().rl - pTarget->Mtx_GetWorld().rl;

			if (pTarget->m_health.current > 0.0)
			{
				modified.m_pos = pPlayer->Mtx_GetWorld() * m_thisRelativeOffset;
				modified.m_foc = pTarget->Mtx_GetWorld() * m_thisTargetOffset;
			}
		}

		if (m_scriptedOffsetInterpSecs != 0.0)
		{
			m_scriptedOffsetCurTime += modified.m_elapsed;
			if (m_scriptedOffsetCurTime > m_scriptedOffsetInterpSecs)
			{
				m_scriptedOffsetCurTime = 0.0f;
				m_scriptedOffsetInterpSecs = 0.0f;
				m_lastScriptedOffset = m_scriptedOffset;
				m_scriptedOffset.Zero();
			}
		}
	}
}


// Unlocks the target and starts from a script offset of zero.
void TCamComAlignedMelee::Trigger() // FUNCTION: SHH 0x10cf91b0
{

	m_horzOffsetDeg = m_vertOffsetDeg = 0.0f;
	m_lastScriptedOffset.Zero();
	m_lockedTargetID = 0;
}
void TCamComAlignedMelee::UnTrigger() // FUNCTION: SHH 0x10cf9230
{
	TCamComInterpPosOverride* pInterpPosOverrideComponent = rtti_cast<TCamComInterpPosOverride>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(0x1d));
	if (pInterpPosOverrideComponent)
	{


		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		ASSERT(pPlayer);

		TMatrix4 matPlayer = pPlayer->Mtx_GetWorld();

		TVector outOffsetXform;
		Matrix4TransformList(&outOffsetXform, &matPlayer, &m_outOffset, 1, sizeof(TVector));

		TVector foc = outOffsetXform;
		foc += matPlayer.rz * 100.0f;

		pInterpPosOverrideComponent->SetStartPosAndFoc(outOffsetXform, foc);
	}
}
void TCamComAlignedMelee::Move(const TVector& offset, float seconds) // FUNCTION: SHH 0x10cf9350
{
	if (m_scriptedOffsetInterpSecs != 0.0)
	{
		m_lastScriptedOffset = m_scriptedOffset;
	}
	m_scriptedOffset = offset;
	m_scriptedOffsetInterpSecs = seconds;
}
void TCamComAlignedMelee::LockTo(int objectID) // FUNCTION: SHH 0x10cf93d0
{
	m_lockedTargetID = objectID;
}
// Lets the camera follow the player's present target again.
void TCamComAlignedMelee::UnlockTarget() // FUNCTION: SHH 0x10cf93f0
{
	m_lockedTargetID = 0;
}



// Adds the distances, the near, far and blended offsets, the script offset and the target lock to the debug
// text.
void TCamComAlignedMelee::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cf9410
{
	dStrings.Add(TColorString(g_colorCyan, "    << ALIGNED MELEE >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      horz: %.3f vert: %.3f", m_horzOffsetDeg, m_vertOffsetDeg).GetBufPtr()));
	dStrings.Add(TColorString(g_colorWhite, TString("      near/far/cur dist: %.3f/%.3f/%.3f", m_nearDist, m_farDist, m_curDist)));
	dStrings.Add(TColorString(g_colorWhite, TString("      dist from Harry to enemy: <%.3f>", m_playerToEnemy.Length())));
	dStrings.Add(TColorString(g_colorWhite, TString("      dist prcnt near/far: %.3f", m_curDistAlpha * 100.0f)));
	dStrings.Add(TColorString(g_colorWhite, TString("      -----------------------------------")));
	dStrings.Add(TColorString(g_colorWhite, TString("      near offset: <%.3f %.3f %.3f>", m_relativeOffsetNear.x, m_relativeOffsetNear.y, m_relativeOffsetNear.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      far  offset: <%.3f %.3f %.3f>", m_relativeOffsetFar.x, m_relativeOffsetFar.y, m_relativeOffsetFar.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      blended offset: <%.3f/%.3f/%.3f>", m_thisRelativeOffset.x, m_thisRelativeOffset.y, m_thisRelativeOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      -----------------------------------")));
	dStrings.Add(TColorString(g_colorWhite, TString("      cur script offset: <%.3f/%.3f/%.3f>", m_thisScriptedOffset.x, m_thisScriptedOffset.y, m_thisScriptedOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      scripted offset time: %.3f", m_scriptedOffsetCurTime)));
	dStrings.Add(TColorString(g_colorWhite, TString("      last scripted offset: <%.3f/%.3f/%.3f>", m_lastScriptedOffset.x, m_lastScriptedOffset.y, m_lastScriptedOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      -----------------------------------")));
	dStrings.Add(TColorString(g_colorWhite, TString("      near targ offset: <%.3f %.3f %.3f>", m_targetOffsetNear.x, m_targetOffsetNear.y, m_targetOffsetNear.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      far  targ offset: <%.3f %.3f %.3f>", m_targetOffsetFar.x, m_targetOffsetFar.y, m_targetOffsetFar.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      blended target offset: <%.3f/%.3f/%.3f>", m_thisTargetOffset.x, m_thisTargetOffset.y, m_thisTargetOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      target locked: %c", m_lockedTargetID ? 'Y' : 'N')));
}







// FUNCTION: SHH 0x10cfb0d0 ??_GTCamComAlignedMelee@@UAEPAXI@Z // Body requires reconstruction. 

struct TRTTI;

// FUNCTION: SHH 0x10cfb110 ??$rtti_cast@UTCamComInterpPosOverride@@@@YAPAUTCamComInterpPosOverride@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10cfa660 static ValidateName

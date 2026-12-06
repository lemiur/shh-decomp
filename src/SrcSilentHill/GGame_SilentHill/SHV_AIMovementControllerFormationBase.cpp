#include "SHV_AIMovementControllerFormationBase.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "../../SrcCore/GCore/AISquad.h"
#include "../../SrcCore/GCore/AIMovement.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/IAIHint.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"

// GLOBAL: SHH 0x11debf00
TAIMovementControllerFormationBase::TSortRef_DotToAlignment TAIMovementControllerFormationBase::s_sortRef_DotToAlignment;

// GLOBAL: SHH 0x11debf10
TAIMovementControllerFormationBase::TSortRef_NearestToPoint TAIMovementControllerFormationBase::s_sortRef_NearestToPoint;
































TAIMovementControllerFormationBase::TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e06fb0
	: m_bIsActive(false), m_hFormationLeader(0), m_bPausingForStragglers(false),
	  m_fPausingForStragglersTime(0.0f), m_bWaitForStragglers(true)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	s_sortRef_DotToAlignment.pFormationInstance = this;
	s_sortRef_DotToAlignment.pFormationInstance = this; // The original repeats this assignment.
}
TAIMovementControllerFormationBase::~TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e070d0
{
}

























































void TAIMovementControllerFormationBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e07440
{
}

bool TAIMovementControllerFormationBase::IsValidParticipant(TAI* pAI, const TVector& vLeaderDest) // FUNCTION: SHH 0x10e07450
{
	if (!pAI->GetCharacter()->GetNearestFace().IsValid())
		return false;
	if (!pAI->GetMovement()->IsMoving())
		return false;
	TAIStateBase* pState = pAI->GetActiveState(static_cast<EAIState>(0));
	if (!pState || pState->GetStatus() != 0)
		return false;
	if (!TAITools::DistanceWithinThreshold(pAI, pAI->GetBrain()->Get_DestPos(), vLeaderDest, 48.0f))
		return false;
	IAIHint* pHint = pAI->GetBrain()->Get_DestinationHint();
	if (pHint && !pHint->AllowFormationsDuringTask())
		return false;
	return true;
}



























































bool TAIMovementControllerFormationBase::GetOccupiedSector(unsigned int hAI, short& iSector) const // FUNCTION: SHH 0x10e07590
{


	TArray<TFormationSector>::const_iterator it;
	int iIndex = -1;
	for (it = m_dFormationSectors.Begin(); it != m_dFormationSectors.End(); ++it)
	{
		++iIndex;
		const TFormationSector& sector = *it;
		if (sector.m_hOccupant == hAI)
		{
			iSector = static_cast<short>(iIndex);
			return true;
		}
	}

	return false;
}

unsigned int TAIMovementControllerFormationBase::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x10e07610
{
	TAISquad* pCurrentSquad = m_pAI->GetCurrentSquad();
	if (!pCurrentSquad || pCurrentSquad->GetNumSquadMembers() <= 1)
	{
		Reset();
		return 1;
	}

	TAIMovementControllerFormationBase* pLeader = GetActiveControllerForSquad(m_eController, pCurrentSquad, NULL);
	TAIMovementControllerFormationBase* pFormController = pLeader ? pLeader : this;
	if (m_conditionScript.ToUlong() != 0)
	{
		TScriptData_FormationAllowQuery query;
		query.m_allow = true;
		query.m_formationName = pFormController->m_conditionScriptArg;
		if (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(pFormController->m_conditionScript, &query) && !query.m_allow)
		{
			if (m_bIsActive)
				Reset();
			return 1;
		}
	}

	if (pLeader && pLeader != this)
		return EvaluateAsFollower(pCurrentSquad, pLeader);
	return EvaluateAsLeader(pCurrentSquad);
}



























































































































































































































































































































































































































































































bool TAIMovementControllerFormationBase::SectorIsBehindMember(unsigned int hLeader, short iSectorIndex, TAI* pAI) // FUNCTION: SHH 0x10e08dd0
{
	TFormationSector& sector = m_dFormationSectors.At(iSectorIndex);
	TVector vSectorCenter = GetSectorWorldPosition(hLeader, iSectorIndex, Center_Top);

	ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
	if (!pLeader)
	{
		return false;
	}



	const TVector& vLeaderPos = pLeader->Mtx_GetPosition();
	TVector vFormationToAI = m_formationMtx.rl - pAI->GetPosition();
	vFormationToAI.Normalize();
	TVector vSectorToAI = vSectorCenter - pAI->GetPosition();
	vSectorToAI.Normalize();

	if ((vFormationToAI ^ vSectorToAI) < 0.0f)
	{
		return true;
	}

	return false;
}











void TAIMovementControllerFormationBase::NotifyBypassed() // FUNCTION: SHH 0x10e08eb0
{
	Reset();
}




























































bool TAIMovementControllerFormationBase::VerifyBestLeader(TAI* pAI) // FUNCTION: SHH 0x10e09390
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (!pSquad)
	{
		return false;
	}
	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
	const TVector& vDest = pAI->GetBrain()->Get_DestPos();
	float fBestDist = FLT_MAX;
	TAI* pBestLeader = NULL;
	TAI* const* ppMember;
	for (ppMember = dSquadMembers.Begin(); ppMember != dSquadMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (!pMember->GetCharacter()->m_hackInitialized)
			return false;
		if (!IsValidParticipant(pMember, vDest))
			continue;
		if (m_dFormationSectors.At(0).IsSet(0x20) && pMember != pSquad->GetSquadLeader()) // NOTE: the flag name is not recorded.
			continue;
		float fDist = pMember->GetBrain()->Get_DistanceToDest();
		if (fDist < fBestDist)
		{
			fBestDist = fDist;
			pBestLeader = pMember;
		}
	}
	if (pBestLeader != pAI)
		return false;
	m_hFormationLeader = TAITools::GetAIObjectID(pAI);
	return true;
}
TVector TAIMovementControllerFormationBase::FormationLocalToWorld(unsigned int hRelativeTo, const TVector& vLocal) const // FUNCTION: SHH 0x10e09510
{
	const TMatrix4& mtx = GetFormationAlignmentMatrix(hRelativeTo);
	TVector vWorld = mtx * vLocal;
	return vWorld;
}
TVector TAIMovementControllerFormationBase::GetSectorWorldPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e095a0
{
	ASSERT(hRelativeTo);



	return FormationLocalToWorld(hRelativeTo, GetSectorLocalPosition(hRelativeTo, iSector, ePos));
}


TVector TAIMovementControllerFormationBase::GetSectorLocalPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e09620
{




	TFormationSector sector = m_dFormationSectors.At(iSector);
	const TVector& vCenter = sector.m_vCenter;
	float fWidth = sector.m_fSectorWidth;
	float fLength = sector.m_fSectorLength;
	float fXOffset;
	float fZOffset;
	switch (ePos)
	{
	case Corner_TopLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_TopRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_BottomLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Corner_BottomRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Center:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z;
		break;
	case Center_Top:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Center_Bottom:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	}

	return TVector(fXOffset, 0.0f, fZOffset);
}










TAIMovementControllerFormationBase* TAIMovementControllerFormationBase::GetActiveControllerForSquad(EAIMovementController eController, TAISquad* pSquad, TAI* pIgnoreAI) // FUNCTION: SHH 0x10e098a0
{
	if (!pSquad)
	{
		return NULL;
	}

	const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();


	for (TAI* const* ppMember = dMembers.Begin(); ppMember != dMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (pMember && pMember != pIgnoreAI)
		{




			TAIMovementControllerFormationBase* pController = static_cast<TAIMovementControllerFormationBase*>(pMember->GetMovement()->GetMovementController(eController));


			if (pController && pController->IsActive())
				return pController;
		}
	}



	return NULL;
}










bool TAIMovementControllerFormationBase::IsInFormation(TAI* pAI, EAIMovementController eController) // FUNCTION: SHH 0x10e09940
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (pSquad)
	{
		TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(eController, pSquad, NULL);

		if (pController && pController->m_dCharactersInFormation.Contains(TAITools::GetAIObjectID(pAI)))
		{
			return true;
		}
	}

	return false;
}










void TAIMovementControllerFormationBase::Reset() // FUNCTION: SHH 0x10e099b0
{
	ResetConfiguration();
	m_bIsActive = false;
	m_formationMtx.Identity();
}








void TAIMovementControllerFormationBase::ResetConfiguration() // FUNCTION: SHH 0x10e099e0
{


	for (unsigned short i = 0; i < m_dFormationSectors.Length(); ++i)

		m_dFormationSectors.At(i).m_hOccupant = 0;




	for (short j = 0; j < m_dCharactersInFormation.Length(); ++j)
	{
		unsigned int hAI = m_dCharactersInFormation.At(j);
		if (hAI)
		{
			ICharacter* pCharacter = TAITools::FastCharacterCast(hAI);
			if (pCharacter && pCharacter->IsAIControlled())

				pCharacter->GetAI()->GetBrain()->Set_InvalidatePath(true);
		}
	}


	m_dCharactersInFormation.Clear();
}


































































































































































inline bool TAIMovementControllerFormationBase::GetOccupiedSector(TAI* pAI, short& iSector) const
{
	unsigned int hAI = TAITools::GetAIObjectID(pAI);
	return GetOccupiedSector(hAI, iSector);
}
void TAIMovementControllerFormationBase::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10e0a000
{
	short iSector;
	TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, pAI->GetCurrentSquad(), NULL);
	if (pController)
	{
		if (pController->GetOccupiedSector(pAI, iSector))
		{
			text.Add(TString("Leader: %d", pController->GetFormationLeader()));
			text.Add(TString("Assigned to Sector: %d", iSector));
			if (pController->IsPausingForStragglers())
			{
				text.Add(TString("Pausing for Stragglers..."));
			}
		}
	}
}
int TAIMovementControllerFormationBase::ParticipantSort_NearestToPoint(TAI* const* ppParticipant1, TAI* const* ppParticipant2) // FUNCTION: SHH 0x10e0aa20
{
	ASSERT(ppParticipant1 && ppParticipant2);

	TVector vPos1 = (*ppParticipant1)->GetPosition();
	TVector vPos2 = (*ppParticipant2)->GetPosition();



	vPos1 += s_sortRef_NearestToPoint.vShiftDelta;
	vPos2 += s_sortRef_NearestToPoint.vShiftDelta;



	float fDistSq1 = (s_sortRef_NearestToPoint.vPointWorld - vPos1).LengthSquared();
	float fDistSq2 = (s_sortRef_NearestToPoint.vPointWorld - vPos2).LengthSquared();

	if (fDistSq1 < fDistSq2)
		return -1;
	else
		return 1;
}

// FUNCTION: SHH 0x10e0ba40 ??_ETAIMovementControllerFormationBase@@UAEPAXI@Z
// FUNCTION: SHH 0x10e0ba80 ??1TScriptData_FormationAllowQuery@@QAE@XZ

// FUNCTION: SHH 0x10e0bc80 ?Sort@?$TArray@PAUTAI@@@@QAEXP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0bf60 ?Sort@?$TArray@G@@QAEXP6AHPBG0@Z@Z
// FUNCTION: SHH 0x10e0bfd0 ?Sort@?$TArray@PAUTAI@@@@QAEXHHP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0c2c0 ?Sort@?$TArray@G@@QAEXHHP6AHPBG0@Z@Z

template void TArray<TAI*>::Sort(int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int (__cdecl*)(unsigned short const*, unsigned short const*));
template void TArray<TAI*>::Sort(int, int, int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int, int, int (__cdecl*)(unsigned short const*, unsigned short const*));

// FUNCTION: SHH 0x10e0bcb0 ??0?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAE@XZ
template TArray<TAIMovementControllerFormationBase::TFormationSector>::TArray();
// FUNCTION: SHH 0x10e0bd30 ??1?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAE@XZ
template TArray<TAIMovementControllerFormationBase::TFormationSector>::~TArray();
// FUNCTION: SHH 0x10e0be40 ?OnHeapSwitch@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::OnHeapSwitch();
// FUNCTION: SHH 0x10e0be80 ?OnHeapReset@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::OnHeapReset();
// FUNCTION: SHH 0x10e0c0e0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAEAAUTFormationSector@TAIMovementControllerFormationBase@@H@Z
template TAIMovementControllerFormationBase::TFormationSector& TArray<TAIMovementControllerFormationBase::TFormationSector>::At(int);
// FUNCTION: SHH 0x10e0c1d0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBEABUTFormationSector@TAIMovementControllerFormationBase@@H@Z
template TAIMovementControllerFormationBase::TFormationSector const& TArray<TAIMovementControllerFormationBase::TFormationSector>::At(int)const ;
// FUNCTION: SHH 0x10e0bf90 ??_E?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEPAXI@Z

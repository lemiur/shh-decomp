#include "SHV_AIMovementControllerFormationBase.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "../../SrcCore/GCore/AISquad.h"
#include "../../SrcCore/GCore/AIMovement.h"
#include "../../SrcCore/GCore/AITools.h"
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


































































bool TAIMovementControllerFormationBase::VerifyBestLeader(TAI* pAI) // STUB: SHH 0x10e09390 // TFormationSector::IsSet compiles to neg/sbb here; retail tests 0 < (m_flags & flag). Local slots also differ.
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (!pSquad)
	{
		return false;
	}





	const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();
	const TVector& vLeaderDest = pAI->GetBrain()->Get_DestPos();
	float fBestDist = FLT_MAX;

	TAI* pBestLeader = NULL;





	for (TAI* const* ppMember = dMembers.Begin(); ppMember != dMembers.End(); ++ppMember)
	{





		TAI* pMember = *ppMember;
		if (!pMember->GetCharacter()->m_hackInitialized)
			return false;




		if (!IsValidParticipant(pMember, vLeaderDest))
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

// FUNCTION: SHH 0x10e0ba40 ??_ETAIMovementControllerFormationBase@@UAEPAXI@Z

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

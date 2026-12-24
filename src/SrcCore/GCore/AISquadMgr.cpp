#include "XMLHeader.h"
#include "AISquadMgr.h"
#include "StdDynArray.hpp"
#include "AISquad.h"
#include "AITools.h"
#include "StdTimer.h"
#include "AIDatabase.h"
#include "AIAttributes.h"
#include "AI.h"
#include "ICharacter.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

























// Starts without squads; they are regrouped once per second.
TAISquadMgr::TAISquadMgr() // FUNCTION: SHH 0x106e3a80
{
	m_nNumSquads = 0;
	m_iNextSquadToUpdate = 0;
	m_fSquadRegenRate = 1.0f;
	m_fNextSquadRegenTime = 0.0f;
}
// Deletes all squads.
TAISquadMgr::~TAISquadMgr() // FUNCTION: SHH 0x106e3b10
{
	DeleteSquads();
}
// Deletes all squads and starts the timing over.
void TAISquadMgr::DeleteSquads() // FUNCTION: SHH 0x106e3b80
{
	for (TAISquad** unk1 = m_dSquads.Begin(); unk1 != m_dSquads.End(); unk1++)
	{
		TAISquad* unk2 = *unk1;
		if (unk2)
		{
			delete unk2;
		}
	}
	m_dSquads.Clear();
	m_nNumSquads = 0;
	m_fNextSquadRegenTime = 0.0f;
	m_fSquadRegenRate = 1.0f;
	m_iNextSquadToUpdate = 0;
}

// Deletes the squads that are left from the last map or game.
void TAISquadMgr::Initialize() // FUNCTION: SHH 0x106e3c40
{
	DeleteSquads();
}
// Updates squads until one has done real work, and regroups them every second while none is busy.
void TAISquadMgr::Update() // FUNCTION: SHH 0x106e3c60
{
	unsigned int iSquad;
	TAISquad* pSquad;























	for (iSquad = m_iNextSquadToUpdate; iSquad < m_nNumSquads; ++iSquad)
	{
		pSquad = m_dSquads[m_iNextSquadToUpdate++];

		if (m_iNextSquadToUpdate >= m_nNumSquads)
		{
			m_iNextSquadToUpdate = 0;
		}

		if (pSquad && pSquad->Update())
		{
			break;
		}
	}

	if (m_iNextSquadToUpdate >= m_nNumSquads)
	{
		m_iNextSquadToUpdate = 0;
	}





	if (TAITools::GetElapsedTime() > m_fNextSquadRegenTime)
	{
		for (iSquad = 0; iSquad < m_nNumSquads; ++iSquad)
		{
			pSquad = m_dSquads.At(iSquad);
			if (pSquad->IsSquadEngaged() || !pSquad->SquadCompletedUpdate())
			{
				return;
			}
		}




		TTimerManager::PushTimer(__FILE__, __LINE__, "_RegenSquads");
		GenerateSquads();
		TTimerManager::PopTimer(__FILE__, __LINE__);
		m_fNextSquadRegenTime = TAITools::GetElapsedTime() + m_fSquadRegenRate;
	}

}
// Returns the squad in use with this ID, or NULL.
TAISquad* TAISquadMgr::FindSquad(unsigned int squadID) // FUNCTION: SHH 0x106e3db0
{
	TAISquad* unk2;
	unsigned int unk1;
	for (unk1 = 0; unk1 < m_nNumSquads; unk1++)
	{
		unk2 = m_dSquads.At(unk1);
		if (unk2)
		{
			if (unk2->GetSquadID() == squadID)
			{
				return unk2;
			}
		}
	}
	return 0;
}
















// Divides the AI characters into new squads. AIs that like each other and touch the squad's area share a squad;
// one that fits into two merges them. The areas only grow during a level, so distant AIs can join too. Dead or
// ghosted characters, those with senses off and those that can't join squads are left out. In armageddon mode
// there are no squads.
void TAISquadMgr::GenerateSquads() // FUNCTION: SHH 0x106e3e10
{
	float fSquadBoundWidth = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fSquadBoundWidth;
	float fSquadBoundHeight = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fSquadBoundHeight;

	TBoundBox aiSquadBound(
		TVector(-fSquadBoundWidth * 0.5, 0.0f, -fSquadBoundWidth * 0.5),
		TVector(fSquadBoundWidth * 0.5, fSquadBoundHeight, fSquadBoundWidth * 0.5)
	);

	TArray<IObject*> dCharacters;
	IObject::Object_QueryList(dCharacters, ICharacter::GetClassScriptDef(), true);

	ICharacter* pCharacter;
	TAI* pAI;

	m_nNumSquads = 0;

	for (unsigned int iChar = 0; iChar < (unsigned int)dCharacters.Length(); iChar++)
	{
		pCharacter = static_cast<ICharacter*>(dCharacters[iChar]);
		if (pCharacter->Ghosted() || pCharacter->WaitingForDeletion() || TAITools::CharacterIsDead(pCharacter))
		{
			continue;
		}

		if (!pCharacter->IsAIControlled())
		{
			continue;
		}

		pAI = pCharacter->GetAI();
		if (!pAI)
		{
			continue;
		}

		if (!pAI->GetAttributes()->Get_CanJoinSquads())
		{
			continue;
		}

		if (IStandard->base.pIF->pDynamicParams->armageddon)
		{
			continue;
		}

		if (!pAI->GetBrain()->Get_SensesOn())
		{
			continue;
		}

		if (pAI->GetBrain()->Get_ActivitySetID() == -1)
		{
			continue;
		}

		if (pAI->GetAttributes()->HasNoActivities())
		{
			continue;
		}

		aiSquadBound.m_vMin += pAI->GetPosition();
		aiSquadBound.m_vMax += pAI->GetPosition();

		unsigned int squadID = -1;

		for (unsigned int iSquad = 0; iSquad < m_nNumSquads; iSquad++)
		{
			TAISquad* pSquad = m_dSquads[iSquad];
			if (!pSquad || pSquad->GetSquadID() == -1)
			{
				continue;
			}

			if (pSquad->GetCharClass() == CHARCLASS_INVALID)
			{
				continue;
			}

			if (pAI->GetAttributes()->Get_CharacterStance(pSquad->GetCharClass()) != STANCE_Like)
			{
				continue;
			}

			if (pSquad->GetNumSquadMembers() > 0)
			{
				bool bBadStance = false;
				const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
				for (unsigned int iMember = 0; iMember < (unsigned int)dSquadMembers.Length(); iMember++)
				{
					if (dSquadMembers[iMember]->GetAttributes()->Get_CharacterStance(pAI->GetAttributes()->Get_CharClass()) != STANCE_Like)
					{
						bBadStance = true;
						break;
					}
				}
				if (bBadStance)
				{
					continue;
				}
			}

			if (pSquad->OverlapsSquad(aiSquadBound))
			{
				if (squadID == -1)
				{
					pSquad->AddSquadMember(pAI, aiSquadBound);
					squadID = pSquad->GetSquadID();
				}
				else
				{
					TAISquad* pMergeIntoSquad = FindSquad(squadID);
					if (pMergeIntoSquad)
					{
						pMergeIntoSquad->MergeSquad(pSquad);
					}
				}
			}
		}

		if (squadID == -1)
		{
			if ((unsigned int)m_dSquads.Length() == m_nNumSquads)
			{
				m_dSquads.Add(TAISquad::AllocateSquad());
			}

			TAISquad* pNewSquad = m_dSquads[m_nNumSquads];
			pNewSquad->Initialize(m_nNumSquads, pAI->GetAttributes()->Get_CharClass());
			pNewSquad->AddSquadMember(pAI, aiSquadBound);
			m_nNumSquads++;
		}

		aiSquadBound.m_vMin -= pAI->GetPosition();
		aiSquadBound.m_vMax -= pAI->GetPosition();
	}

	for (unsigned int iSquad = 0; iSquad < m_nNumSquads; iSquad++)
	{
		TAISquad* pSquad = m_dSquads[iSquad];
		if (pSquad)
		{
			pSquad->InitActivities();
		}
	}
}












































































































































































// Returns the ID of the squad that this AI belongs to, or -1. Squads left over from an earlier grouping are
// searched too, after the ones in use.
unsigned int TAISquadMgr::GetSquadID(TAI* pAI) const // FUNCTION: SHH 0x106e47f0
{
	for (int i = 0; i < m_dSquads.Length(); i++)
	{
		TAISquad* pSquad = m_dSquads.At(i);
		if (pSquad->IsSquadMember(pAI))
		{
			return pSquad->GetSquadID();
		}
	}
	return -1;
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106e4be0 ??_ETAISquadMgr@@UAEPAXI@Z

// FUNCTION: SHH 0x106e4ce0 ??0?$TArray@PAUTAISquad@@@@QAE@XZ

// FUNCTION: SHH 0x106e4d60 ??1?$TArray@PAUTAISquad@@@@UAE@XZ

// FUNCTION: SHH 0x106e4e50 ?Clear@?$TArray@PAUTAISquad@@@@QAEXXZ

// FUNCTION: SHH 0x106e4ed0 ?OnHeapSwitch@?$TArray@PAUTAISquad@@@@UAEXXZ

// FUNCTION: SHH 0x106e4f10 ?OnHeapReset@?$TArray@PAUTAISquad@@@@UAEXXZ

// FUNCTION: SHH 0x106e4fd0 ?Add@?$TArray@PAUTAISquad@@@@QAEHABQAUTAISquad@@@Z

// FUNCTION: SHH 0x106e5130 ??_G?$TArray@PAUTAISquad@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106e5170 ?At@?$TArray@PAUTAISquad@@@@QAEAAPAUTAISquad@@H@Z

// FUNCTION: SHH 0x106e5260 ?At@?$TArray@PAUTAISquad@@@@QBEABQAUTAISquad@@H@Z

// FUNCTION: SHH 0x106e5350 ?Expand@?$TArray@PAUTAISquad@@@@AAEXH@Z

// FUNCTION: SHH 0x106e53f0 ?MoveToNewBuffer@?$TArray@PAUTAISquad@@@@AAEXXZ

// FUNCTION: SHH 0x106e54a0 ?SetAllocLength@?$TArray@PAUTAISquad@@@@QAEXH@Z

// FUNCTION: SHH 0x106e5650 ?Allocate@?$TArray@PAUTAISquad@@@@CAPAPAUTAISquad@@H@Z

// FUNCTION: SHH 0x106e56a0 ?Erase@?$TArray@PAUTAISquad@@@@QAEXPAPAUTAISquad@@0@Z


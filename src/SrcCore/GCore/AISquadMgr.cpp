#include "AISquadMgr.h"
#include "StdDynArray.hpp"
#include "AISquad.h"
#include "AITools.h"
#include "StdTimer.h"

































TAISquadMgr::TAISquadMgr() // FUNCTION: SHH 0x106e3a80
{
	m_nNumSquads = 0;
	m_iNextSquadToUpdate = 0;
	m_fSquadRegenRate = 1.0f;
	m_fNextSquadRegenTime = 0.0f;
}

TAISquadMgr::~TAISquadMgr() // FUNCTION: SHH 0x106e3b10
{
	DeleteSquads();
}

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


void TAISquadMgr::Initialize() // FUNCTION: SHH 0x106e3c40
{
	DeleteSquads();
}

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




















void TAISquadMgr::GenerateSquads() // STUB: SHH 0x106e3e10
{
	// Not yet reconstructed.
}














































































































































































unsigned int TAISquadMgr::GetSquadID(TAI* pAI) const // STUB: SHH 0x106e47f0
{
	for (int unk1 = 0; unk1 < m_dSquads.Length(); unk1++)
	{
		TAISquad* unk2 = m_dSquads.At(unk1);
		if (unk2->GetSquadMembers().Contains(pAI))
		{
			return unk2->GetSquadID();
		}
	}
	return -1;
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106e4be0 ??_ETAISquadMgr@@UAEPAXI@Z

// FUNCTION: SHH 0x106e4ce0 ??0?$TArray@PAUTAISquad@@@@QAE@XZ
template TArray<TAISquad*>::TArray();
// FUNCTION: SHH 0x106e4d60 ??1?$TArray@PAUTAISquad@@@@UAE@XZ
template TArray<TAISquad*>::~TArray();
// FUNCTION: SHH 0x106e4e50 ?Clear@?$TArray@PAUTAISquad@@@@QAEXXZ
template void TArray<TAISquad*>::Clear();
// FUNCTION: SHH 0x106e4ed0 ?OnHeapSwitch@?$TArray@PAUTAISquad@@@@UAEXXZ
template void TArray<TAISquad*>::OnHeapSwitch();
// FUNCTION: SHH 0x106e4f10 ?OnHeapReset@?$TArray@PAUTAISquad@@@@UAEXXZ
template void TArray<TAISquad*>::OnHeapReset();
// FUNCTION: SHH 0x106e4fd0 ?Add@?$TArray@PAUTAISquad@@@@QAEHABQAUTAISquad@@@Z
template int TArray<TAISquad*>::Add(TAISquad* const&);
// FUNCTION: SHH 0x106e5130 ??_G?$TArray@PAUTAISquad@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106e5170 ?At@?$TArray@PAUTAISquad@@@@QAEAAPAUTAISquad@@H@Z
template TAISquad*& TArray<TAISquad*>::At(int);
// FUNCTION: SHH 0x106e5260 ?At@?$TArray@PAUTAISquad@@@@QBEABQAUTAISquad@@H@Z
template TAISquad* const& TArray<TAISquad*>::At(int)const ;
// FUNCTION: SHH 0x106e5350 ?Expand@?$TArray@PAUTAISquad@@@@AAEXH@Z
template void TArray<TAISquad*>::Expand(int);
// FUNCTION: SHH 0x106e53f0 ?MoveToNewBuffer@?$TArray@PAUTAISquad@@@@AAEXXZ
template void TArray<TAISquad*>::MoveToNewBuffer();
// FUNCTION: SHH 0x106e54a0 ?SetAllocLength@?$TArray@PAUTAISquad@@@@QAEXH@Z
template void TArray<TAISquad*>::SetAllocLength(int);
// FUNCTION: SHH 0x106e5650 ?Allocate@?$TArray@PAUTAISquad@@@@CAPAPAUTAISquad@@H@Z
template TAISquad** TArray<TAISquad*>::Allocate(int);
// FUNCTION: SHH 0x106e56a0 ?Erase@?$TArray@PAUTAISquad@@@@QAEXPAPAUTAISquad@@0@Z
template void TArray<TAISquad*>::Erase(TAISquad**, TAISquad**);

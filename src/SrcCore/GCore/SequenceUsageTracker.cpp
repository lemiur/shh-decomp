#include "StdDynArray.hpp"
#include "Slayer/standard/StdHashString.h"
#include "SequenceUsageTracker.h"
#include "StdFileName.h"
#include "StdAssert.h"
#include "ICharacter.h"
#include "TMeshInfo.h"
#include "StdSimple.h"
// include: c:\slayer\PC












TSequenceUsageTracker::TSequenceUsageTracker() : m_hMesh(false) // FUNCTION: SHH 0x1024f350
{
	m_pCurrent = 0;
}

TSequenceUsageTracker::~TSequenceUsageTracker() // FUNCTION: SHH 0x1024f3c0
{
	TArray<TSequenceUsageForMesh*> dData;
	m_hMesh.AccumulateData(dData);
	ClearAndDelete(dData);
}
void TSequenceUsageTracker::Mesh_Begin(const ICharacter* pCharacter) // FUNCTION: SHH 0x1024f470
{
	char scriptName[64];
	StrCpy(scriptName, pCharacter->pBaseInformation->m_ScriptName);
	TOpCharArray::ToLower(scriptName);

	char filename[128];
	StrCpy(filename, "Chars\\");
	StrCat(filename, pCharacter->pBaseInformation->Get_MeshName(pCharacter->m_MeshIdentifier, false));

	m_pCurrent = m_hMesh.Find(filename);
	if (!m_pCurrent)
	{
		m_pCurrent = new TSequenceUsageForMesh;
		m_pCurrent->m_count = 0;
		StrCpy(m_pCurrent->m_scriptName, scriptName);
		StrCpy(m_pCurrent->m_filename, filename);
		m_pCurrent->m_requiresCombat = false;
		m_hMesh.Insert(m_pCurrent->m_filename, m_pCurrent);
	}
	else
		ASSERTMSG(!StrCmp(m_pCurrent->m_scriptName, scriptName), TErrorString("You are binding the same mesh (%s) to two different scripts (%s and %s)!", filename, scriptName, m_pCurrent->m_scriptName));
}
void TSequenceUsageTracker::Mesh_InsertSequence(const char* pName) // FUNCTION: SHH 0x1024f6c0
{
	ASSERT(m_pCurrent);
	unsigned int tmp;
	if (!m_pCurrent->m_hUsed.Find(tmp, pName))
	{
		m_pCurrent->m_hUsed.Insert(pName, 1);
		++m_pCurrent->m_count;
	}
}
void TSequenceUsageTracker::Mesh_RequireCombatAnims() // FUNCTION: SHH 0x1024f750
{
	m_pCurrent->m_requiresCombat = true;
}
void TSequenceUsageTracker::Mesh_End() // FUNCTION: SHH 0x1024f770
{
	m_pCurrent = 0;
}


void TSequenceUsageTracker::GetDataForScript(TArray<THashString<unsigned int, 53>*>& dData, const char* pScriptName, bool& requiresCombat) // FUNCTION: SHH 0x1024f790
{
	requiresCombat = false;

	TArray<TSequenceUsageForMesh*> dAll;
	m_hMesh.AccumulateData(dAll);

	TString compare(pScriptName);
	compare.ToLower();
	for (int i = 0; i < dAll.Length(); ++i)
	{
		if (compare == dAll[i]->m_scriptName)
		{
			if (dAll[i]->m_requiresCombat)
				requiresCombat = true;

			dData.Add(&dAll[i]->m_hUsed);
		}
	}
}

THashString<unsigned int, 53>* TSequenceUsageTracker::GetDataForMesh(const TFileName& filename) // FUNCTION: SHH 0x1024f8f0
{
	TSequenceUsageForMesh* pMesh = m_hMesh.Find(filename.GetFilePath(KEEP_EXT));
	if (!pMesh)
		return 0;

	return &pMesh->m_hUsed;
}

void TSequenceUsageTracker::GetAllScripts(TArray<const char*>& dScripts) const // FUNCTION: SHH 0x1024f930
{
	dScripts.Clear();

	TArray<TSequenceUsageForMesh*> dTemp;
	m_hMesh.AccumulateData(dTemp);

	for (int i = 0; i < dTemp.Length(); ++i)
	{
		bool found = false;
		for (int j = 0; j < dScripts.Length(); ++j)
		{
			if (StrICmp(dScripts[j], dTemp[i]->m_scriptName) == 0)
			{
				found = true;
				break;
			}
		}

		if (!found)
			dScripts.Add(dTemp[i]->m_scriptName);
	}
}

// FUNCTION: SHH 0x10250290 ??_E?$THashString@I$0DF@@@UAEPAXI@Z
// FUNCTION: SHH 0x102502d0 ??1?$THashString@I$0DF@@@UAE@XZ
// FUNCTION: SHH 0x102503d0 ?HashKey@?$THashString@I$0DF@@@QBEIPBD@Z
// FUNCTION: SHH 0x102504a0 ?Clear@?$THashString@I$0DF@@@QAEXXZ
// FUNCTION: SHH 0x10250e50 ?Add@?$TArray@PAU?$THashString@I$0DF@@@@@QAEHABQAU?$THashString@I$0DF@@@@Z
// FUNCTION: SHH 0x102512b0 ?Expand@?$TArray@PAU?$THashString@I$0DF@@@@@AAEXH@Z
// FUNCTION: SHH 0x10251350 ?MoveToNewBuffer@?$TArray@PAU?$THashString@I$0DF@@@@@AAEXXZ
// FUNCTION: SHH 0x10251600 ?SetAllocLength@?$TArray@PAU?$THashString@I$0DF@@@@@QAEXH@Z
// FUNCTION: SHH 0x102517b0 ?Allocate@?$TArray@PAU?$THashString@I$0DF@@@@@CAPAPAU?$THashString@I$0DF@@@H@Z
// FUNCTION: SHH 0x102518e0 ?Erase@?$TArray@PAU?$THashString@I$0DF@@@@@QAEXPAPAU?$THashString@I$0DF@@@0@Z

template THashString<unsigned int, 53>::~THashString();
template unsigned int THashString<unsigned int, 53>::HashKey(char const*)const ;
template void THashString<unsigned int, 53>::Clear();
template int TArray<THashString<unsigned int, 53>*>::Add(THashString<unsigned int, 53>* const&);
template void TArray<THashString<unsigned int, 53>*>::Expand(int);
template void TArray<THashString<unsigned int, 53>*>::MoveToNewBuffer();
template void TArray<THashString<unsigned int, 53>*>::SetAllocLength(int);
template THashString<unsigned int, 53>** TArray<THashString<unsigned int, 53>*>::Allocate(int);
template void TArray<THashString<unsigned int, 53>*>::Erase(THashString<unsigned int, 53>**, THashString<unsigned int, 53>**);

// FUNCTION: SHH 0x1024ff80 ??1?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@UAE@XZ
template THashString<TSequenceUsageTracker::TSequenceUsageForMesh*, 17>::~THashString();
// FUNCTION: SHH 0x10250030 ?Find@?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@QBEPAUTSequenceUsageForMesh@TSequenceUsageTracker@@PBD@Z
template TSequenceUsageTracker::TSequenceUsageForMesh* THashString<TSequenceUsageTracker::TSequenceUsageForMesh*, 17>::Find(char const*)const ;
// FUNCTION: SHH 0x102505f0 ?HashKey@?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@QBEIPBD@Z
template unsigned int THashString<TSequenceUsageTracker::TSequenceUsageForMesh*, 17>::HashKey(char const*)const ;
// FUNCTION: SHH 0x102506c0 ?Clear@?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@QAEXXZ
template void THashString<TSequenceUsageTracker::TSequenceUsageForMesh*, 17>::Clear();
// FUNCTION: SHH 0x10250800 ??1?$THashAllocator@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAE@XZ
template THashAllocator<TSequenceUsageTracker::TSequenceUsageForMesh*>::~THashAllocator();
// FUNCTION: SHH 0x10250920 ?Free@?$THashAllocator@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEPAU?$THashNode@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@PAU2@@Z
template THashNode<TSequenceUsageTracker::TSequenceUsageForMesh*>* THashAllocator<TSequenceUsageTracker::TSequenceUsageForMesh*>::Free(THashNode<TSequenceUsageTracker::TSequenceUsageForMesh*>*);
// FUNCTION: SHH 0x102509a0 ??0?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAE@XZ
template TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::TArray();
// FUNCTION: SHH 0x10250a20 ??1?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@UAE@XZ
template TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::~TArray();
// FUNCTION: SHH 0x10250b10 ?OnHeapSwitch@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@UAEXXZ
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x10250b50 ?OnHeapReset@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@UAEXXZ
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::OnHeapReset();
// FUNCTION: SHH 0x10250c10 ?Add@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEHABQAUTSequenceUsageForMesh@TSequenceUsageTracker@@@Z
template int TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::Add(TSequenceUsageTracker::TSequenceUsageForMesh* const&);
// FUNCTION: SHH 0x10250ff0 ?Clear@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEXXZ
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::Clear();
// FUNCTION: SHH 0x10251070 ?At@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEAAPAUTSequenceUsageForMesh@TSequenceUsageTracker@@H@Z
template TSequenceUsageTracker::TSequenceUsageForMesh*& TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::At(int);
// FUNCTION: SHH 0x10251160 ?Expand@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@AAEXH@Z
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::Expand(int);
// FUNCTION: SHH 0x10251200 ?MoveToNewBuffer@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@AAEXXZ
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10251400 ?SetAllocLength@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEXH@Z
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::SetAllocLength(int);
// FUNCTION: SHH 0x102515b0 ?Allocate@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@CAPAPAUTSequenceUsageForMesh@TSequenceUsageTracker@@H@Z
template TSequenceUsageTracker::TSequenceUsageForMesh** TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::Allocate(int);
// FUNCTION: SHH 0x10251800 ?Erase@?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEXPAPAUTSequenceUsageForMesh@TSequenceUsageTracker@@0@Z
template void TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>::Erase(TSequenceUsageTracker::TSequenceUsageForMesh**, TSequenceUsageTracker::TSequenceUsageForMesh**);

// FUNCTION: SHH 0x10250390 ??_G?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@UAEPAXI@Z
// FUNCTION: SHH 0x10250fb0 ??_E?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@UAEPAXI@Z

// STUB: SHH 0x10250d70 ??$ClearAndDelete@U?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@@@YAXAAU?$TArray@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@@Z // The inline iterator and delete temporaries use different stack slots.
template void ClearAndDelete<TArray<TSequenceUsageTracker::TSequenceUsageForMesh*> >(TArray<TSequenceUsageTracker::TSequenceUsageForMesh*>&);

// FUNCTION: SHH 0x1024fd00 ?Find@?$THashString@I$0DF@@@QBE_NAAIPBD@Z
// FUNCTION: SHH 0x1024fdc0 ?Insert@?$THashString@I$0DF@@@QAEXPBDI@Z

// FUNCTION: SHH 0x1024fc70 ??0TSequenceUsageForMesh@TSequenceUsageTracker@@QAE@XZ
// FUNCTION: SHH 0x102500e0 ?Insert@?$THashString@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@$0BB@@@QAEXPBDPAUTSequenceUsageForMesh@TSequenceUsageTracker@@@Z
// FUNCTION: SHH 0x10250860 ?Allocate@?$THashAllocator@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@QAEPAU?$THashNode@PAUTSequenceUsageForMesh@TSequenceUsageTracker@@@@XZ

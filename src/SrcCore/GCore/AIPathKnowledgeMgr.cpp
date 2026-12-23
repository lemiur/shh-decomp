#include "AIPathKnowledgeMgr.h"
#include "StdDynArray.hpp"



























// Starts with nothing remembered and no cached path.
TAIPathKnowledgeMgr::TAIPathKnowledgeMgr() : m_pAI(0), m_nCachedPathStart(-1), m_nCachedPathEnd(-1) // FUNCTION: SHH 0x106acce0
{

}
// Has nothing to release beyond the members.
TAIPathKnowledgeMgr::~TAIPathKnowledgeMgr() // FUNCTION: SHH 0x106acd70
{

}








// Attaches to the AI whose path results are remembered. Returns false if pAI is NULL.
bool TAIPathKnowledgeMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x106acdf0
{
	m_pAI = pAI;
	if (!m_pAI)
		return false;
	return true;




}








// Remembers whether a path of this type exists between two nodes, which saves later searches.
void TAIPathKnowledgeMgr::RegisterPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType, EAIPathResult ePathResult) // FUNCTION: SHH 0x106ace20
{
	unsigned int nHash = GetPairHash(nStartNodeID, nEndNodeID, ePathType);
	m_dCacheMap.Set(nHash, ePathResult);






}








// Returns the remembered result of a path search between two nodes, or PATHRESULT_INVALID if it isn't known.
EAIPathResult TAIPathKnowledgeMgr::GetPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType) // FUNCTION: SHH 0x106ace60
{
	unsigned int nHash = GetPairHash(nStartNodeID, nEndNodeID, ePathType);
	EAIPathResult eResult;
	if (!m_dCacheMap.Get(nHash, eResult))
		return PATHRESULT_INVALID;
	return eResult;







}








// Forgets all remembered results and the cached path, so that changes in the level are noticed.
void TAIPathKnowledgeMgr::ClearPathKnowledge() // FUNCTION: SHH 0x106aceb0
{
	m_dCacheMap.Clear();
	m_nCachedPathEnd = -1;
	m_nCachedPathStart = -1;
}






// Packs both node IDs and the path type into one key. The order of the nodes matters, and start node IDs from
// 8192 up lose their top bits.
unsigned int TAIPathKnowledgeMgr::GetPairHash(int nStartNodeID, int nEndNodeID, EAIPathType ePathType) // FUNCTION: SHH 0x106acf00
{











	return ((nStartNodeID << 16) | (nEndNodeID & 0xffff)) * 8 + ePathType;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106acfc0 ??1?$TMap@IW4EAIPathResult@@@@QAE@XZ
// FUNCTION: SHH 0x106ad020 ??0?$TArray@W4EAIPathResult@@@@QAE@XZ
// FUNCTION: SHH 0x106ad0a0 ??1?$TArray@W4EAIPathResult@@@@UAE@XZ
// FUNCTION: SHH 0x106ad1b0 ?OnHeapSwitch@?$TArray@W4EAIPathResult@@@@UAEXXZ
// FUNCTION: SHH 0x106ad1f0 ?OnHeapReset@?$TArray@W4EAIPathResult@@@@UAEXXZ
// FUNCTION: SHH 0x106ad2d0 ?Get@?$TMap@IW4EAIPathResult@@@@QBE_NABIAAW4EAIPathResult@@@Z

// FUNCTION: SHH 0x106ad360 ?Set@?$TMap@IW4EAIPathResult@@@@QAEXABIABW4EAIPathResult@@@Z
// FUNCTION: SHH 0x106ad410 ??_G?$TArray@W4EAIPathResult@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106ad450 ?Clear@?$TArray@W4EAIPathResult@@@@QAEXXZ
// FUNCTION: SHH 0x106ad4f0 ?Add@?$TArray@W4EAIPathResult@@@@QAEHABW4EAIPathResult@@@Z
// FUNCTION: SHH 0x106ad640 ?At@?$TArray@W4EAIPathResult@@@@QAEAAW4EAIPathResult@@H@Z
// FUNCTION: SHH 0x106ad730 ?At@?$TArray@W4EAIPathResult@@@@QBEABW4EAIPathResult@@H@Z
// FUNCTION: SHH 0x106ad820 ?Expand@?$TArray@W4EAIPathResult@@@@AAEXH@Z
// FUNCTION: SHH 0x106ad8c0 ?MoveToNewBuffer@?$TArray@W4EAIPathResult@@@@AAEXXZ
// FUNCTION: SHH 0x106ad990 ?SetAllocLength@?$TArray@W4EAIPathResult@@@@QAEXH@Z
// FUNCTION: SHH 0x106adbb0 ?Allocate@?$TArray@W4EAIPathResult@@@@CAPAW4EAIPathResult@@H@Z
// FUNCTION: SHH 0x106adc00 ?Erase@?$TArray@W4EAIPathResult@@@@QAEXPAW4EAIPathResult@@0@Z

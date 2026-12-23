#ifndef AISQUADMGR_H
#define AISQUADMGR_H
#include "VariableOperationNames.h"
#include "AIDebug.h"
#include "AIEnumValues.h"
#include "StdDynArray.hpp"

struct TAISquad;
struct TAI;

struct TAISquadMgr : public TAIObjectBase /* +0x0 */ {
	TAISquadMgr();
	virtual ~TAISquadMgr();
	void Initialize();
	void GenerateSquads();
	TAISquad* FindSquad(unsigned int squadID);
	void ClearObsoleteSquads();
	unsigned int GetNumSquads() { return m_nNumSquads; }
	bool IsActivityInActivitySet(EAIActivityType eActivity, TAI* pAI);
	void Update();
	unsigned int GetSquadID(TAI* pAI) const;

protected:
	void DeleteSquads();

	TArray<TAISquad *> m_dSquads; /* +0x004 */
	unsigned int m_nNumSquads; /* +0x024 */
	unsigned int m_iNextSquadToUpdate; /* +0x028 */
	float m_fSquadRegenRate; /* +0x02C */
	float m_fNextSquadRegenTime; /* +0x030 */
	friend struct TAIMgr;
}; // sizeof 0x34
#endif

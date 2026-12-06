#ifndef DODGETABLE_H
#define DODGETABLE_H

#include "GenericTable.h"
#include "StdDynArray.h"
#include "StdIDString.hpp"

namespace scripting { struct TScriptCharacter; }

struct TAIDefenseEntry
{
	unsigned char aiDefensePercent;
	TIDString dodgeSequence;
	TIDString attackerSequence;
	unsigned char blend;
	unsigned char skip;
	float blendWeight;
};

struct TDodgeEntry
{
	TIDString attackType;
	TIDString attacker;
	TIDString weapon;
	unsigned int moveCondition;
	short minRange;
	short maxRange;
	unsigned char targetAngle;
	short arcLength;
	unsigned char priority;
	TIDString commandScript;
	TAIDefenseEntry aiDefenseEntries[4];
	bool Process(const char* string, int index);
};

struct TDodgeTable : public TGenericTable
{
protected:
	TDodgeTable* pNext;
	TDodgeTable* pPrev;
public:
	TArray<TDodgeEntry *> dodgeEntries;
	TDodgeTable();
	virtual ~TDodgeTable();
	static TDodgeTable* Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type);
	static void Uncache(TDodgeTable* pTable, bool bDeleteIfNoRefs);
protected:
	static TDodgeTable* LoadTable(const TString& fullPath);
};

inline TDodgeTable::TDodgeTable()
{
	pNext = 0;
	pPrev = 0;
}

inline TDodgeTable::~TDodgeTable()
{
	ClearAndDelete(dodgeEntries);
}

#endif

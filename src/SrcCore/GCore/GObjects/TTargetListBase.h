#ifndef TTARGETLISTBASE_H
#define TTARGETLISTBASE_H

#include "StdDynArray.h"

struct IObject;

struct TTargetListBase
{
	TTargetListBase();
	void Reset();
	virtual void UpdateList() = 0;
	virtual void SelectBestTarget() = 0;
	IObject* GetTarget();
	unsigned int m_nSelectedTarget;
	TArray<IObject*> m_dTargetList;
};

struct TTargetListOfNeabyCharacters : public TTargetListBase
{
	TTargetListOfNeabyCharacters();
	virtual void UpdateList();
	virtual void SelectBestTarget();
};

struct TTargetListOfCinematicFocusObjects : public TTargetListBase
{
	TTargetListOfCinematicFocusObjects();
	virtual void UpdateList();
	virtual void SelectBestTarget();
};

#endif

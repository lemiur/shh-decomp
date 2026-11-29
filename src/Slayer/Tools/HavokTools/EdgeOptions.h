#ifndef EDGEOPTIONS_H
#define EDGEOPTIONS_H

#include "../../Standard/TOptionsList.h"

struct TEdgeOptions : public TOptionsList
{
	TEdgeOptions();
	void Init(bool);
	void GetNavMeshEdgeFlagNames(TArray<TIDString>&);

	TArray<bool> m_NavEdgeFlags;
	float m_fCost;
	TString m_link1;

protected:
	bool m_bScene;

private:
	void CloseLastPropGroup(unsigned int, TArray<TString>&);
	void OpenNewPropGroup(unsigned int);
};

#endif

#ifndef ICINEMATICSMANAGER_H
#define ICINEMATICSMANAGER_H

#include "../../../Slayer/Standard/StdString.h"

struct TCineEventInfo
{
	enum EVENTTYPE
	{
		CE_Cutscene = 0,
		CE_Start = 1,
		CE_Stop = 2,
		CE_Event = 3,
		CE_Adjust = 4
	};

	EVENTTYPE nType;
	TString strDesc;
	float fTimeSince;

	TCineEventInfo();
};

#endif

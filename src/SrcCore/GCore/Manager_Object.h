#ifndef MANAGER_OBJECT_H
#define MANAGER_OBJECT_H

#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdString.h"

struct TSleepStats
{
	struct TType
	{
		TString className;
		int count;
	};

	int nAwake;
	int nAsleep;
	TArray<TType> dType;

	TSleepStats() : nAwake(0), nAsleep(0) {}
	~TSleepStats() {}
};

#endif

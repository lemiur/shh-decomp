#ifndef RNDRESOURCEMANAGERSTUB_H
#define RNDRESOURCEMANAGERSTUB_H

#include "../../../StdGlobal/StdGlobalResource.h"

struct TEInterface;
struct TStreamManager;

// Lets the renderer reach the resource manager without depending on it directly.
struct TRndResourceManagerStub
{
	static void SetUseResourceManagerFlag(bool enable) // rndresourcemanagerstub.h:17
	{
		TResourceManager::s_bUseResourceManager = enable;
	}
	static bool GetUseResourceManagerFlag(); // rndresourcemanagerstub.h:23
	static TResourceManager* GetResourceManagerInterface(); // rndresourcemanagerstub.h:29
	static TEInterface* GetSlayerInterface(); // rndresourcemanagerstub.h:35
	static TStreamManager* GetStreamManagerInterface(); // rndresourcemanagerstub.h:41
};

#endif

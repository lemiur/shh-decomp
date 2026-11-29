#ifndef RNDRENDERTARGETGROUP_H
#define RNDRENDERTARGETGROUP_H

#include "../material/RndDynamicTexture.h"

struct TRndTexture;
class TRndRenderTargetGroup
{
	unsigned int m_numTextures;
	TRndTexture** m_ppTextures;
	TRndRenderTargetGroup** m_ppThis;
	TRndRenderTargetGroup* m_pNext;
	TRndRenderTargetGroup();
	static TRndRenderTargetGroup* s_pRenderTargetGroups;
	static TRndRenderTargetGroup** s_ppNextRenderTargetGroup;
	static void DeallocateSharedMemory();
public:
	~TRndRenderTargetGroup();
	static void Init();
	static void Shutdown();
	static void ConsolidateAndAllocate();
	static TRndRenderTargetGroup* CreateAndOpen();
	void Close();
	TRndTexture* PreAllocate(const char* name, unsigned short width, unsigned short height, unsigned short depth, TImageDimensionType dimType, TRndPixelFormat pixelFormat, unsigned int usageFlags, unsigned short mipLevels);
	void Enable();
	void Disable();
};

#endif

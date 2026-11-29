#ifndef RNDDYNAMICTEXTUREMANAGER_H
#define RNDDYNAMICTEXTUREMANAGER_H

#include "RndDynamicTexture.h"

template <class T> struct THash;

struct TRndDynamicTextureManager
{
	static void Initialize();
	static void Deinitialize();
	static TRndDynamicTexture* LoadExternalTexture(const char* pFilename);
	static void DeleteExternalTexture(TRndDynamicTexture* pExternalTexture);
	static TRndDynamicTexture* AcquireTexture(TRndDynamicTextureFormat format);
	static TRndDynamicTexture* AcquireTexture(TRndDynamicTexture* pExistingProcTexture);
	static TRndDynamicTexture* AcquireTexture(TRndTexture* pInternalTexture);
	static TRndDynamicTexture* AcquireTextureExclusive(TRndDynamicTextureFormat format, TRndDynamicTexture* pInternalTextureToExclude);
	static void ReleaseTexture(TRndDynamicTexture* pProcTexture);
	static void OnMapUnload();

private:
	static void AllocatePools();
	static void DeallocatePools();
	static unsigned int GetHashKey(const void* pData);

	static TRndDynamicTexturePool* m_pTexturePool[RND_PROCTEXTURE_FORMAT_NUMTYPES];
	static bool m_bInitialized;
	static bool m_bPoolsInitialized;
	static THash<TRndDynamicTexture*>* m_pExternalTextureHash;
};

#endif

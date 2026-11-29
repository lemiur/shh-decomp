#include "StdMemory.h"
#include "RndDynamicTextureManager.hpp"
#include "StdIDString.hpp"
#include "StdHash.h"

// GLOBAL: SHH 0x11dfed98
TRndDynamicTexturePool* TRndDynamicTextureManager::m_pTexturePool[RND_PROCTEXTURE_FORMAT_NUMTYPES];
// GLOBAL: SHH 0x11dfee10
bool TRndDynamicTextureManager::m_bInitialized;
// GLOBAL: SHH 0x11dfee11
bool TRndDynamicTextureManager::m_bPoolsInitialized;
// GLOBAL: SHH 0x11dfee14
THash<TRndDynamicTexture*>* TRndDynamicTextureManager::m_pExternalTextureHash;

inline unsigned int TRndDynamicTextureManager::GetHashKey(const void* pData)
{
	return reinterpret_cast<unsigned int>(pData) >> 2;
}

enum { EXTERNAL_TEXTURE_HASH_DIVISOR = 1001 };
















void TRndDynamicTextureManager::Initialize() // FUNCTION: SHH 0x1106ae40
{

	ASSERT(m_bInitialized == FALSE);

	m_pExternalTextureHash = new THash<TRndDynamicTexture*>;
	m_pExternalTextureHash->SetDivisor(EXTERNAL_TEXTURE_HASH_DIVISOR);
	AllocatePools();
	m_bInitialized = true;
}









void TRndDynamicTextureManager::Deinitialize() // STUB: SHH 0x1106af20 // Recover external hash and texture pool shutdown lifetimes.
{

	ASSERT(m_bInitialized == TRUE);

	DeallocatePools();
	for (THash<TRndDynamicTexture*>::iterator iter = m_pExternalTextureHash->begin();
		iter != THash<TRndDynamicTexture*>::iterator(0); ++iter)
		delete iter.second();
	m_pExternalTextureHash->Clear();
	delete m_pExternalTextureHash;
	m_pExternalTextureHash = 0;
	m_bInitialized = false;
}















void TRndDynamicTextureManager::AllocatePools() // FUNCTION: SHH 0x1106b080
{

	ASSERT(m_bPoolsInitialized == FALSE);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
	{
		TRndDynamicTextureFormat format = static_cast<TRndDynamicTextureFormat>(i);
		m_pTexturePool[i] = new TRndDynamicTexturePool(format, TRndDynamicTexture::IsInternallySharedFormat(format),
			TRndDynamicTexture::GetNumberOfTextureChannels(format));
	}
	m_bPoolsInitialized = true;
}







void TRndDynamicTextureManager::DeallocatePools() // STUB: SHH 0x1106b180 // Recover pool deletion and the clearing sequence.
{

	ASSERT(m_bPoolsInitialized == TRUE);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
		delete m_pTexturePool[i];
	m_bPoolsInitialized = false;
}









TRndDynamicTexture* TRndDynamicTextureManager::LoadExternalTexture(const char* pFilename) // STUB: SHH 0x1106b220 // Recover acquisition, hash insertion, and resource temporary lifetimes.
{

	ASSERT(pFilename != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	TIDString tid(pFilename);
	unsigned int key = static_cast<unsigned int>(tid.ToUlong());
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TResource<TRndTexture> resourceTexture = TRndTexture::CreateFromAsset(pFilename);
	TRndDynamicTexture* pTexture = new TRndDynamicTexture(resourceTexture.GetPtr(), RND_PROCTEXTURETYPE_EXTERNAL);
	pTexture->IncrementReferenceCount();
	pTexture->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pTexture);
	return pTexture;
}



















void TRndDynamicTextureManager::DeleteExternalTexture(TRndDynamicTexture* pExternalTexture) // STUB: SHH 0x1106b410 // Recover hash removal order and texture ownership handoff.
{

	ASSERT(pExternalTexture != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	unsigned int key = pExternalTexture->__ExternalTextureHashKey;
	if (!m_pExternalTextureHash->Contains(key))
	{

		ASSERTMSG(FALSE, "You tried to release an external texture that is not in the hash!");
		return;
	}
	m_pExternalTextureHash->Remove(key);
	delete pExternalTexture;
}












TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTexture* pExistingProcTexture) // FUNCTION: SHH 0x1106b580
{

	ASSERT(pExistingProcTexture->GetReferenceCount() > 0);

	++pExistingProcTexture->m_ReferenceCounter;
	return pExistingProcTexture;
}






TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106b5e0
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(0);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}









TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndTexture* pInternalTexture) // STUB: SHH 0x1106b620 // Recover the external hash iterator and texture acquisition frame.
{
	unsigned int key = GetHashKey(pInternalTexture);
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TRndDynamicTexture* pTexture = new TRndDynamicTexture(pInternalTexture, RND_PROCTEXTURETYPE_EXTERNAL);
	pTexture->IncrementReferenceCount();
	pTexture->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pTexture);
	return pTexture;
}

















TRndDynamicTexture* TRndDynamicTextureManager::AcquireTextureExclusive(TRndDynamicTextureFormat format, TRndDynamicTexture* pInternalTextureToExclude) // FUNCTION: SHH 0x1106b710
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(pInternalTextureToExclude);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}












void TRndDynamicTextureManager::ReleaseTexture(TRndDynamicTexture* pProcTexture) // FUNCTION: SHH 0x1106b760
{

	ASSERT(pProcTexture != NULL);

	if (pProcTexture->GetType() == RND_PROCTEXTURETYPE_EXTERNAL)
		return;
	--pProcTexture->m_ReferenceCounter;
	if (pProcTexture->GetReferenceCount() > 0)
		return;
	TRndDynamicTexturePool* pPool = pProcTexture->__pProcTexturePool;
	pPool->ReleaseTexture(pProcTexture);
}








void TRndDynamicTextureManager::OnMapUnload() // STUB: SHH 0x1106b7e0 // The pool access loop has a different retail inline stack frame.
{
	for (int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
	{
		TRndDynamicTexturePool* pPool = m_pTexturePool[i];
		if (pPool)
			pPool->OnMapUnload();
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1106bb00 ??_G?$THash@PAUTRndDynamicTexture@@@@QAEPAXI@Z
// STUB: SHH 0x1106bde0 ??_GTRndDynamicTexturePool@@QAEPAXI@Z // Recover array element destruction and allocation flags.
// STUB: SHH 0x1106baa0 ??1TRndDynamicTexture@@AAE@XZ // Recover the destructor's inline resource release stack frame.
// FUNCTION: SHH 0x1106bb70 ??0TRndDynamicTexturePool@@QAE@W4TRndDynamicTextureFormat@@_NI@Z
// STUB: SHH 0x1106bd20 ??1TProcTextureNode@@QAE@XZ // Recover the texture-node destructor's release and unwind frame.
// STUB: SHH 0x1106bea0 ?Deallocate@TRndDynamicTexturePool@@QAEXXZ // Recover pool-node teardown and framebuffer ownership.
// FUNCTION: SHH 0x1106c0a0 ?RemoveFromFreeList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// FUNCTION: SHH 0x1106c120 ?RemoveFromList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// FUNCTION: SHH 0x1106c250 ?RemoveFromUsedList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// STUB: SHH 0x1106c2d0 ??0TRndDynamicTexture@@AAE@PAUTRndTexture@@W4TRndDynamicTextureType@@@Z // Recover the constructor's resource ownership initialization frame.
// STUB: SHH 0x1106c3d0 ?AcquireTexture@TRndDynamicTexturePool@@QAEPAUTRndDynamicTexture@@PAU2@@Z // Recover the pool lookup's inline frame and node selection.
// STUB: SHH 0x1106c590 ?CreateInternalTexture@TRndDynamicTexturePool@@AAEPAUTRndTexture@@W4TRndDynamicTextureFormat@@@Z // Recover internal texture descriptor initialization and creation flags.
// STUB: SHH 0x1106c760 ?CreateNewNode@TRndDynamicTexturePool@@AAEPAUTProcTextureNode@@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z // Recover the node construction temporary and allocation frame.
// STUB: SHH 0x1106c840 ??0TProcTextureNode@@QAE@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z // Recover mask-channel initialization and node resource lifetime.
// FUNCTION: SHH 0x1106c970 ?AddToList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@0@Z
// FUNCTION: SHH 0x1106ca40 ?ReleaseTexture@TRndDynamicTexturePool@@QAEXPAUTRndDynamicTexture@@@Z
// STUB: SHH 0x1106cb30 ?OnMapUnload@TRndDynamicTexturePool@@QAEXXZ // Recover map-scoped pool traversal and reclamation order.
// FUNCTION: SHH 0x1106cd50 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1106ce20 ??0iterator@?$THash@PAUTRndDynamicTexture@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1106ce70 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1106cee0 ?SetDivisor@?$THash@PAUTRndDynamicTexture@@@@QAEXI@Z
// STUB: SHH 0x1106d0c0 ?Insert@?$THash@PAUTRndDynamicTexture@@@@QAE_NIPAUTRndDynamicTexture@@@Z // The hash insertion frame and allocator expansion differ.
// STUB: SHH 0x1106d150 ?Contains@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z // Recover the hash iterator comparison and temporary construction.
// STUB: SHH 0x1106d1d0 ?Find@?$THash@PAUTRndDynamicTexture@@@@QAEPAUTRndDynamicTexture@@I@Z // Recover the hash lookup's return path and iterator temporary.
// FUNCTION: SHH 0x1106d260 ?Remove@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z
// FUNCTION: SHH 0x1106d320 ?Clear@?$THash@PAUTRndDynamicTexture@@@@QAEXXZ
// STUB: SHH 0x1106d3c0 ?FindItem@?$THash@PAUTRndDynamicTexture@@@@QBE?AUiterator@1@I@Z // Recover the hash walk and end-iterator construction.
// STUB: SHH 0x1106d480 ?AllocNode@?$THash@PAUTRndDynamicTexture@@@@IAEPAUTHashNode@1@XZ // Recover the allocator used for hash nodes.
// FUNCTION: SHH 0x1106d500 ?FreeNode@?$THash@PAUTRndDynamicTexture@@@@IAEXPAUTHashNode@1@@Z

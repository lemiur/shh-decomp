#include "RenderAPI.h"
#include "StdMemory.h"
#include "RndDynamicTextureManager.hpp"
#include "StdIDString.hpp"
#include "StdHash.h"
// GLOBAL: SHH 0x11dfed98
TRndDynamicTexturePool* TRndDynamicTextureManager::m_pTexturePool[RND_PROCTEXTURE_FORMAT_NUMTYPES];
// GLOBAL: SHH 0x11dfee10
bool TRndDynamicTextureManager::m_bInitialized = false;
// GLOBAL: SHH 0x11dfee11
bool TRndDynamicTextureManager::m_bPoolsInitialized = false;
// GLOBAL: SHH 0x11dfee14
THash<TRndDynamicTexture*>* TRndDynamicTextureManager::m_pExternalTextureHash = 0;
// Turns a pointer into a key for the table of external textures.
inline unsigned int TRndDynamicTextureManager::GetHashKey(const void* pData)
{
	return reinterpret_cast<unsigned int>(pData) >> 2;
}

enum { EXTERNAL_TEXTURE_HASH_DIVISOR = 1001 };















// Creates the table of external textures and one pool per dynamic texture format. The pools start out empty.
void TRndDynamicTextureManager::Initialize() // FUNCTION: SHH 0x1106ae40
{

	ASSERT(m_bInitialized == FALSE);

	m_pExternalTextureHash = new THash<TRndDynamicTexture*>;
	m_pExternalTextureHash->SetDivisor(EXTERNAL_TEXTURE_HASH_DIVISOR);
	AllocatePools();
	m_bInitialized = true;
}







// Deletes the pools and the wrappers of all external textures. The external textures themselves are not freed
// here.
void TRndDynamicTextureManager::Deinitialize() // FUNCTION: SHH 0x1106af20
{

	ASSERT(m_bInitialized == TRUE);

	DeallocatePools();
	for (THash<TRndDynamicTexture*>::iterator iter = m_pExternalTextureHash->begin();
		iter != m_pExternalTextureHash->end(); ++iter)
	{
		TRndDynamicTexture* pTexture = iter.second();
		delete pTexture;
	}
	m_pExternalTextureHash->Clear();
	delete m_pExternalTextureHash;
	m_pExternalTextureHash = 0;
	m_bInitialized = false;
}










// Creates one empty pool per dynamic texture format; a pool allocates its textures when they are first asked
// for.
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






// Deletes all pools with their textures, including the ones that are still in use.
void TRndDynamicTextureManager::DeallocatePools() // FUNCTION: SHH 0x1106b180
{

	ASSERT(m_bPoolsInitialized == TRUE);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
		delete m_pTexturePool[i];
	m_bPoolsInitialized = false;
}







// Returns the dynamic texture for a texture asset and loads the asset when it is not in the table yet. The
// table owns the result, and ReleaseTexture() does not free it.
TRndDynamicTexture* TRndDynamicTextureManager::LoadExternalTexture(const char* pFilename) // FUNCTION: SHH 0x1106b220
{

	ASSERT(pFilename != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	TIDString tid(pFilename);
	unsigned int key = static_cast<unsigned int>(tid.ToUlong());
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TResource<TRndTexture> resourceTexture = TRndTexture::CreateFromAsset(pFilename);
	TRndDynamicTexture* pExternalTexture = new TRndDynamicTexture(resourceTexture.GetPtr(), RND_PROCTEXTURETYPE_EXTERNAL);
	pExternalTexture->IncrementReferenceCount();
	pExternalTexture->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pExternalTexture);
	return pExternalTexture;
}

















// Removes an external texture from the table and deletes its wrapper; the texture that it wraps is not freed.
// Asserts if the texture is not in the table.
void TRndDynamicTextureManager::DeleteExternalTexture(TRndDynamicTexture* pExternalTexture) // FUNCTION: SHH 0x1106b410
{

	ASSERT(pExternalTexture != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	unsigned int key = pExternalTexture->__ExternalTextureHashKey;
	if (!m_pExternalTextureHash->Contains(key))
	{

		ASSERTMSG(FALSE, "You tried to release an external texture that is not in the hash!");

	}
	m_pExternalTextureHash->Remove(key);
	delete pExternalTexture;
}










// Adds a reference to a dynamic texture that is already in use, so that it needs one more ReleaseTexture() call
// before it returns to its pool.
TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTexture* pExistingProcTexture) // FUNCTION: SHH 0x1106b580
{

	ASSERT(pExistingProcTexture->GetReferenceCount() > 0);

	++pExistingProcTexture->m_ReferenceCounter;
	return pExistingProcTexture;
}




// Takes a free texture of the given format from its pool, which creates one when none is free. Its contents are
// whatever the last user left. Give it back with ReleaseTexture().
TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106b5e0
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(0);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}







// Returns the dynamic texture that wraps an existing texture, and creates the wrapper on first use. No
// reference is added when the wrapper already exists.
TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndTexture* pInternalTexture) // FUNCTION: SHH 0x1106b620
{
	unsigned int key = GetHashKey(pInternalTexture);
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TRndDynamicTexture* pNew = new TRndDynamicTexture(pInternalTexture, RND_PROCTEXTURETYPE_EXTERNAL);
	pNew->IncrementReferenceCount();
	pNew->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pNew);
	return pNew;
}













// Takes a free texture from the pool that is meant not to share its real texture with
// pInternalTextureToExclude. If any free texture qualifies, the pool still hands out the first free one, which
// may be another. If none does, the search runs past the end of the free list and crashes on a null node, so no
// new texture is created. Without a texture to exclude, it works like AcquireTexture().
TRndDynamicTexture* TRndDynamicTextureManager::AcquireTextureExclusive(TRndDynamicTextureFormat format, TRndDynamicTexture* pInternalTextureToExclude) // FUNCTION: SHH 0x1106b710
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(pInternalTextureToExclude);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}










// Drops one reference to a dynamic texture and returns it to its pool when none is left. External textures are
// ignored; they stay in the table until DeleteExternalTexture() or Deinitialize().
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






// Makes each pool delete the textures that were allocated for the map, used or not; those in the global heap
// are kept.
void TRndDynamicTextureManager::OnMapUnload() // FUNCTION: SHH 0x1106b7e0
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
// FUNCTION: SHH 0x1106bde0 ??_GTRndDynamicTexturePool@@QAEPAXI@Z
// FUNCTION: SHH 0x1106baa0 ??1TRndDynamicTexture@@AAE@XZ
// FUNCTION: SHH 0x1106bb70 ??0TRndDynamicTexturePool@@QAE@W4TRndDynamicTextureFormat@@_NI@Z
// FUNCTION: SHH 0x1106bd20 ??1TProcTextureNode@@QAE@XZ
// FUNCTION: SHH 0x1106bea0 ?Deallocate@TRndDynamicTexturePool@@QAEXXZ
// FUNCTION: SHH 0x1106c0a0 ?RemoveFromFreeList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// FUNCTION: SHH 0x1106c120 ?RemoveFromList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// FUNCTION: SHH 0x1106c250 ?RemoveFromUsedList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z
// FUNCTION: SHH 0x1106c2d0 ??0TRndDynamicTexture@@AAE@PAUTRndTexture@@W4TRndDynamicTextureType@@@Z // Recover the constructor's resource ownership initialization frame.
// FUNCTION: SHH 0x1106c3d0 ?AcquireTexture@TRndDynamicTexturePool@@QAEPAUTRndDynamicTexture@@PAU2@@Z
// FUNCTION: SHH 0x1106c590 ?CreateInternalTexture@TRndDynamicTexturePool@@AAEPAUTRndTexture@@W4TRndDynamicTextureFormat@@@Z
// FUNCTION: SHH 0x1106c760 ?CreateNewNode@TRndDynamicTexturePool@@AAEPAUTProcTextureNode@@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z
// FUNCTION: SHH 0x1106c840 ??0TProcTextureNode@@QAE@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z
// FUNCTION: SHH 0x1106c970 ?AddToList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@0@Z
// FUNCTION: SHH 0x1106ca40 ?ReleaseTexture@TRndDynamicTexturePool@@QAEXPAUTRndDynamicTexture@@@Z
// FUNCTION: SHH 0x1106cb30 ?OnMapUnload@TRndDynamicTexturePool@@QAEXXZ
// FUNCTION: SHH 0x1106cd50 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1106ce20 ??0iterator@?$THash@PAUTRndDynamicTexture@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1106ce70 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1106cee0 ?SetDivisor@?$THash@PAUTRndDynamicTexture@@@@QAEXI@Z
// FUNCTION: SHH 0x1106d0c0 ?Insert@?$THash@PAUTRndDynamicTexture@@@@QAE_NIPAUTRndDynamicTexture@@@Z
// FUNCTION: SHH 0x1106d150 ?Contains@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z
// FUNCTION: SHH 0x1106d1d0 ?Find@?$THash@PAUTRndDynamicTexture@@@@QAEPAUTRndDynamicTexture@@I@Z
// FUNCTION: SHH 0x1106d260 ?Remove@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z
// FUNCTION: SHH 0x1106d320 ?Clear@?$THash@PAUTRndDynamicTexture@@@@QAEXXZ
// FUNCTION: SHH 0x1106d3c0 ?FindItem@?$THash@PAUTRndDynamicTexture@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1106d480 ?AllocNode@?$THash@PAUTRndDynamicTexture@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1106d500 ?FreeNode@?$THash@PAUTRndDynamicTexture@@@@IAEXPAUTHashNode@1@@Z

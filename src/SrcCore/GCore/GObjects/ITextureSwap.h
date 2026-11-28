#ifndef ITEXTURESWAP_H
#define ITEXTURESWAP_H

#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndTexture;
struct ITextureSwap : public IEntity
{













	INSTANCE_DECLARE(ITextureSwap, IEntity, true) // FUNCTION: SHH 0x10383470 // FUNCTION: SHH 0x103834a0 // FUNCTION: SHH 0x10383530 // FUNCTION: SHH 0x10383560 // FUNCTION: SHH 0x10383580
	ITextureSwap(); // itextureswap.cpp:12
	virtual ~ITextureSwap(); // itextureswap.cpp:16
	virtual bool Init(); // itextureswap.cpp:24
	virtual void PreCache(); // itextureswap.cpp:41
	virtual void Prop_Serialize(); // itextureswap.cpp:49
	virtual void Trigger(); // itextureswap.cpp:101
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
private:
	TString m_TextureName; /* +0x220 */
	IInstancePtr<IObject> m_pObject; /* +0x224 */
	TIDString m_meshName; /* +0x228 */
	TIDString m_materialName; /* +0x234 */
	short m_TextureNdx; /* +0x240 */
	short m_MaterialNdx; /* +0x242 */
	short m_MeshNdx; /* +0x244 */
	TResource<TRndTexture> m_TextureHandle; /* +0x248 */
}; // sizeof 0x250 (X360: 0x240)

#endif

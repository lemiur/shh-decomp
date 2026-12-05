#include "ITextureSwap.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include <limits.h>
INSTANCE_IMPLEMENT(ITextureSwap, IEntity) // FUNCTION: SHH 0x10381fc0 // FUNCTION: SHH 0x10381fd0 // FUNCTION: SHH 0x10381fe0 // FUNCTION: SHH 0x10381ff0 // FUNCTION: SHH 0x10382000

#include "../../../Slayer/StdGlobal/EGInterface.h"


ITextureSwap::ITextureSwap() : m_TextureName(""), m_TextureNdx(0), m_MaterialNdx(0), m_MeshNdx(0), m_TextureHandle(0) // FUNCTION: SHH 0x10382040
{
	// The resource handle constructor still needs its inline body.
}
ITextureSwap::~ITextureSwap() // STUB: SHH 0x10382120 // Retail keeps the resource manager in a return temporary before Unlock, as an unidentified inline helper returning StdGetInterface()->base.pIF->pRes would.
{
	if (m_TextureHandle.IsPtrValid())
		StdGetInterface()->base.pIF->pRes->Unlock(m_TextureHandle.m_pResBase, false, false);
}



bool ITextureSwap::Init() // STUB: SHH 0x10382200
{
	// Asset creation and validation require TRndTexture::CreateFromAsset and TResource::IsPtrValid.









	return false;
}



void ITextureSwap::PreCache() // STUB: SHH 0x10382370
{
	// Precache the normalized texture filename through TResourceManager::PreCache.

}



void ITextureSwap::Prop_Serialize() // FUNCTION: SHH 0x103823e0
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	TProperty* pProp = pScriptDef->Prop_AddInstPtr("Object", m_pObject, 0);

	pProp->SetHelpText("Swap the texture on this object.");
	pProp->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddStr("Texture Name", m_TextureName, 0);
	pProp->SetHelpText("Name of new texture to apply.");

	pProp = pScriptDef->Prop_AddIDStr("Mesh Name", m_meshName, 0);
	pProp->SetHelpText("Name of mesh that is currently in the object. If assigned this overrides any assigned Mesh Index.");


	pProp = pScriptDef->Prop_AddShrtInt("Mesh Index", m_MeshNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of mesh that is currently in the object. Can use this value instead of assigning a Mesh Name.");

	pProp = pScriptDef->Prop_AddIDStr("Material Name", m_materialName, 0);
	pProp->SetHelpText("Index of material that is currently on the object. If assigned this overrides any assigned Material Index.");

	pProp = pScriptDef->Prop_AddShrtInt("Material Index", m_MaterialNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of material that is currently on the object.  Can use this value instead of assigning a Material Name.");

	pProp = pScriptDef->Prop_AddShrtInt("Texture Index", m_TextureNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of texture that is currently on the object. This one will be swapped out when triggered.");



}



const char* ITextureSwap::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10382560
{
	return "textureswap";
}




void ITextureSwap::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x10382570
{
	Parent::SlayEd_QueryDrawInfo(dList);
	// The retail conversion uses the g_colorBlue constant from StdColor.h.
	dList.Add(new TInstRenderDataLink(this, m_pObject.GetPtr(), TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}




void ITextureSwap::Trigger() // STUB: SHH 0x10382700
{
	// Mesh lookup, material selection, and SetTexture require the renderer class declarations.


































































}


// STUB: SHH 0x103835d0 ?SetTexture@TRndMaterial@@QAEXGU?$TResource@UTRndTexture@@@@@Z
// The inline material method belongs in RndMaterial.h.

// Compiler-generated in this object:
// FUNCTION: SHH 0x10383590 ??_GITextureSwap@@UAEPAXI@Z
// FUNCTION: SHH 0x10383a50 ??_E?$TScriptDefTemplate@UITextureSwap@@@@UAEPAXI@Z

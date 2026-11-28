#include "IEntity.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../../../Slayer/Standard/StdDynArray.inl"










INSTANCE_IMPLEMENT(IEntity, IObject) // FUNCTION: SHH 0x10333dc0 // FUNCTION: SHH 0x10333dd0 // FUNCTION: SHH 0x10333de0 // FUNCTION: SHH 0x10333df0 // FUNCTION: SHH 0x10333e00

IEntity::IEntity() // FUNCTION: SHH 0x10333e40
{

}

IEntity::~IEntity() // FUNCTION: SHH 0x10333e60
{
}

// PC only (the editor build).
void IEntity::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10333e80 (byte-exact in scratch once TIDString::IsEmpty is inline and StdDynArray.inl has the End/Add change in the lane report)
{
	TGMMeshSpec* pSpec = 0;
	TGMMesh* pMesh;
	Mesh_Get(pSpec, pMesh);
	if (pSpec && *pSpec->m_file.GetFile(REMOVE_EXT))
	{
		TInstRenderDataMesh* pMeshData = new TInstRenderDataMesh(pSpec->m_file.GetPath(), pSpec->m_file.GetFile(REMOVE_EXT), false, 0);
		if (!pSpec->m_baseMeshName.IsEmpty())
			pMeshData->subName = pSpec->m_baseMeshName;
		dList.Add(pMeshData);
	}

	if (const char* pSpriteID = SlayEd_QueryDrawSpriteID())
		dList.Add(new TInstRenderDataSprite(pSpriteID, 32.0f));
	else if (dList.Length() == 0)
		dList.Add(new TInstRenderDataDefault());

	Parent::SlayEd_QueryDrawInfo(dList);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10334450 ??_GTInstRenderDataDefault@@UAEPAXI@Z
// FUNCTION: SHH 0x10334310 ??_GIEntity@@UAEPAXI@Z
// FUNCTION: SHH 0x103347f0 ??_G?$TScriptDefTemplate@UIEntity@@@@UAEPAXI@Z

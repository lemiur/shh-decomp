#include "IMorphObject.h"
#include "InstanceManager.h"
#include "IMaterialBlendControl.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"

INSTANCE_IMPLEMENT(IMorphObject, IAnimatedMesh) // FUNCTION: SHH 0x102affa0 // FUNCTION: SHH 0x102affb0 // FUNCTION: SHH 0x102affc0 // FUNCTION: SHH 0x102affd0 // FUNCTION: SHH 0x102affe0














IMorphObject::IMorphObject() : m_pMaterialBlendControl(0), m_pMorphedMesh(0), m_IsMaterialBlendAutomatic(true) // FUNCTION: SHH 0x102b0020
{

	m_MorphedMeshSpec.m_file.SetPath("");
}





IMorphObject::~IMorphObject() // FUNCTION: SHH 0x102b00d0
{
}




void IMorphObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b0140
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pMaterialBlendControl, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}







void IMorphObject::Prop_Serialize() // FUNCTION: SHH 0x102b02a0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddMesh("Morphed Mesh", m_MorphedMeshSpec.m_pOverridePath ? m_MorphedMeshSpec.m_pOverridePath : m_MorphedMeshSpec.m_file.GetPath(), m_MorphedMeshSpec, 0);
	pProp = GetScriptDef()->Prop_AddInstPtr("Material Blend Control", m_pMaterialBlendControl, 0);
	pProp = GetScriptDef()->Prop_AddBool("Trigger Material Blend", m_IsMaterialBlendAutomatic, 0);

}





bool IMorphObject::Init() // STUB: SHH 0x102b0380
{
	if (!Parent::Init())
		return false;

	// Allocation and creation of the morphed mesh require the complete TGMMesh declaration.






	return true;

}





void IMorphObject::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102b0550
{
	Parent::Tick(params);
}






void IMorphObject::Trigger() // FUNCTION: SHH 0x102b0570
{
	Parent::Trigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, false);
}





void IMorphObject::UnTrigger() // FUNCTION: SHH 0x102b05e0
{
	Parent::UnTrigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, true);
}





void IMorphObject::Event_OnEnd() // STUB: SHH 0x102b0650
{
	// Requires the GMMesh and renderer declarations for transferring render-list entries.










}




// Compiler-generated in this object:
// FUNCTION: SHH 0x102b0bf0 ??_GIMorphObject@@UAEPAXI@Z
// FUNCTION: SHH 0x102b0c30 ??1TGMMeshSpec@@QAE@XZ
// FUNCTION: SHH 0x102b10b0 ??_E?$TScriptDefTemplate@UIMorphObject@@@@UAEPAXI@Z

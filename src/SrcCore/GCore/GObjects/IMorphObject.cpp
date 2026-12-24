#include "RenderAPI.h"
#include "IMorphObject.h"
#include "InstanceManager.h"
#include "IMaterialBlendControl.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "../../GMesh/GMMesh.h"
#include "RndModel.hpp"
#include "Scene/RndScene.h"
INSTANCE_IMPLEMENT(IMorphObject, IAnimatedMesh) // FUNCTION: SHH 0x102affa0 // FUNCTION: SHH 0x102affb0 // FUNCTION: SHH 0x102affc0 // FUNCTION: SHH 0x102affd0 // FUNCTION: SHH 0x102affe0









// Starts without a second mesh or blend control. A linked blend control will be triggered along with the
// object.
IMorphObject::IMorphObject() : m_pMaterialBlendControl(0), m_pMorphedMesh(0), m_IsMaterialBlendAutomatic(true) // FUNCTION: SHH 0x102b0020
{

	m_MorphedMeshSpec.m_file.SetPath("");
}




// Empty. The spare mesh that Init() loaded is not freed here.
IMorphObject::~IMorphObject() // FUNCTION: SHH 0x102b00d0
{
}



// Draws the editor link to the material blend control.
void IMorphObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b0140
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pMaterialBlendControl, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}





// Exposes the mesh to change into, the linked material blend control, and whether that control is triggered
// automatically.
void IMorphObject::Prop_Serialize() // FUNCTION: SHH 0x102b02a0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddMesh("Morphed Mesh", m_MorphedMeshSpec.m_pOverridePath ? m_MorphedMeshSpec.m_pOverridePath : m_MorphedMeshSpec.m_file.GetPath(), m_MorphedMeshSpec, 0);
	pProp = GetScriptDef()->Prop_AddInstPtr("Material Blend Control", m_pMaterialBlendControl, 0);
	pProp = GetScriptDef()->Prop_AddBool("Trigger Material Blend", m_IsMaterialBlendAutomatic, 0);

}



// Loads the mesh the object is meant to change into, but the change never happens, because nothing calls
// Event_OnEnd(). Only warns if the mesh can't be loaded.
bool IMorphObject::Init() // FUNCTION: SHH 0x102b0380
{
	if (!Parent::Init())
		return false;

	m_pMorphedMesh = new TGMMesh();
	if (!m_pMorphedMesh->Load(m_MorphedMeshSpec))
	{
		delete m_pMorphedMesh;
		m_pMorphedMesh = NULL;
		Warning(WARNING_LevelDesign, TString("IMorphObject %s does not have a MorphedMesh.", *m_instanceName.ToString()));
	}

	return true;
}




// Does nothing beyond the animated mesh update.
void IMorphObject::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102b0550
{
	Parent::Tick(params);
}





// Triggers the animated mesh and, if set to do so, starts the linked material blend.
void IMorphObject::Trigger() // FUNCTION: SHH 0x102b0570
{
	Parent::Trigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, false);
}




// Untriggers the animated mesh and, if set to do so, reverses the linked material blend.
void IMorphObject::UnTrigger() // FUNCTION: SHH 0x102b05e0
{
	Parent::UnTrigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, true);
}


// Hides the current mesh, puts the other one in its place and adds that to the render list. Does nothing
// without a second mesh. Nothing calls it, so the object never changes its mesh. A second call would swap them
// back, but the first mesh would still be hidden then.
void IMorphObject::Event_OnEnd() // FUNCTION: SHH 0x102b0650
{
	if (!m_pMorphedMesh)
		return;
	if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->SetVisible(false);
	TGMMesh* pTemp = m_pMesh;
	m_pMesh = m_pMorphedMesh;
	m_pMorphedMesh = pTemp;
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x102b0bf0 ??_GIMorphObject@@UAEPAXI@Z
// FUNCTION: SHH 0x102b0c30 ??1TGMMeshSpec@@QAE@XZ
// FUNCTION: SHH 0x102b10b0 ??_E?$TScriptDefTemplate@UIMorphObject@@@@UAEPAXI@Z

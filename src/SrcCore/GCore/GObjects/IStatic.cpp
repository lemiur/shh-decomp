#include "IStatic.h"
#include "InstanceManager.h"
#include "GWatchState.h"
#include "TNavMeshOccupier.h"
#include "../../../Slayer/Standard/StdMemory.h"
#include "ISectorInfo.h"
#include "StdDynArray.hpp"










INSTANCE_IMPLEMENT(IStatic, IMesh) // FUNCTION: SHH 0x1042bec0 // FUNCTION: SHH 0x1042bed0 // FUNCTION: SHH 0x1042bee0 // FUNCTION: SHH 0x1042bef0 // FUNCTION: SHH 0x1042bf00
// Starts as scenery with collision but no mesh file, and does not fade when it blocks the view of the player.
IStatic::IStatic() // FUNCTION: SHH 0x1042bf40
{
	mesh.m_file.SetPath("");

	managerFlags |= MANAGERFLAG_UNK40;
	m_useTickVelocities = false;
	m_renderClassify = 4; // the name of render classification 4 is not recorded

	m_alphaFadeWhenCharIsNear = false;


	m_myClass = PHYSICS_CLASS_SCENE;
}

// Nothing to release beyond the members.
IStatic::~IStatic() // FUNCTION: SHH 0x1042bfe0
{
}

// Adds the object's scale to the debug text. Returns true if it has a mesh.
bool IStatic::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1042c000
{

	bool bRetVal = Parent::GetDebugWatchInfo(dList, mode, worldOrigin);
	if (!m_pMesh)
		return bRetVal;

	if (bRetVal)
		dList.Add(TWatchText(TString("Scale: %.2f %.2f", Render_GetScale(), 1.0), TColor(255, 255, 255, 255)));

	return true;



}

// Sets up the mesh and requests a single update of the nav mesh faces that it blocks.
bool IStatic::Init() // FUNCTION: SHH 0x1042c110
{
	Mem_PushCategory("Static", MEMORYGROUP_ENVIRONMENT_ART);

	if (!Parent::Init())
	{
		Mem_PopCategory("Static");

		return false;
	}

	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->UpdateOnce();

	Mem_PopCategory("Static");

	return true;
}
// Exposes a second sector to draw the mesh with, and whether it has any collision.
void IStatic::Prop_Serialize() // FUNCTION: SHH 0x1042c180
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Secondary owning render sector", m_pTieToSector_Secondary, 0)->SetHelpText("For an object that straddles a sector boundary, this can be used to point to the 'secondary' sector to fix the render bug.  Use with caution, as these objects can't be static managed.");
	GetClassScriptDef()->Prop_AddBool("Allow physics/collision?", m_bHasCollision, 0)->SetHelpText("If this is set to FALSE, then the object will initialize without any collision data");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1042c460 ??_GIStatic@@UAEPAXI@Z
// FUNCTION: SHH 0x1042c7f0 ??_E?$TScriptDefTemplate@UIStatic@@@@UAEPAXI@Z

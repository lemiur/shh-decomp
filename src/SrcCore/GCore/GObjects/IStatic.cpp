#include "IStatic.h"
#include "InstanceManager.h"















INSTANCE_IMPLEMENT(IStatic, IMesh) // FUNCTION: SHH 0x1042bec0 // FUNCTION: SHH 0x1042bed0 // FUNCTION: SHH 0x1042bee0 // FUNCTION: SHH 0x1042bef0 // FUNCTION: SHH 0x1042bf00

IStatic::IStatic() // FUNCTION: SHH 0x1042bf40
{
	mesh.m_file.SetPath("");

	managerFlags |= MANAGERFLAG_UNK40;
	m_useTickVelocities = false;
	m_renderClassify = 4; // the name of render classification 4 is not recorded

	m_alphaFadeWhenCharIsNear = false;


	m_myClass = PHYSICS_CLASS_SCENE;
}


IStatic::~IStatic() // FUNCTION: SHH 0x1042bfe0
{
}


// STUB: SHH 0x1042c000 ?GetDebugWatchInfo@IStatic (lines 41-54): needs the inline TColor(a, r, g, b) constructor and the PC TColor layout (b, g, r, a)
















// STUB: SHH 0x1042c110 ?Init@IStatic (lines 58-74): needs Mem_PushCategory/Mem_PopCategory and TMemoryGroup (stdmemory.h), TNavMeshOccupier::UpdateOnce


















// STUB: SHH 0x1042c180 ?Prop_Serialize@IStatic (lines 77-81): needs ISectorInfo (for Prop_AddInstPtr<ISectorInfo>) and the TArray inline bodies (frame)







// Compiler-generated in this object:
// FUNCTION: SHH 0x1042c460 ??_GIStatic@@UAEPAXI@Z
// FUNCTION: SHH 0x1042c7f0 ??_E?$TScriptDefTemplate@UIStatic@@@@UAEPAXI@Z

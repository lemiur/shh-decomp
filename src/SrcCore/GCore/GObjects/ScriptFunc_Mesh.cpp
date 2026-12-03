#include "ScriptFunc_Mesh.h"
#include "StdDynArray.hpp"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "TMeshInfo.h"



























// STUB: SHH 0x105c4d90 ?Mesh_Hide@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105c4e30 ?Mesh_Show@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x105c4ed0 ?Mesh_Scale@TScriptCharacter@scripting@@QAEXMH@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105c4f40 ?Mesh_HideMaterial@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x105c4fc0 ?Mesh_ShowMaterial@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x105c5040 ?Mesh_SetAlpha@TScriptCharacter@scripting@@QAE_NMH@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105c5120 ?Mesh_SetDiffuse@TScriptCharacter@scripting@@QAE_NMMMH@Z // Retail body remains to be reconstructed.


























bool scripting::TScriptCharacter::Mesh_Named(const char* name) // STUB: SHH 0x105c5250
{
	return m_owner->pBaseInformation == 0 ? false : StrICmp(name, m_owner->pBaseInformation->GetCurrentDescription(m_owner->m_MeshIdentifier)) == 0;
}

int scripting::TScriptCharacter::Mesh_Index() // FUNCTION: SHH 0x105c52b0
{
	return m_owner->m_MeshIdentifier;
}

// STUB: SHH 0x105c52d0 ?Mesh_RenderLink@TScriptCharacter@scripting@@QAE_NABUTIDString@@@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105c5340 ?Mesh_RenderUnlink@TScriptCharacter@scripting@@QAE_NABUTIDString@@@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105c5500 ?GetCharacterVariationName@TScriptCharacter@scripting@@QAE?AUTIDString@@H@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x105c5570 ?SetCharacterVariation@TScriptCharacter@scripting@@QAE_NUTIDString@@H@Z // Retail body remains to be reconstructed.










































// STUB: SHH 0x105c5680 ?IMS_ReadyToUse@TScriptCharacter@scripting@@QAE_NAAHAA_N1AAM2AAUReplicatedControls@12@11MM@Z // Retail body remains to be reconstructed.
























































// STUB: SHH 0x105c5a90 ?IMS_AttemptNav@TScriptCharacter@scripting@@QAE_NHAA_N0AAM1AAUReplicatedControls@12@00MM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x105c5b30 ?IMS_ClearPath@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x105c5cb0 ?IMS_Use@TScriptCharacter@scripting@@QAE_NHPBD@Z // Retail body remains to be reconstructed.























// STUB: SHH 0x105c5e30 ?IMS_Change@TScriptCharacter@scripting@@QAEXPBD0_N@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105c5f70 ?IMS_SwitchState@TScriptCharacter@scripting@@QAEXPBD0_N@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105c6040 ?IMS_MeshAnimation@TScriptCharacter@scripting@@QAEXPBD_NHHHMM11@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6100 ?IMS_LinkedMeshAnimation@TScriptCharacter@scripting@@QAEXPBD_N@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105c6250 ?IMS_ClearIMS@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x105c62a0 ?IMS_IsInGrappleOfCharacterInIMS@TScriptCharacter@scripting@@QAE_NAAUTIDString@@@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x105c6300 ?IMS_IsUsingIMS@TScriptCharacter@scripting@@QAE_NH@Z // Retail body remains to be reconstructed.































// STUB: SHH 0x105c63a0 ?IMS_SetInterruptionMode@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105c63e0 ?IMS_Interrupt@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6410 ?IMS_Interrupt@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.








void scripting::TScriptCharacter::IMS_ScriptOverride(bool bEnable) // FUNCTION: SHH 0x105c6450
{
	m_owner->m_bScriptOverride = bEnable;
}

// STUB: SHH 0x105c6470 ?IMS_NotifyCharacterTrans@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105c64b0 ?IMS_FinishIMS@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c64e0 ?IMS_SetScrollingUVRate@TScriptCharacter@scripting@@QAEXMMH@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6520 ?IMS_SetScrollingUV@TScriptCharacter@scripting@@QAEXMMH@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6560 ?IMS_StopAllScrollingUVs@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6590 ?IMS_ResetAllUVs@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c65c0 ?IMS_MeshName@TScriptCharacter@scripting@@QAE?AUTIDString@@XZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6630 ?IMS_TypeName@TScriptCharacter@scripting@@QAE?AUTIDString@@XZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c66a0 ?IMS_StateName@TScriptCharacter@scripting@@QAE?AUTIDString@@XZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6710 ?IMS_AttachmentName@TScriptCharacter@scripting@@QAE?AUTIDString@@XZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105c6780 ?IMS_IsProfile@TScriptCharacter@scripting@@QAE_NPBD@Z // Retail body remains to be reconstructed.









void scripting::TScriptCharacter::IMS_EnableCharacter(bool bEnable) // FUNCTION: SHH 0x105c6820
{
	TInteractiveMeshManager::GetSingleton()->EnableCharacter(m_owner->GetID(), bEnable);
}

bool scripting::TScriptCharacter::IMS_IsCharacterDisabled() // FUNCTION: SHH 0x105c6860
{
	return TInteractiveMeshManager::GetSingleton()->IsCharacterDisabled(m_owner->GetID());
}

// STUB: SHH 0x105c6890 ?IMS_Activate@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c68d0 ?IMS_Deactivate@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6910 ?IMS_StopStateSounds@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6950 ?IMS_StopAttachmentSounds@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6990 ?IMS_StopLinkedMeshSounds@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c69d0 ?IMS_StopChangeStateSounds@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6a10 ?IMS_StopAllSounds@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105c6a50 ?IMS_StopStateFX@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6a90 ?IMS_StopAttachmentFX@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6ad0 ?IMS_StopLinkedMeshFX@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6b10 ?IMS_StopChangeStateFX@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6b50 ?IMS_StopAllFX@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6b90 ?IMS_StopStateChunks@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6bd0 ?IMS_StopAttachmentChunks@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6c10 ?IMS_StopLinkedMeshChunks@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6c50 ?IMS_StopChangeStateChunks@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6c90 ?IMS_StopAllChunks@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6cd0 ?IMS_GetEquipEventPickupID@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x105c6d40 ?IMS_EnablePhysics@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x105c6d80 ?IMS_Ghost@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105c6e00 ?IMS_GhostLinkedMesh@TScriptCharacter@scripting@@QAEXPBD_N@Z // Retail body remains to be reconstructed.






















// STUB: SHH 0x105c6ff0 ?AHO_StopAlignment@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.


struct IDynamicMesh;

// STUB: SHH 0x105c78d0 ?GetCurrentDescription@TCharacterInformation@@QAEPBDH@Z // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105c79f0 ??1?$TArray@UIMSChoice@scripting@@@@UAE@XZ
template TArray<scripting::IMSChoice>::~TArray();
// FUNCTION: SHH 0x105c7b00 ?OnHeapSwitch@?$TArray@UIMSChoice@scripting@@@@UAEXXZ
template void TArray<scripting::IMSChoice>::OnHeapSwitch();
// FUNCTION: SHH 0x105c7b40 ?OnHeapReset@?$TArray@UIMSChoice@scripting@@@@UAEXXZ
template void TArray<scripting::IMSChoice>::OnHeapReset();
// FUNCTION: SHH 0x105c7c20 ?Add@?$TArray@UIMSChoice@scripting@@@@QAEHABUIMSChoice@scripting@@@Z
template int TArray<scripting::IMSChoice>::Add(scripting::IMSChoice const&);
// FUNCTION: SHH 0x105c7d70 ??0?$TArray@PAUIDynamicMesh@@@@QAE@XZ
template TArray<IDynamicMesh*>::TArray();
// FUNCTION: SHH 0x105c7df0 ??1?$TArray@PAUIDynamicMesh@@@@UAE@XZ
template TArray<IDynamicMesh*>::~TArray();
// FUNCTION: SHH 0x105c7ee0 ?OnHeapSwitch@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
template void TArray<IDynamicMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x105c7f20 ?OnHeapReset@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
template void TArray<IDynamicMesh*>::OnHeapReset();
// FUNCTION: SHH 0x105c7fe0 ??_E?$TArray@UIMSChoice@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8020 ??_G?$TArray@PAUIDynamicMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c8060 ?At@?$TArray@UIMSChoice@scripting@@@@QAEAAUIMSChoice@scripting@@H@Z
template scripting::IMSChoice& TArray<scripting::IMSChoice>::At(int);
// FUNCTION: SHH 0x105c8150 ?Expand@?$TArray@UIMSChoice@scripting@@@@AAEXH@Z
template void TArray<scripting::IMSChoice>::Expand(int);
// FUNCTION: SHH 0x105c81f0 ?MoveToNewBuffer@?$TArray@UIMSChoice@scripting@@@@AAEXXZ
template void TArray<scripting::IMSChoice>::MoveToNewBuffer();
// FUNCTION: SHH 0x105c82d0 ?At@?$TArray@PAUIDynamicMesh@@@@QAEAAPAUIDynamicMesh@@H@Z
template IDynamicMesh*& TArray<IDynamicMesh*>::At(int);
// FUNCTION: SHH 0x105c83c0 ?SetAllocLength@?$TArray@UIMSChoice@scripting@@@@QAEXH@Z
template void TArray<scripting::IMSChoice>::SetAllocLength(int);
// FUNCTION: SHH 0x105c85f0 ?Allocate@?$TArray@UIMSChoice@scripting@@@@CAPAUIMSChoice@scripting@@H@Z
template scripting::IMSChoice* TArray<scripting::IMSChoice>::Allocate(int);
// FUNCTION: SHH 0x105c8640 ?Erase@?$TArray@UIMSChoice@scripting@@@@QAEXPAUIMSChoice@scripting@@0@Z
template void TArray<scripting::IMSChoice>::Erase(scripting::IMSChoice*, scripting::IMSChoice*);
